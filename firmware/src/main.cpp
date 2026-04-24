// firmware/src/main.cpp
#include <Arduino.h>
#include "sensors.h"
#include "payload.h"
#include "lora_tx.h"

unsigned long last_tx = 0;
const unsigned long TX_INTERVAL = 60000;

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    if (!initSensors()) Serial.println("ERROR: sensors init");
    
    Serial.println("Joining TTN...");
    if (!initLoRaWAN()) {
        Serial.println("ERROR: Join Failed");
        while(true); // Bloqueo intencional por fallo crítico de red
    }
}

void loop() {
    // Control de tiempo no bloqueante. Libera CPU.
    if (millis() - last_tx >= TX_INTERVAL) {
        last_tx = millis();
        
        SensorData sensorData = readSensors();
        Payload pld;
        buildPayload(&sensorData, &pld);
        
        uint8_t buffer[10];
        size_t len;
        serializePayload(&pld, buffer, &len);
        
        if (sendLoRaWAN(buffer, len)) {
            Serial.println("TX OK");
        } else {
            Serial.println("TX FAIL");
        }
    }
}