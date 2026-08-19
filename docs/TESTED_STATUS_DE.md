# Teststatus

## Im beschriebenen Aufbau bestätigt

- Live-Ausgang des Eufy T8N00 über HDMI
- HDMI-Encoder → RTSP
- RTSP → Home Assistant WebRTC
- ESP32-S3 WLAN-Webserver
- native ESP32-S3 USB-HID-Maus
- absolute HID-Koordinaten unter Windows und am Eufy-NVR
- Home-Assistant-REST-Befehl → ESP32
- ESP32 → NVR-Seitenumschaltung
- manuelle Auswahl der NVR-Seiten 1–4
- automatische Rotation über ESP
- Auswahl einer Einzelseite beendet die Rotation
- NVR-Vollbild rein/raus beendet die externe ESP-Rotation nicht
- manuelle Klingelseite und Klicks zum Aktivieren der Klingelstreams

## Enthalten, aber einmal im eigenen Aufbau real testen

- Home-Assistant-`ringing`-Automation → `/doorbell`

Zum Zeitpunkt der Paketerstellung war diese Automation als letzte Home-Assistant-Schicht eingebaut; nach dem Einfügen sollte noch ein echter Klingel-End-to-End-Test durchgeführt werden.

## Kein nativer Integrations-Fix

Der P2P-Zustand `PREPARING` wird dadurch nicht repariert.
Der Workaround umgeht diesen Videopfad über den HDMI-Ausgang des NVR.
