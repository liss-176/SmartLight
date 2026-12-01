idf_component_register(
    SRCS "SmartLight.c"
    INCLUDE_DIRS "."
    REQUIRES
        esp_adc
        esp_driver_ledc
        esp_driver_gpio
)