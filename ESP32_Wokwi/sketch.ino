
#include <Wire.h>
#include "DHTesp.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------------- PIN CONFIGURATION ----------------

#define DHT_PIN 15
#define SDA_PIN 21
#define SCL_PIN 22

#define PRESSURE_PIN 34
#define FLOW_PIN 35

// ---------------- SYSTEM CONFIGURATION ----------------

#define BUFFER_SIZE 3

#define VIBRATION_SAMPLES 100
#define VIBRATION_SAMPLE_DELAY 10
#define VIBRATION_LIMIT 5.0

#define PRESSURE_MAX 10.0
#define FLOW_MAX 100.0

// ---------------- SENSOR OBJECTS ----------------

DHTesp dhtSensor;
Adafruit_MPU6050 mpu;

// ---------------- MOVING AVERAGE BUFFERS ----------------

float temperatureBuffer[BUFFER_SIZE] = {0};
float pressureBuffer[BUFFER_SIZE] = {0};
float flowBuffer[BUFFER_SIZE] = {0};

int sampleIndex = 0;
int sampleCount = 0;

// ---------------- SYSTEM VARIABLES ----------------

unsigned long sampleID = 0;
bool pressureFaultInjection = false;

// ---------------- SENSOR VALIDATION ----------------

bool validateSensor(float value, float minValue, float maxValue)
{
    if (isnan(value))
        return false;

    if (value < minValue || value > maxValue)
        return false;

    return true;
}

// ---------------- VIBRATION RMS ----------------

float calculateVibrationRMS()
{
    float x[VIBRATION_SAMPLES];
    float y[VIBRATION_SAMPLES];
    float z[VIBRATION_SAMPLES];

    float meanX = 0;
    float meanY = 0;
    float meanZ = 0;

    for (int i = 0; i < VIBRATION_SAMPLES; i++)
    {
        sensors_event_t accel;
        sensors_event_t gyro;
        sensors_event_t mpuTemp;

        mpu.getEvent(&accel, &gyro, &mpuTemp);

        x[i] = accel.acceleration.x;
        y[i] = accel.acceleration.y;
        z[i] = accel.acceleration.z;

        meanX += x[i];
        meanY += y[i];
        meanZ += z[i];

        delay(VIBRATION_SAMPLE_DELAY);
    }

    meanX /= VIBRATION_SAMPLES;
    meanY /= VIBRATION_SAMPLES;
    meanZ /= VIBRATION_SAMPLES;

    float sumOfSquares = 0;

    for (int i = 0; i < VIBRATION_SAMPLES; i++)
    {
        float dx = x[i] - meanX;
        float dy = y[i] - meanY;
        float dz = z[i] - meanZ;

        sumOfSquares += dx * dx + dy * dy + dz * dz;
    }

    return sqrt(sumOfSquares / VIBRATION_SAMPLES);
}

// ---------------- MOVING AVERAGE ----------------

float calculateAverage(float buffer[])
{
    float sum = 0;
    int count = 0;

    for (int i = 0; i < sampleCount; i++)
    {
        if (!isnan(buffer[i]))
        {
            sum += buffer[i];
            count++;
        }
    }

    if (count == 0)
        return NAN;

    return sum / count;
}

// ---------------- PACKET CHECKSUM ----------------

unsigned char calculateChecksum(const char *data)
{
    unsigned char checksum = 0;

    while (*data)
    {
        checksum ^= (unsigned char)*data;
        data++;
    }

    return checksum;
}

// ---------------- PACKET VERIFICATION ----------------

bool verifyPacket(const char *packet)
{
    if (packet[0] != '@')
        return false;

    const char *star = strrchr(packet, '*');

    if (star == NULL || strlen(star) != 3)
        return false;

    char payload[180];

    size_t length = star - (packet + 1);

    if (length >= sizeof(payload))
        return false;

    memcpy(payload, packet + 1, length);
    payload[length] = '\0';

    unsigned int receivedChecksum =
        (unsigned int)strtoul(star + 1, NULL, 16);

    unsigned int calculatedChecksum =
        calculateChecksum(payload);

    return receivedChecksum == calculatedChecksum;
}

// ---------------- SETUP ----------------

void setup()
{
    Serial.begin(115200);

    dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

    Wire.begin(SDA_PIN, SCL_PIN);

    if (!mpu.begin())
    {
        Serial.println("MPU6050 INITIALIZATION FAILED!");

        while (1)
            delay(100);
    }

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    analogReadResolution(12);

    Serial.println("\nINDUSTRIAL SENSOR MONITORING SYSTEM");
    Serial.println("SYSTEM INITIALIZED SUCCESSFULLY");

    Serial.println("\nCSV DATA LOG");
    Serial.println("ID,Temperature,Humidity,Pressure,Flow,Vibration,Alarm");

    Serial.println("\nEnter 'p' to toggle pressure fault injection.");
}

// ---------------- MAIN LOOP ----------------

void loop()
{
    unsigned long cycleStart = millis();

    // Fault injection command
    while (Serial.available())
    {
        char command = Serial.read();

        if (command == 'p' || command == 'P')
        {
            pressureFaultInjection = !pressureFaultInjection;

            Serial.println(
                pressureFaultInjection ?
                "PRESSURE FAULT INJECTION ENABLED" :
                "PRESSURE FAULT INJECTION DISABLED"
            );
        }
    }

    // 1. SENSOR DATA ACQUISITION

    TempAndHumidity dhtData =
        dhtSensor.getTempAndHumidity();

    bool dhtOK = (dhtSensor.getStatus() == 0);

    float vibrationRMS = calculateVibrationRMS();

    int pressureRaw = analogRead(PRESSURE_PIN);
    int flowRaw = analogRead(FLOW_PIN);

    float pressure = (pressureRaw / 4095.0) * PRESSURE_MAX;
    float flow = (flowRaw / 4095.0) * FLOW_MAX;

    if (pressureFaultInjection)
        pressure = 12.0;

    // 2. SENSOR VALIDATION

    bool temperatureOK =
        dhtOK && validateSensor(dhtData.temperature, -10, 80);

    bool humidityOK =
        dhtOK && validateSensor(dhtData.humidity, 0, 100);

    bool pressureOK =
        validateSensor(pressure, 0, PRESSURE_MAX);

    bool flowOK =
        validateSensor(flow, 0, FLOW_MAX);

    bool accelerationOK =
        validateSensor(vibrationRMS, 0, 20);

    // 3. MOVING AVERAGE FILTERING

    temperatureBuffer[sampleIndex] =
        temperatureOK ? dhtData.temperature : NAN;

    pressureBuffer[sampleIndex] = pressure;
    flowBuffer[sampleIndex] = flow;

    sampleIndex = (sampleIndex + 1) % BUFFER_SIZE;

    if (sampleCount < BUFFER_SIZE)
        sampleCount++;

    float temperatureAverage =
        calculateAverage(temperatureBuffer);

    float pressureAverage =
        calculateAverage(pressureBuffer);

    float flowAverage =
        calculateAverage(flowBuffer);

    // 4. VIBRATION FAULT DETECTION

    bool vibrationFault =
        vibrationRMS > VIBRATION_LIMIT;

    // 5. CENTRALIZED ALARM MANAGEMENT

    bool systemAlarm =
        !temperatureOK ||
        !humidityOK ||
        !pressureOK ||
        !flowOK ||
        !accelerationOK ||
        vibrationFault;

    // 6. STRUCTURED DATA PACKET

    sampleID++;

    char payload[180];
    char dataPacket[200];

    snprintf(
        payload,
        sizeof(payload),
        "%lu,%lu,%.2f,%.2f,%.2f,%.2f,%.2f,%d",
        sampleID,
        millis(),
        dhtData.temperature,
        dhtData.humidity,
        pressure,
        flow,
        vibrationRMS,
        systemAlarm ? 1 : 0
    );

    unsigned char checksum =
        calculateChecksum(payload);

    snprintf(
        dataPacket,
        sizeof(dataPacket),
        "@%s*%02X",
        payload,
        checksum
    );

    // 7. SIMULATED DATA TRANSMISSION

    Serial.println("\n========== DATA TRANSMISSION ==========");

    Serial.print("Transmitted Packet: ");
    Serial.println(dataPacket);

    // 8. PACKET INTEGRITY VERIFICATION

    bool packetOK = verifyPacket(dataPacket);

    if (packetOK)
        Serial.println("Packet Reception: SUCCESS");
    else
        Serial.println("Packet Reception: FAILED");

    Serial.println("=======================================");

    // 9. SENSOR OUTPUT

    Serial.println("\n========== SENSOR READINGS ==========");

    Serial.print("Temperature: ");
    Serial.print(dhtData.temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(dhtData.humidity);
    Serial.println(" %");

    Serial.print("Vibration RMS: ");
    Serial.print(vibrationRMS);
    Serial.println(" m/s^2");

    Serial.print("Pressure: ");
    Serial.print(pressure);
    Serial.println(" bar");

    Serial.print("Flow: ");
    Serial.print(flow);
    Serial.println(" L/min");

    Serial.println("\n========== FILTERED OUTPUT ==========");

    Serial.print("Temperature Average: ");
    Serial.println(temperatureAverage);

    Serial.print("Pressure Average: ");
    Serial.println(pressureAverage);

    Serial.print("Flow Average: ");
    Serial.println(flowAverage);

    // 10. SENSOR STATUS

    Serial.println("\n========== SENSOR STATUS ==========");

    Serial.println(temperatureOK ? "Temperature: NORMAL" : "Temperature: FAULT");
    Serial.println(humidityOK ? "Humidity: NORMAL" : "Humidity: FAULT");
    Serial.println(pressureOK ? "Pressure: NORMAL" : "Pressure: FAULT");
    Serial.println(flowOK ? "Flow: NORMAL" : "Flow: FAULT");
    Serial.println(accelerationOK ? "Acceleration: NORMAL" : "Acceleration: FAULT");

    Serial.println(
        vibrationFault ?
        "VIBRATION: WARNING - HIGH VIBRATION DETECTED" :
        "VIBRATION: NORMAL"
    );

    // 11. SYSTEM ALARM

    Serial.println("\n========== SYSTEM ALARM ==========");

    Serial.println(
        systemAlarm ?
        "SYSTEM STATUS: ALARM ACTIVE" :
        "SYSTEM STATUS: ALL PARAMETERS NORMAL"
    );

    // 12. CSV DATA LOGGING

    Serial.println("\n========== CSV DATA LOGGING ==========");

    Serial.print(sampleID);
    Serial.print(",");

    Serial.print(dhtData.temperature);
    Serial.print(",");

    Serial.print(dhtData.humidity);
    Serial.print(",");

    Serial.print(pressure);
    Serial.print(",");

    Serial.print(flow);
    Serial.print(",");

    Serial.print(vibrationRMS);
    Serial.print(",");

    Serial.println(systemAlarm ? 1 : 0);

    // 13. SYSTEM PERFORMANCE MONITORING

    unsigned long cycleTime = millis() - cycleStart;

    Serial.println("\n========== PERFORMANCE ==========");

    Serial.print("Processing Time: ");
    Serial.print(cycleTime);
    Serial.println(" ms");

    Serial.print("Sample Count: ");
    Serial.println(sampleCount);

    Serial.println("=================================");

    delay(2000);
}
