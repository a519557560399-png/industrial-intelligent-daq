#include <stdio.h>

#include "alarm_monitor.h"

void check_sensor_alarms(
    const SensorData *sensor,
    AlarmStatus *alarm)
{
    if(sensor == NULL || alarm == NULL)
    {
        return;
    }

    alarm->temperature_alarm =
        (sensor->temperature > 80.0f);

    alarm->pressure_alarm =
        (sensor->pressure > 15.0f);

    alarm->flow_alarm =
        (sensor->flow < 10.0f || sensor->flow > 80.0f);

    alarm->vibration_alarm =
        (sensor->vibration > 20.0f);
}

void display_alarm_status(const AlarmStatus *alarm)
{
    if(alarm == NULL)
    {
        return;
    }

    printf("\n===== SENSOR ALARM STATUS =====\n");

    printf("Temperature: %s\n",
           alarm->temperature_alarm ? "WARNING" : "NORMAL");

    printf("Pressure: %s\n",
           alarm->pressure_alarm ? "WARNING" : "NORMAL");

    printf("Flow: %s\n",
           alarm->flow_alarm ? "WARNING" : "NORMAL");

    printf("Vibration: %s\n",
           alarm->vibration_alarm ? "WARNING" : "NORMAL");
}
