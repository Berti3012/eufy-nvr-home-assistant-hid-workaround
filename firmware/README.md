# Firmware notes

`Eufy_NVR_Remote_WORKING.ino` is the working ESP32-S3 firmware used for the workaround.

## Critical Arduino IDE settings

- Board: `ESP32S3 Dev Module`
- ESP32 Arduino Core tested: `3.3.11`
- **Tools → USB Mode → USB-OTG (TinyUSB)**
- Program the board through its `COM` USB-C connector.
- Connect the board's native `USB` / OTG connector to the Eufy NVR USB hub for HID control.

If `USB Mode` remains `Hardware CDC and JTAG`, Wi-Fi may work while USB HID mouse control does not.

## Before flashing

Edit:

```cpp
const char* WIFI_SSID = "DEIN_WLAN_NAME";
const char* WIFI_PASSWORD = "DEIN_WLAN_PASSWORT";
```

Then flash the firmware.

## After every ESP32 restart

The firmware intentionally starts with `currentPage = 0`.

Put the NVR manually on the page that is actually visible and call one of:

```text
http://ESP32-IP/sync/1
http://ESP32-IP/sync/2
http://ESP32-IP/sync/3
http://ESP32-IP/sync/4
```

The `/status` endpoint shows the firmware state.

## Current doorbell tile clicks

The working firmware currently clicks:
- top-right tile
- bottom-left tile

The top-left tile is intentionally not clicked because that doorbell was temporarily absent from the NVR layout during testing.

Adapt `wakeDoorbells()` if your NVR page contains a different doorbell layout.
