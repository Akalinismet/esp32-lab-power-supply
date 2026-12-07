idf_component_register(
    SRCS "main.c" "voice.c" "voice_cmds.c" "nextion.c" "ui.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES esp_driver_i2s esp_driver_gpio esp_driver_uart esp_timer
)
