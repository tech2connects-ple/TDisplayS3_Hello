#include "ui/ui_common.h"

static unsigned long s_tick = 0;

static void renderTime() {
  char buf[12];
  unsigned long s = millis() / 1000;
  snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu", s / 3600, (s % 3600) / 60, s % 60);
  display.setTextDatum(MC_DATUM);
  display.setTextColor(C_ACCENT);
  display.setTextSize(3);
  display.drawString(buf, display.width() / 2, 88);
}

void drawPageUptime() {
  s_tick = millis();

  display.fillScreen(TFT_BLACK);
  drawHeader("Uptime", C_PAGE_HDR);

  renderTime();

  display.setTextDatum(MC_DATUM);
  display.setTextColor(C_HINT);
  display.setTextSize(1);
  display.drawString("HH : MM : SS  since boot", display.width() / 2, 128);

  drawFooter("BOOT:back");
}

void tickPageUptime() {
  if (millis() - s_tick < 1000) return;
  s_tick = millis();
  display.fillRect(0, 68, display.width(), 44, TFT_BLACK);
  renderTime();
}
