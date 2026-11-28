#include <stdio.h>

#include "sensor_logger.h"

int log_sensor_data(const SensorData *sensor)
{
    FILE *file;

    if(sensor == NULL)
    {
        return 0;
    }

    file = fopen("sensor_log.csv", "a+");

    if(file == NULL)
    {
        return 0;
    }

    fseek(file, 0, SEEK_END);

    if(ftell(file) == 0)
    {
        fprintf(file,
                "Sample_ID,Timestamp,Temperature,Pressure,Flow,Vibration\n");
    }

    fprintf(file, "%u,%lld,%.2f,%.2f,%.2f,%.2f\n",
            sensor->sample_id,
            (long long)sensor->timestamp,
            sensor->temperature,
            sensor->pressure,
            sensor->flow,
            sensor->vibration);

    fclose(file);

    return 1;
}
