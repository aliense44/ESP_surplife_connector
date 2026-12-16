# Development roadmap

## Phase 0 — Bootstrap (current)

- [x] Record exact board and existing OLED wiring from the user's hardware summary.
- [x] Review the upstream C2 protocol findings and source modules.
- [x] Create an ESP-IDF project skeleton with safe NVS initialization and heap diagnostics.
- [x] Create the remote GitHub repository and upload this initial project.
- [ ] Back up the device's entire 16 MiB flash before any firmware erase/write.
- [ ] Confirm board module markings and USB port roles.
- [ ] Build bootstrap with ESP-IDF 5.5.6 and test boot logs on hardware.

## Phase 1 — Passive BLE discovery and GATT inventory

- [ ] Configure NimBLE host with Central, Observer and GATT Client roles.
- [ ] Scan passively and record advertisement address, RSSI, local name, service UUIDs, manufacturer data and service data.
- [ ] Match only the configured device address; use service data/product ID as an additional identity check.
- [ ] Connect to the target after explicit test approval; initial connection should be read/discovery-only.
- [ ] Enumerate and log every GATT service and characteristic, including properties and descriptors.
- [ ] Subscribe to the verified notification characteristic.
- [ ] Save a privacy-safe diagnostic capture without credentials.

Acceptance: the exact controller is identified and its real GATT profile is recorded. No control writes or flash uploads are sent.

## Phase 2 — State query and passive feedback

- [ ] Implement framing/reassembly and state parsing from the verified profile.
- [ ] Send only the validated state query.
- [ ] Check repeated responses and disconnect/reconnect behavior.

Acceptance: repeatable, parsed state responses from the user's controller.

## Phase 3 — Basic control

- [ ] Port power and color command encoders.
- [ ] Add read-back/notification checks and local assumed-state handling where the controller does not report color/brightness.
- [ ] Test one command at a time on hardware.

## Phase 4 — Image and GIF upload

- [ ] Confirm geometry and pixel order experimentally.
- [ ] Port packed-HSV frame conversion and raw LZ4 block compression.
- [ ] Determine the target's actual upload ceiling and ACK behavior.
- [ ] Implement strict stop-on-error upload and progress reporting.
- [ ] Verify playback after BLE disconnect and power cycle.

## Phase 5 — Wi-Fi and web interface

- [ ] STA connection and recovery.
- [ ] Authenticated local HTTP API and responsive UI.
- [ ] Stream large uploads to temporary storage/PSRAM rather than retaining arbitrary GIFs in internal RAM.
- [ ] OLED local status/diagnostics.

## Phase 6 — Stabilization

- [ ] Long-running stability, Wi-Fi/BLE coexistence, memory and watchdog tests.
- [ ] Upload interruption/retry and flash-wear safeguards.
- [ ] VPN/LAN access tests; no cloud dependency or router port forwarding.

## Passive scanner implementation note

`main/ble_scan.c` contains the first NimBLE passive-observer implementation based on the official ESP-IDF v5.5.6 `examples/bluetooth/nimble/blecent` host initialization and GAP discovery pattern. This is code scaffolding only until it has been built and run on the actual board. It never connects to or writes to a peripheral.
