
#include <time.h>

#include "sensor_acquisition.h"
#include "sensor_validation.h"

int acquire_sensor_data(SensorData *sensor)
{
    static unsigned int sample_counter = 0;

    if(!validate_sensor_data(sensor))
    {
        return 0;
    }

    sample_counter++;

    sensor->sample_id = sample_counter;
    sensor->timestamp = time(NULL);

    return 1;
}
