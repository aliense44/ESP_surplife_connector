# Hardware inventory

## ESP32-S3 board

| Item | Value | Evidence |
|---|---|---|
| Board designation | ESP32-S3-DevKitC-1-N16R8 | User-provided hardware summary PDF |
| SoC | ESP32-S3, dual core | User-provided hardware summary PDF |
| CPU clock | 240 MHz | User-provided hardware summary PDF |
| Flash | 16 MB | User-provided hardware summary PDF |
| PSRAM | 8 MB Octal, 80 MHz | User-provided hardware summary PDF |
| Radios | 2.4 GHz Wi-Fi and BLE | User-provided hardware summary PDF |
| Connectors | 2 x USB-C | Product photo/listing; port roles not established |

## Existing OLED (to be retained)

| Item | Value |
|---|---|
| Controller | SH1106 |
| Resolution | 128 x 64 monochrome |
| Bus | I2C |
| Address | `0x3C` |
| SDA | GPIO8 |
| SCL | GPIO9 |

The previous ESPHome project configured I2C at 100 kHz. This is a known working previous configuration, not yet a tested ESP-IDF driver configuration.

## LED controller

| Item | Value |
|---|---|
| User label | Urządzenie306D |
| BLE MAC | `08:65:F0:55:30:6D` |
| Firmware label | `BT.80.00C2.001E.05` |
| Product family hint | `0x00C2` |
| User-reported matrix | 30 columns x 20 rows = 600 LEDs |

The firmware label's `001E` substring may be related to a dimension of 30, but this interpretation is unverified. Do not treat it as a confirmed matrix descriptor.

## Flash backup requirement

Before first flash, read and save the complete 16 MiB flash image. A flash backup does not include volatile PSRAM. Verify the backup file size and keep it outside the firmware build directory. Never erase the flash as part of routine build steps.
