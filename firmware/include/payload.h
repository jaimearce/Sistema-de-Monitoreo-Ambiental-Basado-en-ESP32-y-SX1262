// firmware/include/payload.h
#ifndef PAYLOAD_H
#define PAYLOAD_H

#include <stdint.h>

#define PAYLOAD_VERSION 0x01
#define NODE_ID 0x01   // rango 0x01-0x03, configurable

struct Payload {
    uint8_t version;
    uint8_t node_id;
    int16_t temperature;
    uint16_t humidity;
    uint24_t pressure;
    uint8_t status;
};

void buildPayload(const SensorData* sensor, Payload* out);
void serializePayload(const Payload* in, uint8_t* buffer, size_t* len);

#endif