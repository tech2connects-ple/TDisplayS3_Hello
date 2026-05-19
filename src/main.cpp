#include <Arduino.h>
#include "menu/menu.h"
#include "pages/page_led.h"
#include "pages/page_uptime.h"
#include "pages/page_about.h"
#include "pages/page_wifi.h"

// ================================================
// display object (extern ใน ui/ui_common.h)
// ================================================
LGFX display;

// ================================================
// ปุ่มกด
// ================================================
#define BTN_BOOT  0    // GPIO0  — เลื่อน cursor / กลับเมนู
#define BTN_KEY  14    // GPIO14 — เข้า item

// ================================================
// ลงทะเบียน Pages ทั้งหมด
// ── เพิ่ม page ใหม่ ──────────────────────────────
//   1. สร้างไฟล์ใน pages/page_xxx.h + .cpp
//   2. #include "pages/page_xxx.h"
//   3. เพิ่ม entry ใน PAGES[] ด้านล่าง
// ─────────────────────────────────────────────────
const Page PAGES[] = {
  { "LED Blink", drawPageLed,    nullptr        },
  { "Uptime",    drawPageUptime, tickPageUptime },
  { "About",     drawPageAbout,  nullptr        },
  { "Wi-Fi",     drawPageWifi,  tickPageWifi   },
};
const int N_PAGES = sizeof(PAGES) / sizeof(PAGES[0]);

// ================================================
// State
// ================================================
int      cursor   = 0;
enum     AppState { MENU, PAGE };
AppState appState = MENU;

unsigned long lastBoot = 0;
unsigned long lastKey  = 0;

// ================================================
// setup()
// ================================================
void setup() {
  Serial.begin(115200);

  pinMode(15, OUTPUT);
  digitalWrite(15, HIGH);
  delay(100);

  pinMode(BTN_BOOT, INPUT_PULLUP);
  pinMode(BTN_KEY,  INPUT_PULLUP);

  display.init();
  display.setRotation(1);
  display.setBrightness(200);
  display.fillScreen(TFT_BLACK);

  drawMenu(PAGES, N_PAGES, cursor);
  Serial.println("Ready");
}

// ================================================
// loop()
// ================================================
void loop() {
  if (appState == MENU) {
    tickMenu();   // อัปเดต date/time ในหัวเมนูทุก 1 วินาที
    if (btnPressed(BTN_BOOT, lastBoot)) {
      cursor = (cursor + 1) % N_PAGES;
      drawMenu(PAGES, N_PAGES, cursor);
    }
    if (btnPressed(BTN_KEY, lastKey)) {
      appState = PAGE;
      PAGES[cursor].draw();
    }

  } else {  // PAGE
    if (PAGES[cursor].tick) PAGES[cursor].tick();
    if (btnPressed(BTN_BOOT, lastBoot)) {
      appState = MENU;
      drawMenu(PAGES, N_PAGES, cursor);
    }
  }
}
