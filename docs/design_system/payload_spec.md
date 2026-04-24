// Estructura binaria de entrada (Nodo -> Gateway -> TTN)
// Longitud: 10 Bytes. Formato: Hexadecimal.
{
  "hex_schema": [
    "byte_0: payload_version (uint8)",
    "byte_1: node_id (uint8)",
    "byte_2: temperature_raw_high (uint8)",
    "byte_3: temperature_raw_low (uint8)",
    "byte_4: humidity_raw_high (uint8)",
    "byte_5: humidity_raw_low (uint8)",
    "byte_6: pressure_raw_high (uint8)",
    "byte_7: pressure_raw_mid (uint8)",
    "byte_8: pressure_raw_low (uint8)",
    "byte_9: status_flags (uint8)"
  ],
  "constraints": {
    "payload_version": "0x01",
    "node_id": "Rango 0x01 - 0x03 (Topología 3 nodos)",
    "temperature_raw": "Int16, Unidad: °C * 10 (Ej: 25.4°C = 0x00FE)",
    "humidity_raw": "UInt16, Unidad: % * 10 (Ej: 50.5% = 0x01F9)",
    "pressure_raw": "UInt24, Unidad: hPa * 10 (Ej: 1013.2 hPa = 0x0027A4)",
    "status_flags": "Bit 0: Error I2C, Bit 1: Bypass sensor"
  }
}

// Estructura JSON de salida (TTN Decoder -> Backend)
// Nombres de variables estrictos para consistencia Nodo/Gateway
{
  "json_output_schema": {
    "payload_version": "integer",
    "node_id": "integer",
    "temperature_raw": "integer",
    "humidity_raw": "integer",
    "pressure_raw": "integer",
    "status_flags": "integer"
  }
}