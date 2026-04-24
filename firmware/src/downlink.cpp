// firmware/src/downlink.cpp
#include "downlink.h"
#include <Arduino.h>

bool parseDownlink(const uint8_t* buffer, size_t len, DownlinkCmd* cmd) {
    if (len < 2) return false;
    cmd->flags = buffer[0];
    cmd->param = buffer[1];
    return true;
}

void executeDownlink(const DownlinkCmd* cmd) {
    if (cmd->flags & CMD_REJOIN) {
        // forzar rejoin OTAA
        ESP.restart();  // o llamar a join explícito
    }
    if (cmd->flags & CMD_RESET) {
        ESP.restart();
    }
    if (cmd->flags & CMD_SET_INTERVAL) {
        uint8_t interval_min = cmd->param;
        // guardar en RTC memory o EEPROM
        // modificar delay en loop() dinámicamente
    }
}