// firmware/src/payload.cpp
#include "payload.h"
#include "sensors.h"

void buildPayload(const SensorData* sensor, Payload* out) {
    out->version = PAYLOAD_VERSION;
    out->node_id = NODE_ID;
    out->temperature = sensor->temperature_raw;
    out->humidity = sensor->humidity_raw;
    out->pressure = sensor->pressure_raw;
    out->status = 0;
    if (sensor->i2c_error) out->status |= 0x01;
    if (sensor->bypass_active) out->status |= 0x02;
}

void serializePayload(const Payload* in, uint8_t* buffer, size_t* len) {
    buffer[0] = in->version;
    buffer[1] = in->node_id;
    buffer[2] = (in->temperature >> 8) & 0xFF;
    buffer[3] = in->temperature & 0xFF;
    buffer[4] = (in->humidity >> 8) & 0xFF;
    buffer[5] = in->humidity & 0xFF;
    buffer[6] = (in->pressure >> 16) & 0xFF;
    buffer[7] = (in->pressure >> 8) & 0xFF;
    buffer[8] = in->pressure & 0xFF;
    buffer[9] = in->status;
    *len = 10;
}