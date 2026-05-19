#include "ui/ui_common.h"

void drawPageLed() {
  display.fillScreen(TFT_BLACK);
  drawHeader("LED Blink", C_PAGE_HDR);

  display.setTextDatum(MC_DATUM);
  display.setTextColor(C_ORANGE);
  display.setTextSize(2);
  display.drawString("LED is blinking!", display.width() / 2, 80);
  display.setTextColor(C_HINT);
  display.setTextSize(1);
  display.drawString("(demo page)", display.width() / 2, 112);

  drawFooter("BOOT:back");
}
