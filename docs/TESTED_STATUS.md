# Tested status

## Confirmed working in the described installation

- Eufy T8N00 HDMI live output
- HDMI encoder → RTSP
- RTSP → Home Assistant WebRTC
- ESP32-S3 Wi-Fi web server
- ESP32-S3 native USB HID mouse
- absolute HID coordinates on Windows and on the Eufy NVR
- Home Assistant REST command → ESP32
- ESP32 → NVR page switching
- manual selection of NVR pages 1–4
- ESP-controlled automatic rotation
- selecting an individual page stops rotation
- entering/leaving the NVR's own fullscreen mode does not stop the external ESP rotation
- manual doorbell-page selection and wake clicks

## Included, but verify once in your own installation

- Home Assistant `ringing` automation → `/doorbell` endpoint

At the time this package was assembled, the automation was added as the final Home Assistant layer and still needed one final real-doorbell end-to-end test after installation.

## Not a native integration fix

This does not fix the underlying P2P stream state getting stuck at `PREPARING`.
It bypasses that video path by using the NVR HDMI output.
