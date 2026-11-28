
#include <stdio.h>
#include <time.h>

#include "circular_buffer.h"

void buffer_init(CircularBuffer *buffer)
{
    buffer->head = 0;
    buffer->count = 0;
}

void buffer_add(CircularBuffer *buffer, SensorData *sensor)
{
    buffer->samples[buffer->head] = *sensor;

    buffer->head = (buffer->head + 1) % BUFFER_SIZE;

    if(buffer->count < BUFFER_SIZE)
    {
        buffer->count++;
    }
}

void buffer_display(CircularBuffer *buffer)
{
    unsigned int i;
    unsigned int index;

    unsigned int start =
        (buffer->head + BUFFER_SIZE - buffer->count) % BUFFER_SIZE;

    printf("\n===== STORED SENSOR READINGS =====\n");

    for(i = 0; i < buffer->count; i++)
    {
        index = (start + i) % BUFFER_SIZE;

        printf("\nSample ID: %u\n",
               buffer->samples[index].sample_id);

        printf("Temperature: %.2f C\n",
               buffer->samples[index].temperature);

        printf("Pressure: %.2f bar\n",
               buffer->samples[index].pressure);

        printf("Flow: %.2f L/min\n",
               buffer->samples[index].flow);

        printf("Vibration: %.2f mm/s\n",
               buffer->samples[index].vibration);

        printf("Timestamp: %s",
               ctime(&buffer->samples[index].timestamp));
    }
}

