# Deutsche Übersetzung des Kommentars für Issue #1477

## Funktionierender Hardware-Workaround: NVR-HDMI → RTSP + ESP32-S3 USB-HID-Steuerung

Ich möchte ein Update geben, weil ich für den in diesem Issue beschriebenen T8N00-/S4-Aufbau inzwischen einen praktischen Workaround zum Laufen gebracht habe.

**Wichtig:** Das ist **kein** Fix für das eigentliche `eufy_security`-/P2P-Problem. Das ursprüngliche Verhalten bleibt: Geräte und Sensoren werden erkannt, der einzelne Livestream kann aber auf `PREPARING` hängen bleiben.

Der Workaround umgeht diesen Videopfad:

```text
Eufy S4 / E340
      ↓
T8N00 NVR
      ↓ HDMI
HDMI-Netzwerkencoder
      ↓ RTSP
Home Assistant / WebRTC

Home Assistant
      ↓ HTTP REST / WLAN
ESP32-S3
      ↓ native USB-HID-Maus
T8N00 NVR-Oberfläche
```

### Was funktioniert

- NVR-HDMI-Liveausgang → HDMI-Encoder
- HDMI-Encoder → RTSP
- RTSP → Home Assistant WebRTC
- ESP32-S3 WLAN-Webserver
- ESP32-S3 als absolute USB-HID-Maus
- HA-REST-Befehl → ESP32 → NVR-Seitenwechsel
- feste Auswahl der NVR-Seiten
- externe Rotation durch den ESP32
- Auswahl einer Einzelseite beendet die Rotation
- NVR-Vollbild kann geöffnet/verlassen werden, ohne die ESP-Rotation zu stoppen
- manuelles Umschalten auf die Klingelseite und Aktivieren der konfigurierten E340-Felder

Mein NVR verwendet nur vier Seiten:

1. Klingeln
2. Nord / West
3. Süd / Ost
4. Garage

Rotation: `2 → 3 → 4 → 2`.

### Entscheidendes ESP32-S3-Detail

Arduino IDE:

```text
Board: ESP32S3 Dev Module
Werkzeuge → USB Mode → USB-OTG (TinyUSB)
```

Das war entscheidend. Mit `Hardware CDC and JTAG` lief der ESP-Webserver, aber der NVR erhielt keine HID-Mausbefehle.

Die funktionierende Lösung verwendet `USBHIDAbsoluteMouse` mit absoluten Koordinaten (`0 ... 32767`) statt relativer Mausbewegungen.

Bestätigte Pfeilkoordinaten in meiner NVR-Oberfläche:

```text
links  = 1000, 16384
rechts = 31770, 16384
```

### Klingeln

Der ESP stellt außerdem `/doorbell` bereit. Home Assistant kann diesen Endpunkt über die vorhandenen Eufy-`ringing`-Binary-Sensoren aufrufen. Dadurch wird auf die NVR-Klingelseite gewechselt und die konfigurierten Klingelfelder werden aktiviert.

Die automatische `ringing`-Automation ist im Projekt als letzte Schicht enthalten; nach der Installation sollte sie einmal mit einer echten Klingel komplett getestet werden.

### Vollständiges Projekt

Firmware, HA-REST-Befehle, Dashboard-Beispiele, Klingel-Automation, Kalibrierwerte und Anleitung:

`https://github.com/YOUR-USER/eufy-nvr-home-assistant-hid-workaround`

Noch einmal: Das behebt nicht die native P2P-Implementierung. Es ist ein Hardware-Workaround für Installationen, bei denen der HDMI-Ausgang des NVR zuverlässig funktioniert, Home-Assistant-P2P aber nicht.
