#include "menu.h"
#include <time.h>

// ================================================
// Layout constants  (หน้าจอ 320×170, Landscape)
// ================================================
//  Header  : y =  0 – 37  (38px) — "MENU" + date/time
//  Accent  : y = 38 – 39  ( 2px)
//  Row i   : y = 42 + i*28        (height 27px, gap 1px)
//  Footer  : separator y=153, text y=162
// ================================================
#define HDR_H      38
#define ROW_START  42
#define ROW_H      28   // spacing ระหว่าง rows (fillRect ใช้ ROW_H-1 = 27px)

// ── วาด date/time ในแถวล่างของ header ────────────
// ก่อนเรียก: header bg ต้องถูก fill แล้ว
static void drawDateTime() {
  struct tm info;
  display.setTextSize(1);

  if (!getLocalTime(&info, 0)) {
    // NTP ยังไม่ sync
    display.setTextDatum(MC_DATUM);
    display.setTextColor(C_HINT);
    display.drawString("-- sync NTP... --", display.width() / 2, 27);
    return;
  }

  char dateBuf[20], timeBuf[12];
  strftime(dateBuf, sizeof(dateBuf), "%d %b %Y", &info);   // "18 May 2026"
  strftime(timeBuf, sizeof(timeBuf), "%H:%M:%S", &info);   // "14:30:25"

  display.setTextColor(C_ACCENT);
  display.setTextDatum(ML_DATUM);
  display.drawString(dateBuf, 6, 27);
  display.setTextDatum(MR_DATUM);
  display.drawString(timeBuf, display.width() - 6, 27);
}

// ── วาดเมนูทั้งหน้า ───────────────────────────────
void drawMenu(const Page pages[], int count, int cursor) {
  display.fillScreen(TFT_BLACK);

  // Header bar
  display.fillRect(0, 0, display.width(), HDR_H, C_MENU_HDR);
  display.setTextDatum(MC_DATUM);
  display.setTextColor(C_TEXT_ON);
  display.setTextSize(2);
  display.drawString("MENU", display.width() / 2, 11);
  drawDateTime();
  display.fillRect(0, HDR_H, display.width(), 2, C_ACCENT);   // accent line

  // Items
  for (int i = 0; i < count; i++) {
    int  rowY   = ROW_START + i * ROW_H;
    int  textY  = rowY + (ROW_H - 1) / 2;   // กึ่งกลางแนวตั้ง = rowY+13
    bool sel    = (i == cursor);

    if (sel) {
      display.fillRect(0, rowY, display.width(), ROW_H - 1, C_SEL_BG);
      display.fillRect(0, rowY, 4,               ROW_H - 1, C_ACCENT);
      display.setTextDatum(ML_DATUM);
      display.setTextColor(C_ACCENT);
      display.setTextSize(2);
      display.drawString(">", 10, textY);
      display.setTextColor(C_TEXT_ON);
      display.drawString(pages[i].label, 36, textY);
    } else {
      display.setTextDatum(ML_DATUM);
      display.setTextColor(C_TEXT_OFF);
      display.setTextSize(2);
      display.drawString(pages[i].label, 36, textY);
    }
  }

  drawFooter("BOOT:next  |  KEY:enter");
}

// ── อัปเดต date/time ทุก 1 วินาที ────────────────
// เรียกจาก loop() ตอน appState == MENU
void tickMenu() {
  static unsigned long last = 0;
  if (millis() - last < 1000) return;
  last = millis();

  // ลบแค่แถว date/time (y=19–36) แล้ว redraw — ไม่แตะ "MENU" และ items
  display.fillRect(0, 19, display.width(), 19, C_MENU_HDR);
  drawDateTime();
}
