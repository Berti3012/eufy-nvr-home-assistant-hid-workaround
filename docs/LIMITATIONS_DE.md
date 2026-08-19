# Grenzen und Voraussetzungen

- Das ist ein **Hardware-Workaround**, kein Fix für `eufy_security` oder `eufy-security-ws`.
- Home Assistant erhält den HDMI-Ausgang des NVR als **einen Videostream**, nicht je S4-Kamera einen eigenen RTSP-Stream.
- Die ESP32-Firmware erwartet die randlose Live-Ansicht des NVR.
- Die Reihenfolge der NVR-Seiten muss bekannt sein. Getestet wurden nur Seiten 1–4.
- Nach einem ESP-Neustart einmal `/sync/1` bis `/sync/4` passend zur sichtbaren Seite aufrufen.
- Absolute Klickkoordinaten können nach größeren NVR-UI-/Firmware-Änderungen neu kalibriert werden müssen.
- Akku-Klingeln beenden den Live-Stream nach einigen Minuten; `/doorbell` aktiviert die konfigurierten Felder erneut.
- Die aktuelle funktionierende Firmware weckt zwei Klingel-Felder, weil eine Klingel während des Tests zeitweise nicht in Screen 1 vorhanden war.
