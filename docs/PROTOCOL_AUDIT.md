# Surplife C2 protocol audit

## Source reviewed

Primary codebase: https://github.com/NathanBland/ha-surplife-ble
User-provided starting point: https://github.com/oliv3r/ha-surplife-ble (a fork of the primary codebase).

The upstream project contains a dedicated C2 curtain report (`docs/IOTBT_CURTAIN_0xC2_FINDINGS.md`) and implementation (`custom_components/surplife_ble/core/curtain_c2.py`, `core/framing.py`, `core/client.py`, `core/advert.py`). The upstream main branch was newer than the named fork during this audit; prefer the upstream findings and retain attribution when porting implementation details.

## Evidence-backed findings for tested C2 curtains

- Tested models: IOTBT437 and IOTBT784.
- Product ID: `0x00C2` (194).
- Tested geometry: 20x20 (400 pixels), not 30x20.
- GATT service in C2 report: `0000FFFF-0000-1000-8000-00805F9B34FB`.
- Write characteristic: `0000FF01-0000-1000-8000-00805F9B34FB`.
- Notify characteristic: `0000FF02-0000-1000-8000-00805F9B34FB`.
- Advertisement service data belongs to the `00005Axx-...` family; `5A00` is not the GATT service UUID.
- The C2 state response is a 25-byte `EA 81` frame; byte 6 carries power. The device does not report actual color or brightness values in the documented format.
- Verified commands on tested C2: power (`3B 23` / `3B 24`), HSV color/brightness (`3B A1`), built-in scene (`E0 02`, effect IDs 1 and 10 observed on hardware), and stored animation playback (`E2 09`).
- Upload steps: `EA 01` header, `EA 02` address table, `EA 03` frame content, `EA 04` finish. Every step has an application-level acknowledgement; `EA 03` acknowledgement includes a frame index.
- Each 20x20 pixel is encoded in 16-bit packed HSV (big-endian): H quantized to 7 bits, S to 4 bits, V to 5 bits. Uncompressed frame size = 800 bytes.
- Frames are compressed individually as raw LZ4 blocks (no LZ4 frame header or size prefix).
- Tested transport segmentation is MagicHome2 v0. The sample sender used a 182-byte max frame. The negotiated ATT MTU and chosen frame length must be measured on the target rather than hardcoded blindly.
- The report documents a 102400-byte uncompressed upload ceiling on the tested 20x20 controller: 128 frames accepted, 129 rejected. They are not configured as limits for this 30x20 device.
- Uploaded animation is written to controller flash and reportedly persists after disconnect and power cycle. The device plays stored animation using `E2 09`; the GIF itself is not sent to the controller.

## Explicitly unverified for this user's controller

1. Whether firmware `BT.80.00C2.001E.05` exposes the same GATT profile.
2. Whether it advertises the same `0xC2` product data and how its service-data fields map.
3. Whether its matrix really is 30x20 from the controller protocol's perspective.
4. Whether it accepts 600 packed HSV pixels per frame.
5. Whether the upload header's byte-count formula and flash-capacity limit scale to 30x20.
6. Whether pixel order is column-major, serpentine or another mapping on the 30x20 hardware.
7. Whether 182-byte BLE writes and the same segment framing are accepted at the negotiated MTU on this unit.
8. Whether all commands and ACK timing are unchanged in this firmware revision.

## UUID caution

The UUIDs `F000/FF01/FF02` appeared in the initial user brief as prior hypotheses. The reviewed C2 report instead specifies GATT service `FFFF`, write `FF01`, notify `FF02`. The actual target GATT database must decide this; no UUID is to be treated as proven until read from the user's controller.

## Initial connection sequence to validate

1. Passive scan and retain raw advertisement data.
2. Match by configured MAC, then cross-check product service data if present.
3. Connect and enumerate GATT services, characteristics, properties and descriptors.
4. Confirm the observed service/characteristic UUIDs and write/notify capabilities.
5. Subscribe to the notification characteristic only after verifying it.
6. Query state only after the query frame and characteristic have been validated against the observed device profile.
7. Log notifications and compare repeatability; do not write control or upload frames during this milestone.

## Porting guidance

Port protocol primitives as independent, testable C modules. Keep BLE transport separate from packet construction. Use a single BLE command owner/queue so concurrent web requests cannot interleave multi-step uploads. Do not import Home Assistant entities, Bleak assumptions or Python image processing into the microcontroller firmware.
