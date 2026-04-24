// firmware/include/sensors.h
#ifndef SENSORS_H
#define SENSORS_H

#include <Wire.h>

struct SensorData {
    int16_t temperature_raw;  // °C * 10
    uint16_t humidity_raw;    // % * 10
    uint24_t pressure_raw;    // hPa * 10
    bool i2c_error;
    bool bypass_active;
};

bool initSensors();
SensorData readSensors();

#endif