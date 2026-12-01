
#include <stdio.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_adc/adc_oneshot.h"

#include "driver/ledc.h"
#include "driver/gpio.h"

// Pines del sensor y del LED RGB
#define ADC_CANAL_LDR ADC_CHANNEL_3

#define LED_ROJO GPIO_NUM_5
#define LED_VERDE GPIO_NUM_6
#define LED_AZUL GPIO_NUM_7

#define BOTON_BOOT GPIO_NUM_0

// Umbrales de luminosidad
#define UMBRAL_BAJO 1300
#define UMBRAL_ALTO 2600

// Canales PWM
#define CANAL_ROJO LEDC_CHANNEL_0
#define CANAL_VERDE LEDC_CHANNEL_1
#define CANAL_AZUL LEDC_CHANNEL_2

// Variable compartida con la interrupcion
static volatile bool botonPulsado = false;

// Indica si estamos en modo manual
bool modoManual = false;

// Array con los colores del LED RGB
int colores[6][3] = {
    {0, 0, 1023},       // Azul
    {1023, 0, 1023},    // Magenta
    {0, 1023, 1023},    // Cian
    {512, 0, 1023},     // Morado
    {1023, 350, 0},     // Naranja
    {1023, 1023, 1023}  // Blanco
};

// Posicion del color actual
int posicionColor = 0;

// Funcion para establecer el color
void poner_color(int rojo, int verde, int azul)
{
    ledc_set_duty(LEDC_LOW_SPEED_MODE, CANAL_ROJO, rojo);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, CANAL_ROJO);

    ledc_set_duty(LEDC_LOW_SPEED_MODE, CANAL_VERDE, verde);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, CANAL_VERDE);

    ledc_set_duty(LEDC_LOW_SPEED_MODE, CANAL_AZUL, azul);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, CANAL_AZUL);
}

// Funcion para cambiar al siguiente color
void cambiar_color()
{
    poner_color(
        colores[posicionColor][0],
        colores[posicionColor][1],
        colores[posicionColor][2]
    );

    posicionColor++;

    if (posicionColor == 6) {
        posicionColor = 0;
        modoManual = false;

        printf("Modo automatico activado\n");
    }
}

// Interrupcion del boton
void IRAM_ATTR interrupcion_boot(void *arg)
{
    botonPulsado = true;
}

void app_main(void)
{
    // Inicializar el ADC
    adc_oneshot_unit_handle_t adc_handle;

    adc_oneshot_unit_init_cfg_t adc_config = {
        .unit_id = ADC_UNIT_1
    };

    adc_oneshot_new_unit(&adc_config, &adc_handle);

    adc_oneshot_chan_cfg_t canal_config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = ADC_ATTEN_DB_12
    };

    adc_oneshot_config_channel(
        adc_handle,
        ADC_CANAL_LDR,
        &canal_config
    );

    // Configurar el temporizador PWM
    ledc_timer_config_t temporizador = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .freq_hz = 5000,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ledc_timer_config(&temporizador);

    // Configurar los canales RGB
    ledc_channel_config_t canales[3] = {
        {
            .gpio_num = LED_ROJO,
            .speed_mode = LEDC_LOW_SPEED_MODE,
            .channel = CANAL_ROJO,
            .timer_sel = LEDC_TIMER_0,
            .duty = 0
        },
        {
            .gpio_num = LED_VERDE,
            .speed_mode = LEDC_LOW_SPEED_MODE,
            .channel = CANAL_VERDE,
            .timer_sel = LEDC_TIMER_0,
            .duty = 0
        },
        {
            .gpio_num = LED_AZUL,
            .speed_mode = LEDC_LOW_SPEED_MODE,
            .channel = CANAL_AZUL,
            .timer_sel = LEDC_TIMER_0,
            .duty = 0
        }
    };

    for (int i = 0; i < 3; i++) {
        ledc_channel_config(&canales[i]);
    }

    // Configurar el boton BOOT
    gpio_config_t boton_config = {
        .pin_bit_mask = (1ULL << BOTON_BOOT),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE
    };

    gpio_config(&boton_config);

    gpio_install_isr_service(0);

    gpio_isr_handler_add(
        BOTON_BOOT,
        interrupcion_boot,
        NULL
    );

    printf("SmartLight iniciado correctamente\n");

    // Bucle principal
    while (1) {

        // Comprobar si se ha pulsado el boton
        if (botonPulsado) {

            botonPulsado = false;

            // Desactivar temporalmente la interrupcion
            gpio_intr_disable(BOTON_BOOT);

            cambiar_color();

            modoManual = true;

            printf("Boton BOOT pulsado\n");

            // Esperar para evitar rebotes
            vTaskDelay(pdMS_TO_TICKS(250));

            // Volver a activar la interrupcion
            gpio_intr_enable(BOTON_BOOT);
        }

        // Leer el sensor LDR
        int lectura = 0;

        adc_oneshot_read(
            adc_handle,
            ADC_CANAL_LDR,
            &lectura
        );

        // Control automatico de iluminacion
        if (modoManual == false) {

            if (lectura < UMBRAL_BAJO) {
                poner_color(1023, 0, 0);
            }
            else if (lectura < UMBRAL_ALTO) {
                poner_color(1023, 1023, 0);
            }
            else {
                poner_color(0, 1023, 0);
            }
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
