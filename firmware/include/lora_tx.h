// firmware/include/lora_tx.h
#ifndef LORA_TX_H
#define LORA_TX_H
#include <stdint.h>
#include <stddef.h>
bool initLoRaWAN();
bool sendLoRaWAN(uint8_t* data, size_t len);
#endif