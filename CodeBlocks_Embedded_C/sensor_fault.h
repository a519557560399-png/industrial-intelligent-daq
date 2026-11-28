#ifndef SENSOR_FAULT_H
#define SENSOR_FAULT_H

#include "circular_buffer.h"

typedef struct
{
    int temperature_fault;
    int pressure_fault;
    int flow_fault;
    int vibration_fault;

} SensorFaultStatus;

void check_sensor_faults(
    const CircularBuffer *buffer,
    SensorFaultStatus *fault
);

void display_sensor_faults(
    const SensorFaultStatus *fault
);

#endif
