# Architecture

```mermaid
flowchart LR
    CAM[Eufy S4 / E340] --> NVR[Eufy T8N00 / NVR S4 Max]
    NVR -->|HDMI| ENC[HDMI network encoder]
    ENC -->|RTSP| HA[Home Assistant / WebRTC]
    HA -->|HTTP REST over Wi-Fi| ESP[ESP32-S3]
    ESP -->|Native USB HID mouse| NVR
    RING[Eufy ringing binary sensor] --> HA
```

The key idea is simple:

1. Home Assistant does **not** depend on the individual Eufy P2P livestream for the S4 cameras.
2. The NVR HDMI output is used as one reliable composite live-video source.
3. Home Assistant controls which NVR page is visible by sending HTTP commands to an ESP32-S3.
4. The ESP32-S3 emulates an **absolute USB HID mouse** and clicks the NVR GUI.
