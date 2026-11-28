#ifndef COMMUNICATION_PROTOCOL_H
#define COMMUNICATION_PROTOCOL_H

#include <stddef.h>
#include "sensor_data.h"

int encode_sensor_packet(
    const SensorData *sensor,
    char *packet,
    size_t packet_size
);

int decode_sensor_packet(
    const char *packet,
    SensorData *received_sensor
);
void simulate_packet_corruption(char *packet);
#endif
