# ESP_surplife_connector

Independent ESP32-S3 BLE-to-Wi-Fi gateway for a Surplife LED curtain.

**Current phase: project bootstrap and protocol audit.** This repository is not yet a working controller firmware. The first implementation milestone is passive BLE discovery and GATT inspection; no LED control writes or animation uploads are enabled yet.

## Target hardware

- Board: ESP32-S3-DevKitC-1-N16R8
- Flash: 16 MB (reported in the user's hardware inventory)
- PSRAM: 8 MB Octal, 80 MHz (reported in the user's hardware inventory)
- Existing OLED: SH1106 128x64, I2C address `0x3C`, SDA GPIO8, SCL GPIO9
- Target BLE address: `08:65:F0:55:30:6D`
- User-reported LED controller firmware: `BT.80.00C2.001E.05`
- User-reported physical matrix: 30x20 (600 LEDs)

The OLED wiring is preserved in the hardware profile. GPIO8 and GPIO9 must remain reserved for I2C unless the user explicitly changes the wiring.

## Toolchain

Target framework: **ESP-IDF 5.5.6**, C, FreeRTOS and NimBLE Central/GATT Client. The existing ESPHome firmware is being replaced for this project; back it up before flashing this project.

Build from an ESP-IDF 5.5.6 terminal:

```powershell
idf.py set-target esp32s3
idf.py menuconfig
idf.py build
```

In `menuconfig`, select the NimBLE host (not Bluedroid), enable the Central and GATT Client roles, and configure the external Octal PSRAM and 16 MB flash for the exact board. The project does not commit a speculative `sdkconfig.defaults`; the first hardware build should save the validated configuration.

After reviewing the build and confirming the correct serial port:

```powershell
idf.py -p COMx flash monitor
```

Do not flash until the existing flash contents have been backed up and the board's USB port has been identified.

## Repository layout

```text
main/                  application bootstrap and hardware profile
  app_main.c           NVS init and boot diagnostics only
  hardware_config.h    user-confirmed board, OLED and target-device settings
  ble_scan.c           passive NimBLE Observer scanner
docs/                  protocol audit, hardware notes and development plan
components/            future reusable components
test/                  future host/unit tests
tools/                 future capture and validation utilities
```

## Current limitations / explicit non-assumptions

- C2 protocol research in the upstream project has been validated on 20x20 IOTBT437/IOTBT784 curtains, not this 30x20 controller.
- Product family `0xC2` is a strong compatibility indicator, not proof that this exact firmware revision uses the same dimensions, GATT profile or upload limits.
- The C2 report identifies GATT service `FFFF`, write characteristic `FF01`, notify characteristic `FF02`; `F000` is not confirmed for the user's unit. The live GATT profile must be inspected before use.
- The reported `102400`-byte upload ceiling and 128-frame count apply to the tested 20x20 controller only. They are not configured as limits for this 30x20 device.
- The controller receives packed pixel frames, not a GIF file. GIF decoding, duration handling, pixel order and `EA 01..04` upload must be validated for this exact matrix.
- No command is sent to the LED controller in the bootstrap firmware.

## First milestone

1. Back up the full 16 MB flash.
2. Confirm board module markings and USB serial/native USB port.
3. Build and run the bootstrap on ESP32-S3.
4. Bring up NimBLE Central and scan passively.
5. Match the exact MAC and parse advertisement service data.
6. Connect only after the user approves an active connection test; discover and log all GATT services/characteristics.
7. Subscribe to the verified notification characteristic and collect state data, without issuing control commands.

See `docs/PROTOCOL_AUDIT.md`, `docs/HARDWARE.md`, `docs/BUILD_CONFIG.md` and `docs/ROADMAP.md`.

## Passive scanner implementation status

A first NimBLE Observer implementation is now present in `main/ble_scan.c`. It follows the ESP-IDF v5.5.6 `bluetooth/nimble/blecent` initialization and GAP-discovery pattern, but deliberately performs **passive scanning only**. It logs the raw advertisement bytes and flags the configured target MAC. It does not initiate a connection, subscribe to notifications, or transmit data to any peripheral.

This scanner has not yet been compiled against the user's local ESP-IDF installation or run on the board. The NimBLE host and Observer role must be enabled in `menuconfig` before the first build. Treat the first hardware test as an acceptance test, not as a verified release.
