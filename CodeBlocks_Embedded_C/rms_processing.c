
#include <math.h>

#include "rms_processing.h"

int calculate_rms(
    const CircularBuffer *buffer,
    RMSData *result)
{
    unsigned int i;
    unsigned int index;

    float temp_sum = 0.0f;
    float pressure_sum = 0.0f;
    float flow_sum = 0.0f;
    float vibration_sum = 0.0f;

    unsigned int start;

    if(buffer == NULL || result == NULL || buffer->count == 0)
    {
        return 0;
    }

    start = (buffer->head + BUFFER_SIZE - buffer->count)
            % BUFFER_SIZE;

    for(i = 0; i < buffer->count; i++)
    {
        index = (start + i) % BUFFER_SIZE;

        temp_sum += buffer->samples[index].temperature *
                    buffer->samples[index].temperature;

        pressure_sum += buffer->samples[index].pressure *
                        buffer->samples[index].pressure;

        flow_sum += buffer->samples[index].flow *
                    buffer->samples[index].flow;

        vibration_sum += buffer->samples[index].vibration *
                         buffer->samples[index].vibration;
    }

    result->temperature_rms =
        sqrtf(temp_sum / buffer->count);

    result->pressure_rms =
        sqrtf(pressure_sum / buffer->count);

    result->flow_rms =
        sqrtf(flow_sum / buffer->count);

    result->vibration_rms =
        sqrtf(vibration_sum / buffer->count);

    return 1;
}

