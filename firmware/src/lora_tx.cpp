// firmware/src/lora_tx.cpp
#include "lora_tx.h"
#include <RadioLib.h>
#include "secrets.h"

#define CS 5
#define RST 14
#define BUSY 2
#define DIO1 4

SX1262 radio = new Module(CS, RST, BUSY, DIO1);
LoRaWANNode node(&radio, &AU915); 

bool initLoRaWAN() {
    int state = radio.begin();
    if (state != RADIOLIB_ERR_NONE) return false;
    // Ejecución OTAA real
    state = node.beginOTAA(joinEUI, devEUI, nwkKey, appKey);
    return (state == RADIOLIB_ERR_NONE);
}

bool sendLoRaWAN(uint8_t* data, size_t len) {
    // FPort = 1. Confirmación = false. Procesamiento MAC interno.
    int state = node.sendReceive(data, len, 1, false);
    return (state == RADIOLIB_ERR_NONE);
}