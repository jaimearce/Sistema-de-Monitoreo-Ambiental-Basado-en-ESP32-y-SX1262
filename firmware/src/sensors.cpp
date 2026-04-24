// firmware/src/sensors.cpp
#include "sensors.h"
#include <Adafruit_AHT20.h>
#include <Adafruit_BMP280.h>

Adafruit_AHT20 aht;
Adafruit_BMP280 bmp;

bool initSensors() {
    Wire.begin();
    bool ok = true;
    if (!aht.begin()) ok = false;
    if (!bmp.begin(0x76)) ok = false;  // dirección BMP280 común
    return ok;
}

SensorData readSensors() {
    SensorData data = {0, 0, 0, false, false};
    bool aht_ok = aht.getTemperature(&data.temperature_raw) && aht.getHumidity(&data.humidity_raw);
    if (!aht_ok) {
        data.i2c_error = true;
        data.temperature_raw = -32768; // valor inválido
        data.humidity_raw = 0;
    } else {
        data.temperature_raw = (int16_t)(data.temperature_raw * 10.0f);
        data.humidity_raw = (uint16_t)(data.humidity_raw * 10.0f);
    }
    
    float pressure_hpa = bmp.readPressure() / 100.0f;
    if (isnan(pressure_hpa)) {
        data.i2c_error = true;
        data.pressure_raw = 0;
    } else {
        data.pressure_raw = (uint24_t)(pressure_hpa * 10.0f);
    }
    
    data.bypass_active = data.i2c_error; // si error, bypass
    return data;
}