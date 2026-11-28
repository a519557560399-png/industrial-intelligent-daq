#include <stdio.h>
#include <string.h>
#include <time.h>

#include "communication_protocol.h"

int encode_sensor_packet(
    const SensorData *sensor,
    char *packet,
    size_t packet_size)
{
    char payload[120];
    unsigned char checksum = 0;
    int i;
    int length;

    if(sensor == NULL || packet == NULL)
    {
        return 0;
    }

    snprintf(payload, sizeof(payload),
             "%u,%lld,%.2f,%.2f,%.2f,%.2f",
             sensor->sample_id,
             (long long)sensor->timestamp,
             sensor->temperature,
             sensor->pressure,
             sensor->flow,
             sensor->vibration);

    for(i = 0; payload[i] != '\0'; i++)
    {
        checksum ^= (unsigned char)payload[i];
    }

    length = snprintf(packet, packet_size,
                      "@%s*%02X\n",
                      payload, checksum);

    if(length < 0 || (size_t)length >= packet_size)
    {
        return 0;
    }

    return 1;
}

int decode_sensor_packet(
    const char *packet,
    SensorData *received_sensor)
{
    char payload[120];
    const char *start;
    const char *end;
    unsigned char checksum = 0;
    unsigned int received_checksum;
    unsigned int sample_id;
    long long timestamp;
    int i;
    int fields;

    if(packet == NULL || received_sensor == NULL)
    {
        return 0;
    }

    if(packet[0] != '@')
    {
        return 0;
    }

    start = packet + 1;
    end = strchr(start, '*');

    if(end == NULL || end - start >= (int)sizeof(payload))
    {
        return 0;
    }

    for(i = 0; start[i] != '*' && start[i] != '\0'; i++)
    {
        checksum ^= (unsigned char)start[i];
    }

    if(sscanf(end + 1, "%2x", &received_checksum) != 1)
    {
        return 0;
    }

    if(checksum != received_checksum)
    {
        return 0;
    }

    memcpy(payload, start, end - start);
    payload[end - start] = '\0';

    fields = sscanf(payload,
                    "%u,%lld,%f,%f,%f,%f",
                    &sample_id,
                    &timestamp,
                    &received_sensor->temperature,
                    &received_sensor->pressure,
                    &received_sensor->flow,
                    &received_sensor->vibration);

    if(fields != 6)
    {
        return 0;
    }

    received_sensor->sample_id = sample_id;
    received_sensor->timestamp = (time_t)timestamp;

    return 1;
}
void simulate_packet_corruption(char *packet)
{
    if(packet == NULL)
    {
        return;
    }

    packet[2] = (packet[2] == '9') ? '8' : '9';
}
