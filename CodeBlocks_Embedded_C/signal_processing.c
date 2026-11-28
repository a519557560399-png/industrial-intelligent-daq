
#include "signal_processing.h"

int calculate_moving_average(
    const CircularBuffer *buffer,
    FilteredSensorData *filtered)
{
    unsigned int i;
    unsigned int index;

    float temp_sum = 0.0f;
    float pressure_sum = 0.0f;
    float flow_sum = 0.0f;
    float vibration_sum = 0.0f;

    unsigned int start;

    if(buffer == NULL || filtered == NULL || buffer->count == 0)
    {
        return 0;
    }

    start = (buffer->head + BUFFER_SIZE - buffer->count)
            % BUFFER_SIZE;

    for(i = 0; i < buffer->count; i++)
    {
        index = (start + i) % BUFFER_SIZE;

        temp_sum += buffer->samples[index].temperature;
        pressure_sum += buffer->samples[index].pressure;
        flow_sum += buffer->samples[index].flow;
        vibration_sum += buffer->samples[index].vibration;
    }

    filtered->temperature = temp_sum / buffer->count;
    filtered->pressure = pressure_sum / buffer->count;
    filtered->flow = flow_sum / buffer->count;
    filtered->vibration = vibration_sum / buffer->count;

    return 1;
}

