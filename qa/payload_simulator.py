#!/usr/bin/env python3
# ttn/simulator/payload_simulator.py
import struct
import random

def build_payload(version=0x01, node_id=0x01, temp_c=25.4, hum_percent=50.5, pressure_hpa=1013.2, i2c_error=False, bypass=False):
    temp_raw = int(temp_c * 10)
    hum_raw = int(hum_percent * 10)
    press_raw = int(pressure_hpa * 10)
    status = (1 if i2c_error else 0) | (2 if bypass else 0)
    # Int16 para temp (little-endian)
    temp_bytes = struct.pack('<h', temp_raw)
    hum_bytes = struct.pack('<H', hum_raw)
    press_bytes = struct.pack('<I', press_raw)[0:3]  # UInt24 little-endian
    payload = bytes([
        version & 0xFF,
        node_id & 0xFF,
        temp_bytes[0], temp_bytes[1],
        hum_bytes[0], hum_bytes[1],
        press_bytes[0], press_bytes[1], press_bytes[2],
        status & 0xFF
    ])
    return payload

def simulate_cases():
    cases = [
        ("Normal 25.4°C, 50.5%, 1013.2hPa", 25.4, 50.5, 1013.2, False, False),
        ("Bajo cero -5.2°C", -5.2, 60.0, 1020.0, False, False),
        ("Error I2C", 0, 0, 0, True, True),
        ("Alta humedad 99.9%", 30.0, 99.9, 1005.0, False, False),
    ]
    for desc, t, h, p, err, bypass in cases:
        pld = build_payload(node_id=random.randint(1,3), temp_c=t, hum_percent=h, pressure_hpa=p, i2c_error=err, bypass=bypass)
        hex_str = pld.hex()
        print(f"{desc}: {hex_str.upper()} ({len(pld)} bytes)")

if __name__ == "__main__":
    simulate_cases()