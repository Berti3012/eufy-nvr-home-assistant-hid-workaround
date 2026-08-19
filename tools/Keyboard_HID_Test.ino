#include <Arduino.h>
#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

void setup() {
  Keyboard.begin();
  USB.begin();
  delay(8000);
  Keyboard.print("ESP32 HID TEST OK");
}

void loop() {}
