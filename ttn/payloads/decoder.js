// ttn/payloads/decoder.js
function decodeUplink(input) {
  var bytes = input.bytes;
  if (bytes.length !== 10) return { errors: ["Invalid length"] };
  
  var version = bytes[0];
  var nodeId = bytes[1];
  var tempRaw = (bytes[2] << 8) | bytes[3];
  if (tempRaw & 0x8000) tempRaw = tempRaw - 0x10000; // Int16
  var humRaw = (bytes[4] << 8) | bytes[5];
  var pressRaw = (bytes[6] << 16) | (bytes[7] << 8) | bytes[8];
  var status = bytes[9];
  
  return {
    data: {
      payload_version: version,
      node_id: nodeId,
      temperature_raw: tempRaw,
      humidity_raw: humRaw,
      pressure_raw: pressRaw,
      status_flags: status
    },
    warnings: [],
    errors: []
  };
}