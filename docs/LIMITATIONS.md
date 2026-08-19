# Limitations and assumptions

- This is a **hardware workaround**, not a fix for `eufy_security` or `eufy-security-ws`.
- Home Assistant receives the NVR HDMI output as **one video stream**, not independent RTSP streams for every S4 camera.
- The ESP32 firmware assumes the NVR is in the borderless live-view screen.
- The NVR page order must be known. The tested setup uses pages 1–4 only.
- After ESP restart, call `/sync/1` ... `/sync/4` once.
- Absolute click coordinates can need recalibration after major NVR UI or firmware changes.
- Battery doorbell live views can stop after a few minutes; the `/doorbell` action wakes the configured tiles again.
- The current working firmware wakes two doorbell tiles because one doorbell was temporarily absent from the tested Screen 1 layout.
