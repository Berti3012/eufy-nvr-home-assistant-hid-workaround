# Firmware-Hinweise

`Eufy_NVR_Remote_WORKING_DE.ino` ist die aktuell funktionierende ESP32-S3-Firmware des Workarounds.

## Kritische Arduino-IDE-Einstellungen

- Board: `ESP32S3 Dev Module`
- getesteter ESP32 Arduino Core: `3.3.11`
- **Werkzeuge → USB Mode → USB-OTG (TinyUSB)**
- Programmierung über den USB-C-Anschluss `COM`.
- Der native Anschluss `USB` / OTG kommt für die HID-Maus an den USB-Hub des Eufy-NVR.

Wenn `USB Mode` auf `Hardware CDC and JTAG` steht, kann WLAN funktionieren, während die HID-Maus am NVR nicht funktioniert.

## Vor dem Flashen

Diese zwei Zeilen anpassen:

```cpp
const char* WIFI_SSID = "DEIN_WLAN_NAME";
const char* WIFI_PASSWORD = "DEIN_WLAN_PASSWORT";
```

## Nach jedem ESP32-Neustart

Die Firmware startet absichtlich mit `currentPage = 0`.

NVR manuell auf die tatsächlich sichtbare Seite stellen und einmal aufrufen:

```text
http://ESP32-IP/sync/1
http://ESP32-IP/sync/2
http://ESP32-IP/sync/3
http://ESP32-IP/sync/4
```

`/status` zeigt den internen Firmware-Zustand.

## Aktuelle Klingel-Klickpositionen

Die funktionierende Firmware klickt derzeit:
- rechts oben
- links unten

Links oben wird absichtlich nicht geklickt, weil diese Klingel während der Tests zeitweise nicht im NVR-Layout vorhanden war.

Wenn dein Klingel-Layout anders aussieht, `wakeDoorbells()` entsprechend anpassen.
