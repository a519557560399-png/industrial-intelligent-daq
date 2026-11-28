
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

#include "sensor_data.h"
#include "sensor_validation.h"

#include "sensor_acquisition.h"

#include "circular_buffer.h"

#include "signal_processing.h"

#include "rms_processing.h"

#include "alarm_monitor.h"

#include "sensor_fault.h"

#include "sensor_logger.h"

#include "performance_monitor.h"

#include "communication_protocol.h"

int read_sensor_value(const char *message, float *value)
{
    char buffer[100];
    char *endptr;
    float temp;

    while(1)
    {
        printf("%s", message);

        if(fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            return 0;
        }

        errno = 0;
        temp = strtof(buffer, &endptr);

        if(endptr == buffer)
        {
            printf("Invalid input! Enter a numeric value.\n");
            continue;
        }

        while(isspace((unsigned char)*endptr))
        {
            endptr++;
        }

        if(*endptr != '\0' || errno == ERANGE || !isfinite(temp))
        {
            printf("Invalid input! Try again.\n");
            continue;
        }

        *value = temp;
        return 1;
    }
}


#define TOTAL_SAMPLES 5

int main()
{
    SensorData sensor;
    CircularBuffer buffer;
    FilteredSensorData filtered;
    RMSData rms;
    AlarmStatus alarm;
    SensorFaultStatus fault;
    PerformanceData performance;
    char packet[160];
    SensorData received_sensor;
    int i = 0;
    int successful_transmissions = 0;
    int detected_errors = 0;
    int successful_retransmissions = 0;
    int logged_samples = 0;

    printf("===== INDUSTRIAL DATA ACQUISITION SYSTEM =====\n");

    buffer_init(&buffer);
    start_performance_monitor(&performance);
    while(i < TOTAL_SAMPLES)
    {
        printf("\n--- ACQUISITION CYCLE %d ---\n", i + 1);

        if(!read_sensor_value("Temperature (C): ", &sensor.temperature))
            return 1;

        if(!read_sensor_value("Pressure (bar): ", &sensor.pressure))
            return 1;

        if(!read_sensor_value("Flow (L/min): ", &sensor.flow))
            return 1;

        if(!read_sensor_value("Vibration (mm/s): ", &sensor.vibration))
            return 1;

        if(acquire_sensor_data(&sensor))
        {
            buffer_add(&buffer, &sensor);

            /* STAGE 13: COMMUNICATION PROTOCOL */

            printf("\n===== DATA TRANSMISSION =====\n");

            if(encode_sensor_packet(&sensor, packet, sizeof(packet)))
            {
                printf("Transmitted Packet: %s", packet);

                if(decode_sensor_packet(packet, &received_sensor))
                {
                    printf("Packet Reception: SUCCESS\n");
                    printf("Received Sample ID: %u\n",received_sensor.sample_id);
                    successful_transmissions++;
                }
                else
                {
                    printf("Packet Reception: FAILED\n");
                }
            }
            else
            {
                printf("Packet Encoding Failed!\n");
            }
            /* STAGE 14: COMMUNICATION ERROR TEST */

            printf("\n===== COMMUNICATION ERROR TEST =====\n");

            if(encode_sensor_packet(&sensor, packet, sizeof(packet)))
            {
                simulate_packet_corruption(packet);

                printf("Corrupted Packet: %s", packet);

                if(!decode_sensor_packet(packet, &received_sensor))
                {
                    printf("Error Detection: CHECKSUM MISMATCH\n");
                    printf("Packet Status: REJECTED\n");
                    detected_errors++;

                    if(encode_sensor_packet(&sensor, packet, sizeof(packet)) &&
                       decode_sensor_packet(packet, &received_sensor))
                    {
                        printf("Retransmission: SUCCESS\n");
                        printf("Recovered Sample ID: %u\n",received_sensor.sample_id);
                        successful_retransmissions++;
                    }
                }
            }
            if(log_sensor_data(&sensor))
            {
                if(log_sensor_data(&sensor))
                {
                    printf("Sensor data logged successfully!\n");
                    logged_samples++;
                }
                printf("Sensor data logged successfully!\n");
            }
            else
            {
                printf("Unable to log sensor data!\n");
            }
            printf("\nSample accepted!\n");

            printf("Sample ID: %u\n", sensor.sample_id);
            printf("Temperature: %.2f C\n", sensor.temperature);
            printf("Pressure: %.2f bar\n", sensor.pressure);
            printf("Flow: %.2f L/min\n", sensor.flow);
            printf("Vibration: %.2f mm/s\n", sensor.vibration);

            printf("Timestamp: %s", ctime(&sensor.timestamp));

            i++;
        }
        else
        {
            printf("\nInvalid sensor range! Please enter the readings again.\n");
        }
    }


    buffer_display(&buffer);

    if(calculate_moving_average(&buffer, &filtered))
    {
        printf("\n===== FILTERED SENSOR OUTPUT =====\n");

        printf("Average Temperature: %.2f C\n",
               filtered.temperature);

        printf("Average Pressure: %.2f bar\n",
               filtered.pressure);

        printf("Average Flow: %.2f L/min\n",
               filtered.flow);

        printf("Average Vibration: %.2f mm/s\n",
               filtered.vibration);
    }
    else
    {
        printf("\nUnable to calculate moving average!\n");
    }


    if(calculate_rms(&buffer, &rms))
    {
        printf("\n===== RMS SENSOR OUTPUT =====\n");

        printf("Temperature RMS: %.2f C\n", rms.temperature_rms);
        printf("Pressure RMS: %.2f bar\n", rms.pressure_rms);
        printf("Flow RMS: %.2f L/min\n", rms.flow_rms);
        printf("Vibration RMS: %.2f mm/s\n", rms.vibration_rms);
    }
    else
    {
        printf("\nUnable to calculate RMS!\n");
    }
    check_sensor_alarms(&sensor, &alarm);
    display_alarm_status(&alarm);
    check_sensor_faults(&buffer, &fault);
    display_sensor_faults(&fault);
    stop_performance_monitor(&performance);
    display_performance(&performance);


    /* STAGE 15: FINAL SYSTEM REPORT */

    printf("\n");
    printf("============================================\n");
    printf("       INDUSTRIAL SENSOR SYSTEM\n");
    printf("             FINAL REPORT\n");
    printf("============================================\n");

    printf("\n----- ACQUISITION SUMMARY -----\n");
    printf("Total Accepted Samples: %d\n", i);
    printf("Samples Stored in Buffer: %u\n", buffer.count);

    printf("\n----- DATA LOGGING SUMMARY -----\n");
    printf("Successfully Logged Samples: %d\n", logged_samples);

    printf("\n----- COMMUNICATION SUMMARY -----\n");
    printf("Successful Transmissions: %d\n", successful_transmissions);
    printf("Detected Communication Errors: %d\n", detected_errors);
    printf("Successful Retransmissions: %d\n", successful_retransmissions);

    printf("\n----- SYSTEM PERFORMANCE -----\n");
    printf("Execution Time: %.2f ms\n", performance.elapsed_time_ms);

    printf("\n============================================\n");
    printf("          SYSTEM COMPLETED\n");
    printf("============================================\n");

    return 0;
    }
