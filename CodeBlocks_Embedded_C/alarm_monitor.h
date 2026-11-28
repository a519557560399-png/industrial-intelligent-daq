#ifndef ALARM_MONITOR_H
#define ALARM_MONITOR_H

#include "sensor_data.h"

typedef struct
{
    int temperature_alarm;
    int pressure_alarm;
    int flow_alarm;
    int vibration_alarm;

} AlarmStatus;

void check_sensor_alarms(
    const SensorData *sensor,
    AlarmStatus *alarm
);

void display_alarm_status(const AlarmStatus *alarm);

#endif
