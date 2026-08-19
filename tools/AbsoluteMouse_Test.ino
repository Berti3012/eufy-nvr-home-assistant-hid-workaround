#include <Arduino.h>
#include "USB.h"
#include "USBHIDMouse.h"

USBHIDAbsoluteMouse Mouse;

void setup() {
  Mouse.begin();
  USB.begin();
  delay(8000);

  Mouse.move(4096, 4096);
  delay(1500);

  Mouse.move(16384, 16384);
  delay(1500);

  Mouse.move(28672, 16384);
  delay(1500);

  Mouse.move(16384, 16384);
}

void loop() {}
