# Workaround / Projekt: Eufy T8N00 + S4-Livebild in Home Assistant über HDMI + ESP32-S3 USB-HID

Ich veröffentliche einen Hardware-Workaround für T8N00 / NVR S4 Max, wenn Home Assistant Geräte und Sensoren erkennt, aber kein nutzbarer einzelner P2P-Livestream verfügbar ist.

Das Projekt entstand bei der Untersuchung von `eufy_security` Issue #1477.

## Wichtige Abgrenzung

Das ist **kein Fix der Integration** und fügt keine native S4-RTSP-/P2P-Unterstützung hinzu.

Verwendet werden stattdessen:

- der **HDMI-Ausgang des NVR** als Live-Videoquelle
- ein **HDMI-Netzwerkencoder** für RTSP
- **Home Assistant WebRTC/go2rtc**
- ein **ESP32-S3** über natives USB am NVR
- der ESP32 als **absolute USB-HID-Maus**
- einfache Home-Assistant-REST-Befehle zur Steuerung der NVR-Oberfläche

## Architektur

```text
S4 / E340 → T8N00 NVR → HDMI-Encoder → RTSP → Home Assistant
                                      ↑
                         USB HID ← ESP32-S3 ← REST / WLAN
```

## Umgesetzte Funktionen

- direkte Auswahl von vier NVR-Seiten
- automatische Rotation der Hauptkameraseiten
- feste Seitenwahl beendet die Rotation
- optionaler Klingelmodus
- HA-`ringing`-Sensoren können die Klingelseite auslösen
- NVR-Vollbild bleibt nutzbar
- Originalmaus/-tastatur können über einen USB-Hub parallel angeschlossen bleiben

## Entscheidendes Implementierungsdetail

ESP32-S3 in Arduino IDE:

```text
Werkzeuge → USB Mode → USB-OTG (TinyUSB)
```

Verwendet wird `USBHIDAbsoluteMouse`; relative Mausbewegungen waren nicht zuverlässig genug.

## Vollständiger Quellcode und Dokumentation

`https://github.com/YOUR-USER/eufy-nvr-home-assistant-hid-workaround`

Enthalten:
- ESP32-S3-Firmware
- absolute HID-Testsketche
- Home-Assistant-REST-Befehle
- Klingel-Automation
- Dashboard-Beispiele
- Architektur und Einschränkungen
- Dokumentation auf Englisch und Deutsch
