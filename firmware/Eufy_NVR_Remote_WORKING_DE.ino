#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "USB.h"
#include "USBHIDMouse.h"
#include "tusb.h"

// ============================================================
// EUFY NVR REMOTE V1
// ESP32-S3 als absolute USB-HID-Maus + WLAN-Webserver
//
// NVR-Seiten:
//   1 = Klingeln
//   2 = Nord / West
//   3 = Süd / Ost
//   4 = Garage
//
// Voraussetzung:
//   - Eufy NVR befindet sich in der randlosen Vollbild-Liveansicht.
//   - Seiten 5+ sind gelöscht.
//   - Nach ESP-Neustart einmal /sync/1..4 aufrufen, passend zur
//     tatsächlich sichtbaren NVR-Seite.
// ============================================================

// ---------- WLAN EINTRAGEN ----------
const char* WIFI_SSID = "DEIN_WLAN_NAME";
const char* WIFI_PASSWORD = "DEIN_WLAN_PASSWORT";

// ---------- HTTP ----------
WebServer server(80);

// ---------- USB HID ----------
USBHIDAbsoluteMouse Mouse;

// USB-Zustand für robuste Dauerverbindung
volatile bool usbMounted = false;
volatile bool usbSuspended = false;
uint16_t lastMouseX = 0;
uint16_t lastMouseY = 0;
uint32_t lastUsbKeepAliveAt = 0;

// ---------- Absolute HID-Skala 0..32767 ----------
// 4er-Raster – kalibriert und bereits praktisch bestätigt
const uint16_t X_LINKS  = 8192;
const uint16_t X_RECHTS = 24576;
const uint16_t Y_OBEN   = 8192;
const uint16_t Y_UNTEN  = 24576;

// Seitennavigation – 2,5 mm weiter zur Kreismitte eingerückt
const uint16_t X_PFEIL_LINKS  = 1000;
const uint16_t X_PFEIL_RECHTS = 31770;
const uint16_t Y_PFEIL        = 16384;

// ---------- Timing ----------
const uint32_t CLICK_SETTLE_MS = 700;
const uint32_t PAGE_SETTLE_MS  = 1400;
const uint32_t PLAY_SETTLE_MS  = 800;
const uint32_t ROTATION_MS     = 10000;
const uint32_t DOORBELL_HOLD_MS = 120000;

// ---------- Zustand ----------
int currentPage = 0;        // 0 = unbekannt, 1..4 = bekannte Seite
bool rotationActive = false;
bool resumeRotationAfterDoorbell = false;

uint32_t nextRotationAt = 0;
uint32_t doorbellUntil = 0;

// ============================================================
// HID-Hilfen
// ============================================================

void usbEventCallback(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data) {
  if (event_base != ARDUINO_USB_EVENTS) return;

  switch (event_id) {
    case ARDUINO_USB_STARTED_EVENT:
      usbMounted = true;
      usbSuspended = false;
      break;

    case ARDUINO_USB_STOPPED_EVENT:
      usbMounted = false;
      usbSuspended = false;
      break;

    case ARDUINO_USB_SUSPEND_EVENT:
      usbSuspended = true;
      break;

    case ARDUINO_USB_RESUME_EVENT:
      usbMounted = true;
      usbSuspended = false;
      break;
  }
}

void ensureUsbAwake() {
  // Falls der NVR den HID-Port nach längerer Inaktivität schlafen legt:
  // Remote-Wakeup anstoßen und kurz auf Resume warten.
  if (tud_suspended()) {
    tud_remote_wakeup();
    delay(120);
  }

  // Ein Report auf die letzte bekannte Position sorgt dafür,
  // dass die HID-Verbindung vor dem eigentlichen Klick aktiv ist.
  Mouse.move(lastMouseX, lastMouseY);
  delay(80);
}

void moveAbs(uint16_t x, uint16_t y, uint32_t settle = CLICK_SETTLE_MS) {
  ensureUsbAwake();
  Mouse.move(x, y);
  lastMouseX = x;
  lastMouseY = y;
  delay(settle);
}

void clickAbs(uint16_t x, uint16_t y, uint32_t settle = CLICK_SETTLE_MS) {
  moveAbs(x, y, settle);
  ensureUsbAwake();
  Mouse.click(MOUSE_LEFT);
  delay(80);
}

void doubleClickAbs(uint16_t x, uint16_t y, uint32_t settle = CLICK_SETTLE_MS) {
  moveAbs(x, y, settle);
  ensureUsbAwake();
  Mouse.click(MOUSE_LEFT);
  delay(140);
  Mouse.click(MOUSE_LEFT);
  delay(80);
}

void serviceUsbKeepAlive() {
  // KEINE regelmäßige Mausposition senden.
  // Bei einer absoluten HID-Maus würde das den echten Mauszeiger
  // immer wieder auf die zuletzt gespeicherte Position zurückziehen.
  //
  // USB wird deshalb ausschließlich unmittelbar vor einem echten
  // Steuerbefehl über ensureUsbAwake() aufgeweckt.
}

void clickRightArrow() {
  clickAbs(X_PFEIL_RECHTS, Y_PFEIL);
  delay(PAGE_SETTLE_MS);
  if (currentPage >= 1 && currentPage <= 4) {
    currentPage = (currentPage == 4) ? 1 : currentPage + 1;
  }
}

void clickLeftArrow() {
  clickAbs(X_PFEIL_LINKS, Y_PFEIL);
  delay(PAGE_SETTLE_MS);
  if (currentPage >= 1 && currentPage <= 4) {
    currentPage = (currentPage == 1) ? 4 : currentPage - 1;
  }
}

// Gezielte Seitennavigation.
// Bei bekannter Position wird der kürzere Weg benutzt.
// Für Rotation 4 -> 2 vermeiden wir Seite 1 bewusst.
bool goToPage(int target) {
  if (target < 1 || target > 4) return false;
  if (currentPage == 0) return false;
  if (currentPage == target) return true;

  // Sonderfall Rotation: Seite 4 -> Seite 2 ohne Klingelseite 1
  if (rotationActive && currentPage == 4 && target == 2) {
    clickLeftArrow();   // 4 -> 3
    clickLeftArrow();   // 3 -> 2
    return true;
  }

  int rightSteps = (target - currentPage + 4) % 4;
  int leftSteps  = (currentPage - target + 4) % 4;

  if (rightSteps <= leftSteps) {
    for (int i = 0; i < rightSteps; i++) clickRightArrow();
  } else {
    for (int i = 0; i < leftSteps; i++) clickLeftArrow();
  }
  return true;
}

// ============================================================
// Klingel-Seite
// ============================================================

void wakeDoorbells() {
  // Links oben ist die Haustür-Klingelkamera aktuell nicht im Layout.
  // Deshalb dort vorerst NICHT klicken.
  clickAbs(X_RECHTS, Y_OBEN);
  delay(PLAY_SETTLE_MS);

  clickAbs(X_LINKS,  Y_UNTEN);
  delay(PLAY_SETTLE_MS);
}

bool showDoorbells() {
  if (!goToPage(1)) return false;
  wakeDoorbells();
  return true;
}

// ============================================================
// Rotation 2 -> 3 -> 4 -> 2
// ============================================================

void startRotation() {
  rotationActive = true;
  resumeRotationAfterDoorbell = false;
  doorbellUntil = 0;

  if (currentPage != 0) {
    goToPage(2);
    nextRotationAt = millis() + ROTATION_MS;
  }
}

void stopRotation() {
  rotationActive = false;
  nextRotationAt = 0;
}

void serviceRotation() {
  if (!rotationActive || currentPage == 0) return;
  if ((int32_t)(millis() - nextRotationAt) < 0) return;

  if (currentPage == 2) {
    goToPage(3);
  } else if (currentPage == 3) {
    goToPage(4);
  } else {
    // auch falls unerwartet auf Seite 1: zurück auf 2
    goToPage(2);
  }

  nextRotationAt = millis() + ROTATION_MS;
}

// ============================================================
// Klingel-Ereignis
// ============================================================

bool handleDoorbellEvent() {
  if (currentPage == 0) return false;

  resumeRotationAfterDoorbell = rotationActive;
  stopRotation();

  if (!showDoorbells()) return false;

  doorbellUntil = millis() + DOORBELL_HOLD_MS;
  return true;
}

void serviceDoorbellHold() {
  if (doorbellUntil == 0) return;
  if ((int32_t)(millis() - doorbellUntil) < 0) return;

  doorbellUntil = 0;

  if (resumeRotationAfterDoorbell) {
    resumeRotationAfterDoorbell = false;
    startRotation();
  }
}

// ============================================================
// HTTP
// ============================================================

String statusJson() {
  String s = "{";
  s += "\"page\":" + String(currentPage) + ",";
  s += "\"rotation\":" + String(rotationActive ? "true" : "false") + ",";
  s += "\"doorbell_hold\":" + String(doorbellUntil != 0 ? "true" : "false") + ",";
  s += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
  s += "\"usb_mounted\":" + String(tud_mounted() ? "true" : "false") + ",";
  s += "\"usb_suspended\":" + String(tud_suspended() ? "true" : "false");
  s += "}";
  return s;
}

void sendOk(const String& text = "OK") {
  server.send(200, "text/plain; charset=utf-8", text);
}

void sendNeedSync() {
  server.send(
    409,
    "text/plain; charset=utf-8",
    "NVR-Seite unbekannt. NVR manuell auf Seite 1-4 stellen und /sync/1 bis /sync/4 aufrufen."
  );
}

void setupRoutes() {
  server.on("/", HTTP_GET, []() {
    String html =
      "<html><head><meta name='viewport' content='width=device-width,initial-scale=1'>"
      "<style>body{font-family:sans-serif;max-width:700px;margin:30px auto;padding:0 15px}"
      "a{display:inline-block;padding:14px 18px;margin:6px;background:#eee;border-radius:8px;text-decoration:none;color:#111}"
      "</style></head><body>"
      "<h2>Eufy NVR Remote</h2>"
      "<p>Aktuelle Seite: " + String(currentPage) + "</p>"
      "<a href='/page/klingeln'>Klingeln</a>"
      "<a href='/page/nord-west'>Nord / West</a>"
      "<a href='/page/sued-ost'>Sued / Ost</a>"
      "<a href='/page/garage'>Garage</a>"
      "<a href='/rotation/start'>Rotation</a>"
      "<a href='/rotation/stop'>Rotation Stop</a>"
      "<hr><p>Sync nach Neustart:</p>"
      "<a href='/sync/1'>Sync 1</a><a href='/sync/2'>Sync 2</a>"
      "<a href='/sync/3'>Sync 3</a><a href='/sync/4'>Sync 4</a>"
      "</body></html>";
    server.send(200, "text/html; charset=utf-8", html);
  });

  server.on("/status", HTTP_GET, []() {
    server.send(200, "application/json", statusJson());
  });

  // Direkter HID-Funktionstest: Maus springt in die Bildschirmmitte.
  // Keine Seitenlogik, kein interner page-Zähler.
  server.on("/test/mouse", HTTP_ANY, []() {
    moveAbs(16384, 16384, 200);
    sendOk("MOUSE TEST CENTER");
  });

  server.on("/sync/1", HTTP_ANY, []() { currentPage = 1; stopRotation(); sendOk("SYNC PAGE 1"); });
  server.on("/sync/2", HTTP_ANY, []() { currentPage = 2; stopRotation(); sendOk("SYNC PAGE 2"); });
  server.on("/sync/3", HTTP_ANY, []() { currentPage = 3; stopRotation(); sendOk("SYNC PAGE 3"); });
  server.on("/sync/4", HTTP_ANY, []() { currentPage = 4; stopRotation(); sendOk("SYNC PAGE 4"); });

  server.on("/page/klingeln", HTTP_ANY, []() {
    stopRotation();
    if (!showDoorbells()) return sendNeedSync();
    sendOk("PAGE 1 KLINGELN");
  });

  server.on("/page/nord-west", HTTP_ANY, []() {
    stopRotation();
    if (!goToPage(2)) return sendNeedSync();
    sendOk("PAGE 2 NORD-WEST");
  });

  server.on("/page/sued-ost", HTTP_ANY, []() {
    stopRotation();
    if (!goToPage(3)) return sendNeedSync();
    sendOk("PAGE 3 SUED-OST");
  });

  server.on("/page/garage", HTTP_ANY, []() {
    stopRotation();
    if (!goToPage(4)) return sendNeedSync();
    sendOk("PAGE 4 GARAGE");
  });

  server.on("/rotation/start", HTTP_ANY, []() {
    if (currentPage == 0) return sendNeedSync();
    startRotation();
    sendOk("ROTATION START");
  });

  server.on("/rotation/stop", HTTP_ANY, []() {
    stopRotation();
    sendOk("ROTATION STOP");
  });

  // Alle drei Klingeln dürfen denselben Endpunkt aufrufen.
  server.on("/doorbell", HTTP_ANY, []() {
    if (!handleDoorbellEvent()) return sendNeedSync();
    sendOk("DOORBELL MODE");
  });

  // Später können wir /doorbell/haustuer, /tor, /buero getrennt behandeln.
  server.on("/doorbell/haustuer", HTTP_ANY, []() {
    if (!handleDoorbellEvent()) return sendNeedSync();
    sendOk("DOORBELL HAUSTUER");
  });

  server.on("/doorbell/tor", HTTP_ANY, []() {
    if (!handleDoorbellEvent()) return sendNeedSync();
    sendOk("DOORBELL TOR");
  });

  server.on("/doorbell/buero", HTTP_ANY, []() {
    if (!handleDoorbellEvent()) return sendNeedSync();
    sendOk("DOORBELL BUERO");
  });
}

// ============================================================
// SETUP / LOOP
// ============================================================

void setup() {
  Serial.begin(115200);

  // USB-HID dauerhaft robust am NVR betreiben
  USB.onEvent(usbEventCallback);
  USB.usbAttributes(TUSB_DESC_CONFIG_ATT_REMOTE_WAKEUP);

  Mouse.begin();
  USB.begin();

  delay(1200);

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.persistent(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  setupRoutes();
  server.begin();

  Serial.println();
  Serial.println("Eufy NVR Remote gestartet");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // Bewusst KEINE Mausaktion beim Boot.
  // currentPage bleibt 0, bis einmal synchronisiert wurde.
}

void loop() {
  server.handleClient();
  serviceDoorbellHold();
  serviceRotation();
  serviceUsbKeepAlive();
  delay(2);
}
