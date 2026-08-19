# Architektur

```mermaid
flowchart LR
    CAM[Eufy S4 / E340] --> NVR[Eufy T8N00 / NVR S4 Max]
    NVR -->|HDMI| ENC[HDMI-Netzwerkencoder]
    ENC -->|RTSP| HA[Home Assistant / WebRTC]
    HA -->|HTTP REST über WLAN| ESP[ESP32-S3]
    ESP -->|native USB-HID-Maus| NVR
    RING[Eufy Ringing Binary Sensor] --> HA
```

Die Grundidee:

1. Home Assistant ist für die S4-Kameras **nicht** mehr vom einzelnen Eufy-P2P-Livestream abhängig.
2. Der HDMI-Ausgang des NVR dient als ein zuverlässiger zusammengesetzter Live-Videostream.
3. Home Assistant sendet HTTP-Befehle an einen ESP32-S3.
4. Der ESP32-S3 arbeitet als **absolute USB-HID-Maus** und bedient damit die Oberfläche des NVR.
