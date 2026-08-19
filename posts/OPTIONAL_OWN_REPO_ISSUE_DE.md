# Projekt-Tracking: T8N00 / S4 → Home Assistant über HDMI + ESP32-S3 HID

Dieses Issue dient im eigenen Repository als öffentliche Feedback-/Tracking-Stelle für den HDMI- + ESP32-S3-USB-HID-Workaround.

## Einsatzbereich

Für Eufy T8N00 / NVR S4 Max, wenn:
- Geräte und Sensoren in Home Assistant vorhanden sind
- der HDMI-Ausgang des NVR funktioniert
- einzelne P2P-Livestreams in Home Assistant nicht verfügbar sind oder auf `PREPARING` hängen

## Aktuell bestätigte Funktionen

- HDMI → RTSP → Home Assistant
- absolute ESP32-S3 USB-HID-Steuerung des NVR
- direkte Seitenwahl
- automatische Rotation
- feste Seitenwahl beendet Rotation
- manuelles Aktivieren der Klingelseite
- Home-Assistant-REST-Steuerung

## Gewünschtes Feedback

Bitte angeben:
- NVR-Firmware-/UI-Version
- ob die absoluten Pfeilkoordinaten unverändert funktionieren
- verwendetes Seitenlayout
- ESP32-S3-Modell
- ggf. notwendige Koordinatenänderungen

Das ist ein Workaround-Projekt, kein nativer Fix für `eufy_security`.
