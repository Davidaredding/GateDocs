idf_component_register(
    SRCS "app_main.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES 
        dev_console 
        esp_driver_ledc 
        esp_driver_gpio
)
