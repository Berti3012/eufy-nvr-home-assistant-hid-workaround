# Workaround / project: Eufy T8N00 + S4 live view in Home Assistant via HDMI + ESP32-S3 USB HID

I am sharing a hardware workaround for T8N00 / NVR S4 Max installations where Home Assistant can discover Eufy devices and sensors but a usable individual P2P livestream is not available.

This project was developed while investigating `eufy_security` issue #1477.

## Important distinction

This is **not a fix for the integration** and does not add native S4 RTSP/P2P support.

Instead, it uses:

- the **NVR HDMI output** as the live video source
- an **HDMI network encoder** to expose that signal as RTSP
- **Home Assistant WebRTC/go2rtc** to display it
- an **ESP32-S3** connected to the NVR by native USB
- the ESP32 as an **absolute USB HID mouse**
- simple Home Assistant REST commands to control the NVR GUI

## Architecture

```text
S4 / E340 → T8N00 NVR → HDMI encoder → RTSP → Home Assistant
                                     ↑
                         USB HID ← ESP32-S3 ← REST / Wi-Fi
```

## Functions implemented

- direct selection of four NVR pages
- automatic rotation of the main camera pages
- fixed page selection stops rotation
- optional doorbell mode
- Home Assistant `ringing` sensors can trigger the doorbell page
- NVR fullscreen remains usable
- original physical NVR mouse/keyboard can remain connected through a USB hub

## Critical implementation detail

For ESP32-S3 in Arduino IDE:

```text
Tools → USB Mode → USB-OTG (TinyUSB)
```

The project uses `USBHIDAbsoluteMouse`; relative mouse movement was not sufficiently deterministic.

## Full source and documentation

`https://github.com/YOUR-USER/eufy-nvr-home-assistant-hid-workaround`

The repository contains:
- ESP32-S3 firmware
- absolute HID test sketches
- Home Assistant REST commands
- doorbell automation example
- dashboard examples
- architecture and limitations
- English and German documentation

Feedback and additional NVR coordinate/layout reports are welcome.
