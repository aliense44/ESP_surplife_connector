#pragma once

/* Confirmed from the user's existing hardware inventory. */
#define SURPLIFE_BOARD_NAME              "ESP32-S3-DevKitC-1-N16R8"
#define SURPLIFE_EXPECTED_FLASH_BYTES    (16U * 1024U * 1024U)
#define SURPLIFE_EXPECTED_PSRAM_BYTES    (8U * 1024U * 1024U)

/* Existing SH1106 I2C wiring. Keep these pins reserved until the board is checked. */
#define SURPLIFE_OLED_I2C_PORT           0
#define SURPLIFE_OLED_SDA_GPIO           8
#define SURPLIFE_OLED_SCL_GPIO           9
#define SURPLIFE_OLED_I2C_ADDRESS        0x3C
#define SURPLIFE_OLED_WIDTH              128
#define SURPLIFE_OLED_HEIGHT             64

/* Target LED controller identity supplied by the user. */
#define SURPLIFE_TARGET_BLE_MAC          "08:65:F0:55:30:6D"
#define SURPLIFE_TARGET_PRODUCT_ID       0x00C2
#define SURPLIFE_TARGET_WIDTH            30
#define SURPLIFE_TARGET_HEIGHT           20
#define SURPLIFE_TARGET_PIXEL_COUNT      (SURPLIFE_TARGET_WIDTH * SURPLIFE_TARGET_HEIGHT)
