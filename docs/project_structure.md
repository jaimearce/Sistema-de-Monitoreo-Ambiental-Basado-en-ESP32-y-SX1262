monitoreo-ambiental-ufps/
├── firmware/                      // Nodo ESP32 + SX1262
│   ├── include/
│   │   ├── sensors.h              // Definición struct datos_AHT20_BMP280
│   │   ├── payload.h              // Definición struct payload_lora, mapeo bytes
│   │   ├── lora_tx.h              // Cabeceras de transmisión LoRaWAN
│   │   ├── downlink.h             // Cabeceras de recepción remota
│   │   └── secrets.h              // Aislamiento de llaves (joinEUI, devEUI, appKey)
│   ├── src/
│   │   ├── main.cpp               // Orquestación (NO IMPLEMENTAR LÓGICA)
│   │   ├── sensors.cpp            // Lectura I2C (NO IMPLEMENTAR DRIVERS)
│   │   ├── payload.cpp            // Serialización de array de 10 bytes
│   │   ├── lora_tx.cpp            // Empaquetado y envío LMIC/RadioLib
│   │   ├── downlink.cpp           // Ejecución de comandos (rejoin, reset)
│   │   └── secrets.cpp            // Credenciales asignadas
│   └── platformio.ini
├── gateway/                       // Raspberry Pi 3 A+ + WM1302
│   ├── basic_station/
│   │   ├── station.conf           // Configuración de ruta y API TTN
│   │   └── tls/
│   └── scripts/
│       └── forwarder_control.sh   // Demonio de inicio/parada
├── ttn/                           // The Things Network
│   ├── payloads/
│   │   └── ttn_decoder.js         // Función decodificadora Hex -> JSON (Corregida con Int16)
│   └── integrations/
│       └── webhook.json           // Esquema de salida hacia backend futuro
├── qa/                            // Scripts de validación local
│   ├── validator.js               // Validador de Integridad (Node.js)
│   └── payload_simulator.py       // Simulador de Payload Hex (Python)
└── docs/
    ├── architecture/
    │   └── data_flow.md           // Contiene diagrama Mermaid
    ├── design_system/
    │   └── payload_spec.md        // Contiene Design System de carga útil
    └── checklist.md