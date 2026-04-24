# Sistema de Monitoreo Ambiental LoRaWAN - UFPS 📡🌿

![Estado](https://img.shields.io/badge/Estado-Fase_1_Completada-success)
![Hardware](https://img.shields.io/badge/Hardware-ESP32%20%7C%20SX1262%20%7C%20Raspberry%20Pi-blue)
![Red](https://img.shields.io/badge/Red-LoRaWAN%20%7C%20AU915%20%7C%20TTN-orange)

Proyecto integral de IoT enfocado en el monitoreo ambiental mediante una topología de red LoRaWAN de largo alcance y bajo consumo. Este sistema captura datos de temperatura, humedad y presión atmosférica, transmitiéndolos a través de un Gateway local hacia **The Things Network (TTN)**.

## 📌 Arquitectura del Sistema

El proyecto está diseñado en tres capas fundamentales:

1. **Capa Física (Nodos):** Basada en microcontroladores ESP32 acoplados a transceptores LoRa SX1262. Integran sensores I2C AHT20 (Temperatura y Humedad) y BMP280 (Presión).
2. **Capa de Enlace (Gateway):** Concentrador estructurado sobre una Raspberry Pi 3 A+ y el módulo WM1302. Funciona como puente entre la red RF LoRa y la red IP.
3. **Capa de Red y Aplicación (Nube):** Plataforma The Things Network (TTN) con decodificación de payload optimizada de 10 bytes y activación segura mediante **OTAA**.

## 📂 Estructura del Repositorio

| Directorio | Propósito Técnico |
| :--- | :--- |
| `/firmware/` | Código fuente del nodo ESP32 (PlatformIO, C++). Incluye drivers de sensores, empaquetado de payload y gestión del stack LoRaWAN (RadioLib). |
| `/gateway/` | Archivos de configuración (`station.conf`) y scripts de control para el Gateway WM1302 en Basic Station. |
| `/ttn/` | Lógica de la nube, incluyendo el script decodificador (`decoder.js`) en JavaScript para traducir el payload hexadecimal a JSON. |
| `/qa/` | Scripts de validación y simulación, como `payload_simulator.py`, para asegurar la integridad de los datos antes del despliegue. |
| `/docs/` | Documentación técnica, diagramas de arquitectura, matrices de prueba e informes estructurados. |

## 🚀 Guía Rápida de Implementación

### 1. Configuración del Nodo (ESP32)
1. Abre la carpeta `firmware/` utilizando **VS Code** con la extensión **PlatformIO**.
2. Renombra o edita el archivo `secrets.cpp` / `secrets.h` para ingresar tus credenciales de TTN (`devEUI`, `joinEUI`, `appKey`).
3. Conecta el ESP32 por USB y compila/carga el firmware. *Nota: ¡Nunca enciendas el módulo sin la antena de 915MHz conectada!*

### 2. Formato del Payload (Uplink)
Para maximizar la eficiencia de transmisión, el sistema no envía texto ni JSON por radiofrecuencia. Utiliza una trama binaria de **10 Bytes**, por ejemplo:
`01 01 00 FE 01 F9 00 27 A6 00` (Ver la documentación completa en `/docs/design_system/payload_spec.md`).

## 🛠️ Tecnologías y Librerías Utilizadas
* **Lenguajes:** C/C++, JavaScript, Python, Bash.
* **Frameworks:** Arduino Core (PlatformIO).
* **Librerías Clave:** `jgromes/RadioLib` (Stack LoRaWAN), `Adafruit_AHTX0`, `Adafruit_BMP280`.

## 📜 Licencia
Este proyecto fue desarrollado bajo requerimientos técnicos para la Universidad Francisco de Paula Santander (UFPS).
