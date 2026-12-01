#SmartLight
## 1. Descripción del proyecto
SmartLight es un sistema de iluminación inteligente cuyo objetivo es regular la intensidad de un LED RGB en función de la luminosidad ambiental medida mediante un sensor LDR. Además, permite cambiar el color del LED RGB mediante la pulsación de un botón.

El proyecto está desarrollado utilizando ESP-IDF y se ha probado mediante el simulador Wokwi y de manera física.

## 2. Hardware utilizado

| Componente | Función |
|---|---|
| ESP32-S3 | Unidad de control |
| Sensor LDR | Medir la luminosidad |
| LED RGB | Representar la iluminación |
| Pulsador | Cambiar de color |
| Resistencias de 220 Ω | Limitar de corriente del LED |

## 4. Conexiones

| Componente | Pin |
|---|---|
| Salida analógica del LDR | GPIO 4 |
| Canal rojo del LED RGB | GPIO 5 |
| Canal verde del LED RGB | GPIO 6 |
| Canal azul del LED RGB | GPIO 7 |
| Pulsador BOOT | GPIO 0 |

## 5. Funcionamiento

El sistema permite seleccionar manualmente el color del LED RGB mediante un pulsador y regula automáticamente su intensidad en función de la luminosidad detectada por el sensor LDR.

Selección manual del color:
Cada vez que se pulsa el botón BOOT, se avanza al siguiente color de una secuencia de seis colores:
- Azul
- Magenta
- Cian
- Morado
- Naranja
- Blanco
Al completar la secuencia, se vuelve al primer color.

Regulación automática de la intensidad:
El valor del sensor LDR se transforma a un factor de intensidad entre 0 y 1. Este valor después se le aplica al color seleccionado en ese momento.
De esta manera, el sistema mantiene el color seleccionado y modifica su brillo en función de la luminosidad del sensor LDR.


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
