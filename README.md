# Eufy T8N00 / S4 → Home Assistant HDMI + ESP32-S3 HID Workaround

A practical workaround for Eufy T8N00 / NVR S4 Max systems where Home Assistant discovers the devices and sensors, but the individual P2P livestream remains stuck at `PREPARING`.

> **This is not a native `eufy_security` fix.**
> It bypasses the failing P2P video path by using the NVR's HDMI output as the live-video source and an ESP32-S3 as a USB HID mouse to control the NVR GUI from Home Assistant.

Related upstream report: `fuatakgun/eufy_security` issue #1477.

## Tested installation

- Eufy T8N00 / NVR S4 Max
- 6 × Eufy S4 PoE cameras
- 3 × Eufy Video Doorbell E340
- HDMI network encoder
- ESP32-S3 board with native USB OTG
- USB hub on the NVR
- Home Assistant
- WebRTC/go2rtc for displaying the HDMI encoder RTSP stream

## Architecture

```mermaid
flowchart LR
    C[Eufy S4 / E340] --> N[Eufy T8N00 NVR]
    N -->|HDMI| E[HDMI encoder]
    E -->|RTSP| H[Home Assistant]
    H -->|REST / Wi-Fi| S[ESP32-S3]
    S -->|USB HID absolute mouse| N
```

## Why this works

The Eufy mobile app and the NVR HDMI output can display the cameras even when Home Assistant never receives a usable P2P livestream. The workaround therefore uses the NVR itself as the video multiplexer.

Home Assistant only displays one RTSP stream: the HDMI output of the NVR. To select a camera group, Home Assistant sends a REST command to the ESP32. The ESP32 emulates an absolute USB mouse and clicks the NVR's page-navigation controls.

## NVR page layout used in the tested setup

1. Doorbells
2. North / West
3. South / East
4. Garage

Unused NVR pages were removed so navigation is deterministic.

Rotation runs:

```text
2 → 3 → 4 → 2 → ...
```

Selecting an individual page stops rotation.

A doorbell event can temporarily switch to page 1. The firmware can optionally resume rotation after the configured hold time.

## ESP32-S3 setup

### Arduino IDE

Tested with:

- Arduino IDE 2.3.10
- ESP32 by Espressif Systems 3.3.11
- Board: `ESP32S3 Dev Module`

### Critical USB setting

Set:

```text
Tools → USB Mode → USB-OTG (TinyUSB)
```

This setting was essential. With `Hardware CDC and JTAG`, the Wi-Fi web server could work while HID mouse control did not.

### Connections

- `COM` USB-C: programming / serial
- native `USB` / OTG USB-C: NVR HID connection
- a USB hub allows the original NVR mouse/keyboard and the ESP32 to stay connected together

## Absolute HID coordinates

The solution uses `USBHIDAbsoluteMouse`.

Coordinate range:

```text
0 ... 32767
```

Tested 4-grid centers:

```text
top-left      8192,  8192
top-right    24576,  8192
bottom-left   8192, 24576
bottom-right 24576, 24576
```

Tested page arrows:

```text
left arrow    1000, 16384
right arrow  31770, 16384
```

These may require small calibration changes on another NVR/UI version.

## Firmware endpoints

```text
/status
/test/mouse

/sync/1
/sync/2
/sync/3
/sync/4

/page/klingeln
/page/nord-west
/page/sued-ost
/page/garage

/rotation/start
/rotation/stop

/doorbell
/doorbell/haustuer
/doorbell/tor
/doorbell/buero
```

After each ESP restart, sync the firmware once to the page that is actually visible on the NVR.

## Home Assistant

1. Add the REST commands from `home-assistant/rest_commands.yaml`.
2. Restart/reload Home Assistant as required for your configuration method.
3. Add the HDMI encoder RTSP stream to a WebRTC camera card.
4. Add page-selection buttons that call the REST commands.
5. Optional: add `home-assistant/automation_doorbell_example.yaml` and replace the placeholder `ringing` entities.

## Repository contents

```text
firmware/
  Eufy_NVR_Remote_WORKING.ino
  README.md
  README_DE.md

home-assistant/
  rest_commands.yaml
  automation_doorbell_example.yaml
  dashboard_minimal_example.yaml

docs/
  ARCHITECTURE.md
  ARCHITECTURE_DE.md
  TESTED_STATUS.md
  TESTED_STATUS_DE.md
  LIMITATIONS.md
  LIMITATIONS_DE.md
  NVR_LAYOUT_CALIBRATION.md
  NVR_LAYOUT_CALIBRATION_DE.md

posts/
  COMMENT_ISSUE_1477_EN.md
  COMMENT_ISSUE_1477_DE.md
  DISCUSSION_SHOW_AND_TELL_EN.md
  DISCUSSION_SHOW_AND_TELL_DE.md
  OPTIONAL_OWN_REPO_ISSUE_EN.md
  OPTIONAL_OWN_REPO_ISSUE_DE.md
  POSTING_GUIDE_DE.md

tools/
  AbsoluteMouse_Test.ino
  Keyboard_HID_Test.ino
```

## Status

See `docs/TESTED_STATUS.md`.

Manual Home Assistant → REST → ESP32 → NVR control and rotation are confirmed working in the described installation.

The doorbell-trigger automation is included as the final layer; perform one real doorbell end-to-end test in your own installation before calling that part fully verified.

## Credits / relationship to upstream

This project is an independent workaround and is not affiliated with Eufy or the `eufy_security` project.

It does not modify the upstream integration.
