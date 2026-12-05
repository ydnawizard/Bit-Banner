idf_component_register(
    SRCS "animation.c"
         "main.c"
         "fonts.c"
         "gpio.c"
         "bt_gap.c"
         "bt_gatt.c"
         "max_driver.c"
         "command.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_driver_gpio bt nvs_flash
)
