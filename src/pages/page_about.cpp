#include "ui/ui_common.h"

void drawPageAbout() {
  display.fillScreen(TFT_BLACK);
  drawHeader("About", C_PAGE_HDR);

  int cx = display.width() / 2;
  display.setTextDatum(MC_DATUM);

  display.setTextColor(TFT_GREEN);
  display.setTextSize(2);
  display.drawString("T-Display-S3", cx, 60);

  display.fillRect(40, 78, display.width() - 80, 1, C_SEL_BG);

  display.setTextColor(C_TEXT_ON);
  display.setTextSize(1);
  display.drawString("LovyanGFX + PlatformIO", cx, 94);
  display.drawString("ESP32-S3  240 MHz", cx, 109);
  display.drawString("Flash: 16 MB  PSRAM: OPI", cx, 124);

  drawFooter("BOOT:back");
}
