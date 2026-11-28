
#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

#include "sensor_data.h"

#define BUFFER_SIZE 3

typedef struct
{
    SensorData samples[BUFFER_SIZE];

    unsigned int head;
    unsigned int count;

} CircularBuffer;

void buffer_init(CircularBuffer *buffer);

void buffer_add(CircularBuffer *buffer, SensorData *sensor);

void buffer_display(CircularBuffer *buffer);

#endif


