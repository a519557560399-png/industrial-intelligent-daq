
#include "sensor_validation.h"

int validate_sensor_data(SensorData *sensor)
{
    if(sensor->temperature < 0.0f ||
       sensor->temperature > 150.0f)
    {
        return 0;
    }

    if(sensor->pressure < 0.0f ||
       sensor->pressure > 20.0f)
    {
        return 0;
    }

    if(sensor->flow < 0.0f ||
       sensor->flow > 100.0f)
    {
        return 0;
    }

    if(sensor->vibration < 0.0f ||
       sensor->vibration > 50.0f)
    {
        return 0;
    }

    return 1;
}

