idf_component_register(
    SRCS "dev_console.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_common
    PRIV_REQUIRES console
)