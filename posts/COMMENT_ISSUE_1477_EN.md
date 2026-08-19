## Working hardware workaround: NVR HDMI → RTSP + ESP32-S3 USB HID control

I wanted to post an update because I now have a practical workaround working for the T8N00 / S4 setup described in this issue.

**Important:** this is **not** a fix for the underlying `eufy_security` / P2P problem. In my setup the original symptom remains: devices and sensors are discovered, but the individual livestream can remain stuck at `PREPARING`.

The workaround bypasses that video path:

```text
Eufy S4 / E340
      ↓
T8N00 NVR
      ↓ HDMI
HDMI network encoder
      ↓ RTSP
Home Assistant / WebRTC

Home Assistant
      ↓ HTTP REST / Wi-Fi
ESP32-S3
      ↓ native USB HID mouse
T8N00 NVR GUI
```

### What is working

- NVR HDMI live output → HDMI encoder
- HDMI encoder → RTSP
- RTSP → Home Assistant WebRTC
- ESP32-S3 Wi-Fi web server
- ESP32-S3 absolute USB HID mouse
- HA REST command → ESP32 → NVR page switching
- fixed NVR page selection
- external page rotation controlled by the ESP32
- selecting one fixed page stops rotation
- NVR fullscreen can be entered/exited without stopping the external ESP rotation
- manual switching to the doorbell page and waking the configured E340 tiles

My NVR uses only four pages:

1. Doorbells
2. North / West
3. South / East
4. Garage

Rotation runs `2 → 3 → 4 → 2`.

### Critical ESP32-S3 detail

Arduino IDE:

```text
Board: ESP32S3 Dev Module
Tools → USB Mode → USB-OTG (TinyUSB)
```

This was essential. With `Hardware CDC and JTAG`, the ESP32 web server worked, but the NVR did not receive HID mouse input.

The working solution uses `USBHIDAbsoluteMouse` with absolute coordinates (`0 ... 32767`) instead of relative mouse movement.

Tested page-arrow positions in my NVR UI:

```text
left  = 1000, 16384
right = 31770, 16384
```

### Doorbells

The ESP also exposes `/doorbell`. Home Assistant can call this from the existing Eufy `ringing` binary sensors, which switches to the NVR doorbell page and wakes the configured doorbell tiles.

The automatic `ringing` automation is included in the project as the final layer; I recommend doing one real-doorbell end-to-end test after installing it.

### Full project

I have documented the firmware, Home Assistant REST commands, dashboard examples, doorbell automation, calibration values and setup instructions here:

**PROJECT REPOSITORY:**  
`https://github.com/YOUR-USER/eufy-nvr-home-assistant-hid-workaround`

Again, this does not solve the native P2P implementation. It is a hardware workaround for installations where the NVR HDMI output works reliably while Home Assistant P2P streaming does not.
