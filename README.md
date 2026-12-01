#SmartLight
## 1. Descripción del proyecto
SmartLight es un sistema de iluminación inteligente. Su objetivo es cambiar un RGB dependiendo de la luminosidad medida con un sensor LDR y poder modificar el color del RGB con un botón tmabien.

El proyecto está desarrollado utilizando ESP-IDF y se ha probado mediante el simulador Wokwi y de manera físcia.

## 2. Hardware utilizado

| Componente | Función |
|---|---|
| ESP32-S3 | Unidad de control |
| Sensor LDR | Medir de la luminosidad |
| LED RGB | Representar de la iluminación |
| Pulsador | Cambiar manualmente de color |
| Resistencias de 220 Ω | Limitar de corriente del LED |

## 4. Conexiones

| Componente | Pin |
|---|---|
| Salida analógica del LDR | GPIO 4 |
| Canal rojo del LED RGB | GPIO 5 |
| Canal verde del LED RGB | GPIO 6 |
| Canal azul del LED RGB | GPIO 7 |
| Pulsador | GPIO 0 |

## 5. Funcionamiento

El sistema dispone de dos modos de funcionamiento:

Modo automático: El sensor LDR obtiene lecturas de luminosidad mediante el ADC. Dependiendo del valor medido, el sistema selecciona uno de los colores:
- Rojo: luminosidad baja
- Amarillo: luminosidad intermedia
- Verde: luminosidad alta

Modo manual: Al pulsar el botón (boot), se activa el cambio manual de color:
- Azul
- Rosa
- Cian
- Morado
- Naranja
- Blanco

## 7. Librerías utilizadas

- `esp_adc/adc_oneshot.h`
- `driver/gpio.h`
- `driver/ledc.h`
- `freertos/FreeRTOS.h` y `freertos/task.h`

## 8. Estructura del proyecto

```text
SmartLight/
│
├── .devcontainer/
│   ├── Dockerfile
│   └── devcontainer.json
│
├── main/
│   ├── CMakeLists.txt
│   └── SmartLight.c
│
├── diagram.json
├── wokwi.toml
├── CMakeLists.txt
├── sdkconfig.ci
├── .gitignore
└── README.md