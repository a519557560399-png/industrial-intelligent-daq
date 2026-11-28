#include <stdio.h>
#include <math.h>

#include "sensor_fault.h"

#define TOLERANCE 0.001f

static int is_stuck(float a, float b, float c)
{
    return (fabsf(a - b) <= TOLERANCE &&
            fabsf(b - c) <= TOLERANCE);
}

void check_sensor_faults(
    const CircularBuffer *buffer,
    SensorFaultStatus *fault)
{
    unsigned int start;

    if(buffer == NULL || fault == NULL)
    {
        return;
    }

    fault->temperature_fault = 0;
    fault->pressure_fault = 0;
    fault->flow_fault = 0;
    fault->vibration_fault = 0;

    if(buffer->count < 3)
    {
        return;
    }

    start = (buffer->head + BUFFER_SIZE - 3) % BUFFER_SIZE;

    fault->temperature_fault = is_stuck(
        buffer->samples[start].temperature,
        buffer->samples[(start + 1) % BUFFER_SIZE].temperature,
        buffer->samples[(start + 2) % BUFFER_SIZE].temperature
    );

    fault->pressure_fault = is_stuck(
        buffer->samples[start].pressure,
        buffer->samples[(start + 1) % BUFFER_SIZE].pressure,
        buffer->samples[(start + 2) % BUFFER_SIZE].pressure
    );

    fault->flow_fault = is_stuck(
        buffer->samples[start].flow,
        buffer->samples[(start + 1) % BUFFER_SIZE].flow,
        buffer->samples[(start + 2) % BUFFER_SIZE].flow
    );

    fault->vibration_fault = is_stuck(
        buffer->samples[start].vibration,
        buffer->samples[(start + 1) % BUFFER_SIZE].vibration,
        buffer->samples[(start + 2) % BUFFER_SIZE].vibration
    );
}

void display_sensor_faults(const SensorFaultStatus *fault)
{
    if(fault == NULL)
    {
        return;
    }

    printf("\n===== SENSOR FAULT DIAGNOSTICS =====\n");

    printf("Temperature: %s\n",
           fault->temperature_fault ? "POSSIBLE STUCK SENSOR" : "NORMAL");

    printf("Pressure: %s\n",
           fault->pressure_fault ? "POSSIBLE STUCK SENSOR" : "NORMAL");

    printf("Flow: %s\n",
           fault->flow_fault ? "POSSIBLE STUCK SENSOR" : "NORMAL");

    printf("Vibration: %s\n",
           fault->vibration_fault ? "POSSIBLE STUCK SENSOR" : "NORMAL");
}
