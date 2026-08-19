# Workaround project tracking: T8N00 / S4 → Home Assistant via HDMI + ESP32-S3 HID

This issue is the public feedback / tracking thread for the HDMI + ESP32-S3 USB HID workaround documented in this repository.

## Scope

The workaround is intended for Eufy T8N00 / NVR S4 Max systems where:
- devices and sensors are available in Home Assistant
- the NVR HDMI output works
- individual Home Assistant P2P livestreams are unavailable or remain stuck at `PREPARING`

## Current confirmed functions

- HDMI → RTSP → Home Assistant
- ESP32-S3 absolute USB HID control of the NVR
- direct page selection
- automatic rotation
- fixed page selection stops rotation
- manual doorbell-page wake
- Home Assistant REST control

## Feedback requested

Please report:
- NVR firmware/UI version
- whether the absolute arrow coordinates work unchanged
- page layouts used
- ESP32-S3 board model
- any required coordinate changes

This is a workaround project, not a native fix for `eufy_security`.
