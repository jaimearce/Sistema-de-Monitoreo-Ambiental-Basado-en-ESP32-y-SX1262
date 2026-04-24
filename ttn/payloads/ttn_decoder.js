// ttn_decoder.js
// Decoder TTN (Uplink) basado en payload_spec.md

function decodeUplink(input) {
  const bytes = input.bytes;

  if (bytes.length !== 10) {
    return { errors: ["Invalid payload length"] };
  }

  const payload_version = bytes[0];
  const node_id = bytes[1];

  let temperature_raw = (bytes[2] << 8) | bytes[3];
  // Forzar conversión a Int16 con signo (Complemento a 2)
  if (temperature_raw > 32767) {
    temperature_raw -= 65536;
  }
  
  const humidity_raw = (bytes[4] << 8) | bytes[5];
  const pressure_raw = (bytes[6] << 16) | (bytes[7] << 8) | bytes[8];
  const status_flags = bytes[9];

  return {
    data: {
      payload_version,
      node_id,
      temperature_raw,
      humidity_raw,
      pressure_raw,
      status_flags,
      // valores normalizados
      temperature_c: temperature_raw / 10,
      humidity_pct: humidity_raw / 10,
      pressure_hpa: pressure_raw / 10,
      flags: {
        i2c_error: (status_flags & 0x01) !== 0,
        sensor_bypass: (status_flags & 0x02) !== 0
      }
    }
  };
}