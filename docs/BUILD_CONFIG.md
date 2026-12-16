# ESP-IDF 5.5.6 build configuration

The project targets `esp32s3` and the ESP-IDF 5.5.6 NimBLE host. The bootstrap includes a passive Observer scanner, so enable the NimBLE host and Observer role in `idf.py menuconfig`:

- Component config → Bluetooth → Bluetooth: enabled
- Host stack: NimBLE (BLE-only)
- NimBLE role: Observer

Keep Bluedroid disabled. Central and GATT Client will be enabled when the project moves from passive discovery to a controlled connection/GATT inventory phase.

Configure the board's 16 MB flash and 8 MB Octal PSRAM only after confirming the module marking. Do not copy a `sdkconfig` from another ESP32-S3 board without review. Save the validated configuration as `sdkconfig.defaults` after the first successful build.

Reference: official ESP-IDF v5.5.6 NimBLE central example: https://github.com/espressif/esp-idf/tree/v5.5.6/examples/bluetooth/nimble/blecent
