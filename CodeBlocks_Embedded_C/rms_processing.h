
#ifndef RMS_PROCESSING_H
#define RMS_PROCESSING_H

#include "circular_buffer.h"

typedef struct
{
    float temperature_rms;
    float pressure_rms;
    float flow_rms;
    float vibration_rms;

} RMSData;

int calculate_rms(
    const CircularBuffer *buffer,
    RMSData *result
);

#endif

