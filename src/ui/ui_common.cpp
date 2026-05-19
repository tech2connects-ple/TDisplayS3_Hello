#include "ui_common.h"

void drawHeader(const char* title, uint32_t bgColor) {
  display.fillRect(0, 0, display.width(), 28, bgColor);
  display.fillRect(0, 28, display.width(), 2, C_ACCENT);
  display.setTextDatum(MC_DATUM);
  display.setTextColor(C_TEXT_ON);
  display.setTextSize(2);
  display.drawString(title, display.width() / 2, 14);
}

void drawFooter(const char* hint) {
  display.fillRect(0, 153, display.width(), 1, C_HINT);
  display.setTextDatum(MC_DATUM);
  display.setTextColor(C_ORANGE);
  display.setTextSize(1);
  display.drawString(hint, display.width() / 2, 162);
}

bool btnPressed(int pin, unsigned long& t) {
  if (digitalRead(pin) == LOW && millis() - t > DEBOUNCE_MS) {
    t = millis();
    return true;
  }
  return false;
}
