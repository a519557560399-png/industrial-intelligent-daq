

#ifndef SIGNAL_PROCESSING_H
#define SIGNAL_PROCESSING_H

#include "circular_buffer.h"

typedef struct
{
    float temperature;
    float pressure;
    float flow;
    float vibration;

} FilteredSensorData;

int calculate_moving_average(
    const CircularBuffer *buffer,
    FilteredSensorData *filtered
);

#endif
