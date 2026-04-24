# REPORTE DE ESTRUCTURACIÓN Y PROTOCOLO DE PRUEBAS - PROYECTO UFPS
**Sistema de Monitoreo Ambiental LoRaWAN**

## 1. Resumen de Estructura Final del Repositorio

| Directorio | Subdirectorio | Propósito Técnico | Archivos Críticos |
| :--- | :--- | :--- | :--- |
| `firmware/` | `include/` | Definiciones de cabeceras y contratos de hardware. | `sensors.h`, `payload.h` |
| | `src/` | Lógica modularizada (Sensores, TX, RadioLib). | `main.cpp`, `lora_tx.cpp`, `secrets.cpp` |
| `gateway/` | `basic_station/` | Configuración del concentrador WM1302 y RPi 3 A+. | `station.conf` |
| `ttn/` | `payloads/` | Lógica de procesamiento en la nube (JavaScript). | `decoder.js` |
| `qa/` | - | Herramientas de simulación y validación de datos. | `payload_simulator.py` |
| `docs/` | `architecture/` | Diagramas de flujo y especificaciones del sistema. | `data_flow.md` |

---

## 2. Protocolo de Pruebas Físicas (Extremo a Extremo)

Este protocolo asegura que el flujo de datos sea íntegro desde el sensor físico hasta la consola de The Things Network.

| Fase | Actividad | Validación Esperada (Éxito) |
| :--- | :--- | :--- |
| **I. Gateway** | Encendido de RPi y ejecución de Basic Station. | Estado "Connected" en Consola TTN (Gateway). |
| **II. Sensores** | Conexión I2C de AHT20 y BMP280 al ESP32. | Log Serial: `Sensors init OK`. |
| **III. Red** | Solicitud de unión vía OTAA (915 MHz). | Log Serial: `Join Success` / TTN: `Accept Join`. |
| **IV. Payload** | Serialización de datos en buffer de 10 bytes. | Log Serial: `TX OK` (HEX: `01 01 XX XX...`). |
| **V. Nube** | Decodificación mediante el script en TTN. | JSON legible con `temperature_c`, `humidity_pct`. |

---

## 3. Matriz de Verificación de Hardware (Checklist)

- [ ] **Alimentación:** ESP32 recibe 3.3V/5V estables. Antenas de 915MHz conectadas en Nodo y Gateway.
- [ ] **Pinout SPI:** CS=5, RST=14, BUSY=2, DIO1=4 (SX1262).
- [ ] **Pinout I2C:** SDA/SCL conectados con resistencias pull-up (si el módulo no las tiene).
- [ ] **Credenciales:** `devEUI`, `joinEUI` y `appKey` coinciden exactamente entre `secrets.cpp` y TTN.

---

## 4. Resolución de Errores Comunes (Troubleshooting)

| Síntoma | Causa Probable | Solución Sugerida |
| :--- | :--- | :--- |
| Log: `ERROR: sensors init` | Conflicto de dirección I2C o cable suelto. | Verificar `0x76` para BMP280 en `sensors.cpp`. |
| Se queda en `Joining...` | Frecuencia incorrecta o Gateway desconectado. | Confirmar región `AU915` y estado del Gateway. |
| Datos erróneos en TTN | Error de desplazamiento de bits en el decoder. | Validar `decoder.js` contra `payload_spec.md`. |
| `MIC Mismatch` en TTN | AppKey incorrecta o formato LSB/MSB invertido. | Re-copiar AppKey desde TTN en formato Hex (MSB). |

---

## 5. Próximos Pasos (Fase 2)
1. Implementación de **Downlink** para control de frecuencia de muestreo.
2. Integración de **Deep Sleep** para optimización de batería en el nodo.
3. Creación de Dashboard en **TagoIO** o **ThingsBoard** vía Webhooks.