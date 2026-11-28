
#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

#include <time.h>

typedef struct
{
    unsigned int sample_id;

    time_t timestamp;

    float temperature;
    float pressure;
    float flow;
    float vibration;

} SensorData;

#endif
