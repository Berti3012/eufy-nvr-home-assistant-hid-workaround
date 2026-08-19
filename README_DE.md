# Eufy T8N00 / S4 → Home Assistant HDMI + ESP32-S3-HID-Workaround

Ein praktischer Workaround für Eufy T8N00 / NVR S4 Max, wenn Home Assistant Geräte und Sensoren erkennt, der einzelne P2P-Livestream aber dauerhaft auf `PREPARING` hängen bleibt.

> **Das ist kein nativer Fix für `eufy_security`.**
> Der problematische P2P-Videopfad wird umgangen: Der HDMI-Ausgang des NVR wird zum Live-Videostream und ein ESP32-S3 bedient den NVR als USB-HID-Maus aus Home Assistant heraus.

Bezug: `fuatakgun/eufy_security` Issue #1477.

## Getesteter Aufbau

- Eufy T8N00 / NVR S4 Max
- 6 × Eufy S4 PoE-Kameras
- 3 × Eufy Video Doorbell E340
- HDMI-Netzwerkencoder
- ESP32-S3 mit nativem USB-OTG
- USB-Hub am NVR
- Home Assistant
- WebRTC/go2rtc für den RTSP-Stream des HDMI-Encoders

## Architektur

```mermaid
flowchart LR
    C[Eufy S4 / E340] --> N[Eufy T8N00 NVR]
    N -->|HDMI| E[HDMI-Encoder]
    E -->|RTSP| H[Home Assistant]
    H -->|REST / WLAN| S[ESP32-S3]
    S -->|USB-HID absolute Maus| N
```

## Warum das funktioniert

Die Eufy-App und der HDMI-Ausgang des NVR können die Kameras anzeigen, obwohl Home Assistant keinen nutzbaren P2P-Livestream erhält. Deshalb wird der NVR selbst als Video-Multiplexer verwendet.

Home Assistant zeigt nur einen RTSP-Stream: den HDMI-Ausgang des NVR. Für die Auswahl einer Kameragruppe sendet Home Assistant einen REST-Befehl an den ESP32. Der ESP32 arbeitet als absolute USB-Maus und bedient die Seitennavigation des NVR.

## Verwendete NVR-Seiten

1. Klingeln
2. Nord / West
3. Süd / Ost
4. Garage

Nicht benötigte Seiten wurden gelöscht, damit die Navigation eindeutig ist.

Rotation:

```text
2 → 3 → 4 → 2 → ...
```

Wird eine Einzelseite gewählt, beendet die Firmware die Rotation.

Bei einem Klingelereignis kann vorübergehend Seite 1 aufgerufen werden. War vorher Rotation aktiv, kann die Firmware sie nach der Haltezeit wieder aufnehmen.

## ESP32-S3

### Arduino IDE

Getestet:

- Arduino IDE 2.3.10
- ESP32 by Espressif Systems 3.3.11
- Board: `ESP32S3 Dev Module`

### Ganz wichtige USB-Einstellung

```text
Werkzeuge → USB Mode → USB-OTG (TinyUSB)
```

Diese Einstellung war entscheidend. Bei `Hardware CDC and JTAG` funktionierte der WLAN-Webserver, aber nicht die HID-Maus am NVR.

### Anschlüsse

- `COM`: Programmieren / seriell
- nativer `USB` / OTG: HID-Verbindung zum NVR
- über einen USB-Hub können Originalmaus/-tastatur und ESP32 gleichzeitig am NVR bleiben

## Absolute HID-Koordinaten

Verwendet wird `USBHIDAbsoluteMouse`.

Bereich:

```text
0 ... 32767
```

Bestätigte Zentren im 4er-Raster:

```text
links oben     8192,  8192
rechts oben   24576,  8192
links unten    8192, 24576
rechts unten  24576, 24576
```

Bestätigte Pfeilpositionen:

```text
Pfeil links    1000, 16384
Pfeil rechts  31770, 16384
```

Bei einer anderen NVR-/UI-Version kann eine kleine Neukalibrierung nötig sein.

## Firmware-Endpunkte

```text
/status
/test/mouse

/sync/1
/sync/2
/sync/3
/sync/4

/page/klingeln
/page/nord-west
/page/sued-ost
/page/garage

/rotation/start
/rotation/stop

/doorbell
/doorbell/haustuer
/doorbell/tor
/doorbell/buero
```

Nach jedem ESP-Neustart einmal auf die tatsächlich sichtbare NVR-Seite synchronisieren.

## Home Assistant

1. REST-Befehle aus `home-assistant/rest_commands.yaml` übernehmen.
2. Je nach HA-Konfiguration neu laden/neustarten.
3. RTSP-Ausgang des HDMI-Encoders in einer WebRTC-Karte anzeigen.
4. Buttons für die Seitenwahl anlegen.
5. Optional `home-assistant/automation_doorbell_example.yaml` anlegen und die Platzhalter durch die eigenen `ringing`-Entitäten ersetzen.

## Inhalt des Repositories

Siehe englische `README.md` für die vollständige Dateiliste.

## Teststatus

Siehe `docs/TESTED_STATUS_DE.md`.

Die manuelle Kette Home Assistant → REST → ESP32 → NVR sowie die Rotation sind im beschriebenen Aufbau bestätigt.

Die Klingel-Automation ist als letzte Schicht enthalten; nach dem Einfügen bitte einmal mit einer echten Klingel komplett testen.

## Verhältnis zum Upstream-Projekt

Dieses Repository ist ein unabhängiger Workaround und nicht mit Eufy oder `eufy_security` verbunden.

Die Upstream-Integration wird dadurch nicht verändert.
