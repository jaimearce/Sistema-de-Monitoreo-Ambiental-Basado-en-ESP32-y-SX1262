# Estado de Diseño y Arquitectura

## Topología y Repositorio
- [x] Definición de estructura de carpetas (Firmware, Gateway, TTN, Docs)
- [x] Aislamiento de capas físicas, de enlace y de red en directorios

## Diseño de Payload
- [x] Definición de array de bytes (10 bytes máximo optimizado)
- [x] Mapeo de tipos de datos primitivos (Int16, UInt16, UInt24)
- [x] Normalización de unidades (x10 para decimales sin uso de float)
- [x] Consistencia de nombres (temperature_raw, humidity_raw, pressure_raw)

## Flujos de Datos
- [x] Diagrama de flujo de extremo a extremo (Sensor -> TTN)
- [x] Identificación de protocolos de enlace (I2C, SPI, RF 915MHz, UDP/TCP)

## Reglas de Negocio (Restricciones)
- [x] Restricción de Fase 1 aplicada (Solo AHT20 + BMP280 en esquema)
- [x] Frecuencia operativa documentada en flujo (915MHz AU915)

## Validación Técnica (QA)
- [x] Migración completa a Stack LoRaWAN (RadioLib integrado)
- [x] Aislamiento de llaves criptográficas (secrets.h implementado)
- [x] Implementación de timing no bloqueante (millis() implementado)
- [x] Optimización de flags de compilación (platformio.ini finalizado)
- [x] Implementación de TTN Decoder (uplink parsing validado)

## Downlink Handler
- [x] Definición de estructura binaria (2 bytes: flags + param)
- [x] Comandos: REJOIN, RESET, SET_INTERVAL
- [x] Funciones parseDownlink() y executeDownlink()
- [x] Integración en loopLoRa() para recibir downlinks

## Simulador de Payload
- [x] Script Python que genera buffer hexadecimal válido
- [x] Respeto estricto de payload_spec.md
- [x] Múltiples casos de prueba (normal, negativo, error I2C)

## Pendiente
- [ ] Especificación UML de clases/interfaces (Fase implementación)
- [ ] Integración de downlink handler en main.cpp (callback de RadioLib)
- [ ] Implementación de validador de integridad (Node.js)