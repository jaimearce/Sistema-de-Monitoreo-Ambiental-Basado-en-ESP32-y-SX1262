// firmware/include/downlink.h
#ifndef DOWNLINK_H
#define DOWNLINK_H

#include <stdint.h>

// Payload downlink: 2 bytes (optimizado)
// Byte 0: command_flags (bitmask)
// Byte 1: param (según comando)
#define CMD_REJOIN      0x01
#define CMD_RESET       0x02
#define CMD_SET_INTERVAL 0x04

struct DownlinkCmd {
    uint8_t flags;
    uint8_t param;  // solo para SET_INTERVAL (minutos)
};

bool parseDownlink(const uint8_t* buffer, size_t len, DownlinkCmd* cmd);
void executeDownlink(const DownlinkCmd* cmd);

#endif