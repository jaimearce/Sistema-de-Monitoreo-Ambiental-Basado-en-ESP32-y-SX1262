# INFORME TÉCNICO DE ARQUITECTURA Y PROTOCOLO - PROYECTO LORAWAN UFPS
**Sistema de Monitoreo Ambiental Basado en ESP32 y SX1262**

## 1. Filosofía del Diseño: ¿Por qué LoRaWAN?
El proyecto utiliza LoRaWAN en lugar de WiFi o Bluetooth debido a tres pilares fundamentales:
1.  **Largo Alcance (Long Range):** Capacidad de transmitir a kilómetros de distancia con línea de vista.
2.  **Bajo Consumo:** Ideal para nodos que operarán con baterías en el futuro.
3.  **Topología de Red:** Permite que múltiples nodos reporten a un solo Gateway conectado a la nube (The Things Network).

---

## 2. Desglose de Componentes (Software y Firmware)

| Programa / Archivo | Función Principal | ¿Para qué sirve? | Aporte al Proyecto |
| :--- | :--- | :--- | :--- |
| `main.cpp` | Orquestador principal. | Gestiona los tiempos de lectura y envío mediante ciclos no bloqueantes (`millis()`). | Evita que el programa se congele, permitiendo que el stack de radio responda a eventos mientras se esperan las lecturas. |
| `sensors.cpp` | Abstracción de Hardware. | Inicializa y lee los sensores AHT20 (Temp/Hum) y BMP280 (Presión) vía I2C. | Separa la lógica de los sensores de la lógica de comunicación, facilitando el cambio de sensores en el futuro. |
| `payload.cpp` | Serialización Binaria. | Convierte números flotantes en un array de 10 bytes (`uint8_t`). | **Crítico:** LoRa no debe enviar texto (JSON) porque es ineficiente. Este archivo "empaca" los datos para ocupar el mínimo espacio en el aire. |
| `lora_tx.cpp` | Driver de Comunicación. | Gestiona la librería `RadioLib` y el protocolo LoRaWAN (Región AU915). | Maneja la criptografía (AES-128) y el protocolo de unión a la red (OTAA). |
| `secrets.h` | Capa de Seguridad. | Almacena las llaves `DevEUI`, `AppEUI` y `AppKey`. | Permite compartir el código sin exponer las credenciales privadas de la red. |
| `ttn_decoder.js` | Decodificador Nube. | Script en JavaScript que corre en los servidores de TTN. | Realiza el proceso inverso a `payload.cpp`: convierte los 10 bytes recibidos de nuevo en un JSON legible para el usuario. |

---

## 3. Flujo del Protocolo de Comunicación
El viaje de un dato (ej. 25.4°C) funciona de la siguiente manera:

1.  **Captura (Capa Física):** El ESP32 solicita datos al AHT20 mediante el protocolo I2C.
2.  **Acondicionamiento:** El valor `25.4` se multiplica por 10 (`254`) para eliminar el decimal y se guarda como un entero de 16 bits.
3.  **Serialización:** El `254` (0x00FE en hex) se divide en dos bytes: `0x00` y `0xFE`.
4.  **Transmisión (Capa de Enlace):** El SX1262 modula estos bytes en radiofrecuencia (915 MHz) usando el método **OTAA (Over-The-Air Activation)**. Este método es el más seguro porque las llaves de sesión se generan dinámicamente.
5.  **Recepción (Gateway):** El Gateway RPi 3 + WM1302 escucha el paquete y lo reenvía vía Internet (UDP/TCP) a los servidores de TTN.
6.  **Interpretación (Capa de Aplicación):** TTN recibe los bytes, ejecuta el `decoder.js` y entrega al usuario: `"temperature": 25.4`.

---

## 4. Guía Paso a Paso: Pruebas y Carga

### Fase A: Conexiones Físicas
1.  **Bus SPI (Radio):** Conectar ESP32 al SX1262 (MISO, MOSI, SCK, CS). Asegurar que el pin `DIO1` esté conectado para que el ESP32 sepa cuándo terminó la transmisión.
2.  **Bus I2C (Sensores):** Conectar AHT20 y BMP280 en paralelo a los pines SDA y SCL del ESP32.
3.  **Antena:** **NUNCA** encender el módulo LoRa sin la antena de 915MHz conectada; el módulo podría quemarse por potencia reflejada.

### Fase B: Carga de Firmware
1.  Abrir el proyecto en **VS Code + PlatformIO**.
2.  Configurar `secrets.h` con las llaves obtenidas de la consola de TTN.
3.  Conectar el ESP32 vía USB.
4.  Click en `Upload` (flecha derecha en la barra inferior).

### Fase C: Verificación de Resultados
1.  Abrir el **Serial Monitor** (115200 baudios).
2.  **Esperado:**
    * `Sensors init OK` -> Significa que el bus I2C funciona.
    * `Joining TTN...` -> El nodo está buscando al Gateway.
    * `TX OK` -> Los datos salieron al aire con éxito.
3.  Revisar la pestaña **"Live Data"** en TTN para ver los paquetes llegando en tiempo real.

---

## 5. Escalabilidad y Mejoras Sugeridas

### ¿Cómo pasar al desarrollo completo?
Actualmente es un prototipo de escritorio. Para una implementación real se requiere:
1.  **Diseño de PCB:** Eliminar cables (jumpers) para evitar desconexiones por vibración o humedad.
2.  **Encapsulado IP66:** Una caja estanca que proteja la electrónica pero permita el flujo de aire para los sensores.

### Mejoras Técnicas Implementables:
* **Deep Sleep:** Configurar el ESP32 para que "duerma" entre transmisiones. Esto reduciría el consumo de ~50mA a <100µA, permitiendo meses de uso con una batería LiPo.
* **ADR (Adaptive Data Rate):** Configurar el nodo para que, si está cerca del Gateway, use una velocidad más alta y menos potencia, ahorrando energía.
* **Downlinks:** Implementar una función para que, desde la nube, podamos cambiar el intervalo de envío (ej. de 1 minuto a 10 minutos) sin reprogramar el nodo físicamente.
* **Visualización:** Conectar TTN con **TagoIO** o **ThingsBoard** mediante Webhooks para crear gráficas profesionales y alertas al celular si la temperatura supera un límite.