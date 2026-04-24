# CONTEXTO TÉCNICO DE PROYECTO

## 1. TÍTULO Y VERSIONADO
- Nombre: Sistema Monitoreo Ambiental LoRaWAN - UFPS
- Versión: 1.0.0
- Última actualización: 22/04/2026

## 2. FINALIDAD
- Problema a resolver: Falla de enlace. Nodos sensores desconectados de Gateway. Ausencia de protocolo estructurado.
- Objetivo principal: Crear y configurar protocolo de comunicación. Conectar Nodos -> Gateway -> The Things Network (TTN). Transmitir datos ambientales

## 3. GLOSARIO
- Gateway: Concentrador (Raspberry Pi 3 A+ + Hat WM1302). Recibe señal LoRa -> Transmite paquetes IP hacia servidor TTN.
- Nodo: Dispositivo terminal (ESP32 + Modulo DX-LR30/Chip SX1262). Adquiere datos físicos -> Transmite vía LoRa.
- TTN: The Things Network. Servidor de red en la nube (Network Server).
- OTAA: Over-The-Air Activation. Método seguro de unión a red LoRaWAN.

## 4. FUNCIONALIDAD (CORE)
- Flujo principal: Lectura I2C/Analógica (Sensores) -> Empaquetado de carga útil (Payload) -> Modulación RF LoRa (Nodo)  -> Recepción (Gateway) -> Reenvío UDP/TCP (Gateway)  -> Decodificación (TTN).
- Módulos clave: Adquisición ambiental (Capa física/Sensores) , Transmisión RF (Capa enlace) , Packet Forwarder (Capa red/Gateway).

## 5. REGLAS (NEGOCIO Y RESTRICCIONES)
- Lógica: Frecuencia operativa obligatoria -> Banda 915 MHz (Normativa AU915-928 MHz Colombia / Resolución 105 de 2020). 
- Restricciones: 
  - Fase 1 (Actual): Implementación exclusiva con sensor AHT20+BMP280 (I2C).
  - Fase 2: Integración escalonada de sensor MQ-135 (Calidad aire/Analógico)  y BH1750FVI (Luminosidad/I2C).
  - Transmisión: Optimización máxima de payload en bytes. Minimizar consumo energético.

## 6. DISEÑO (UI / UX)
- Estilo: Dashboard de diagnóstico técnico. Monitor Serial directo.
- Recursos: Logs de consola serial (Baud rate 115200). Consola web gráfica de TTN.

## 7. OUTPUTS
- Interfaz: Consola de depuración IDE. Interfaz "Live Data" en TTN.
- Estructura de datos: Array de bytes (Buffer Hexadecimal) para enlace LoRaWAN. Objeto JSON decodificado en servidor de aplicación.

## 8. CALIDAD (QA)
- Criterios de aceptación: Mensaje "Join Accept" verificado en terminal del Nodo. Estado "Connected/Seen" del Gateway en TTN. Continuidad de recepción "Uplink" sin pérdida de paquetes (Packet loss = 0%).
- Tolerancia a fallos: Ciclo de reconexión automático (Watchdog/Re-join) ante pérdida de cobertura. Bypass de errores de lectura I2C para evitar interrupción total del firmware del nodo.

## 9. ENTORNO DE EJECUCIÓN
- Plataformas: Hardware embebido (Placa ESP32), Sistema Operativo Linux/Raspbian (Raspberry Pi 3 A+) , Nube (The Things Network).
- Stack: 
  - Nodos: C/C++ (Librería LMIC o RadioLib optimizada para SX1262).
  - Gateway: Basic Station Protocol o Semtech UDP Packet Forwarder.

## 10. HISTORIAL DE CAMBIOS
- 1.0.0 - 22/04/2026: Generación de contexto operativo. Definición de topología de hardware (3 Nodos + 1 Gateway). Establecimiento de meta inmediata: Resolución de fallo de conexión y programación de protocolo de enlace.

## 11. ENTORNO DE PROGRAMACION
- Visual Studio Code: Extensión PlatformIO. Lenguajes: C/C++ (Firmware Nodos), Python/Bash (Configuración y scripts en Raspbian).