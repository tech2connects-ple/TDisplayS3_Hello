#include "ui/ui_common.h"
#include <WiFi.h>
#include <time.h>

// UTC offset สำหรับไทย = UTC+7 = 7×3600 วินาที
#define NTP_GMT_OFFSET   (7 * 3600)
#define NTP_SERVER       "pool.ntp.org"

// ================================================
// แก้ SSID และ Password ของ Wi-Fi ที่นี่
// ================================================
#define WIFI_SSID  " my_wifi_ssid"
#define WIFI_PASS  "my_wifi_password"

static unsigned long s_tick = 0;

// ── วาด signal bar 4 ขีด ──────────────────────
// x,y = มุมซ้ายล่างของกลุ่ม bar  rssi = ค่า dBm
static void drawSignalBars(int x, int y, int rssi) {
  int filled = 1;
  if      (rssi >= -60) filled = 4;
  else if (rssi >= -70) filled = 3;
  else if (rssi >= -80) filled = 2;

  for (int i = 0; i < 4; i++) {
    int bh    = 4 + i * 4;          // สูง 4, 8, 12, 16 px
    int bx    = x + i * 9;
    int by    = y - bh;
    uint32_t c = (i < filled) ? C_ACCENT : C_HINT;
    display.fillRect(bx, by, 7, bh, c);
  }
}

// ── วาด content ตามสถานะ Wi-Fi ───────────────
static void renderWifi() {
  display.fillRect(0, 32, display.width(), 120, TFT_BLACK);   // ลบ content เก่า

  int           cx  = display.width() / 2;
  wl_status_t   sta = WiFi.status();
  display.setTextDatum(MC_DATUM);

  if (sta == WL_CONNECTED) {
    // ── ตั้งค่า NTP ครั้งแรกที่ WiFi เชื่อมต่อสำเร็จ ──
    static bool s_ntpSet = false;
    if (!s_ntpSet) {
      configTime(NTP_GMT_OFFSET, 0, NTP_SERVER);
      s_ntpSet = true;
    }
    // ── เชื่อมต่อแล้ว ──────────────────────────
    display.setTextColor(TFT_GREEN);
    display.setTextSize(2);
    display.drawString("Connected", cx, 54);

    display.fillRect(20, 68, display.width() - 40, 1, C_SEL_BG);  // เส้นแบ่ง

    display.setTextColor(C_TEXT_ON);
    display.setTextSize(1);
    display.drawString(WiFi.SSID().c_str(), cx, 80);
    display.drawString(WiFi.localIP().toString().c_str(), cx, 95);

    // signal bars + dBm
    int rssi = WiFi.RSSI();
    drawSignalBars(cx - 25, 122, rssi);
    char dBm[16];
    snprintf(dBm, sizeof(dBm), "%d dBm", rssi);
    display.setTextColor(C_HINT);
    display.setTextSize(1);
    display.drawString(dBm, cx + 22, 116);

  } else if (sta == WL_CONNECT_FAILED || sta == WL_NO_SSID_AVAIL) {
    // ── เชื่อมต่อล้มเหลว ────────────────────────
    display.setTextColor(TFT_RED);
    display.setTextSize(2);
    display.drawString("Failed", cx, 62);

    display.setTextColor(C_HINT);
    display.setTextSize(1);
    const char* reason = (sta == WL_NO_SSID_AVAIL)
                         ? "SSID not found"
                         : "Wrong password?";
    display.drawString(reason, cx, 92);
    display.drawString("Check WIFI_SSID / WIFI_PASS", cx, 107);

  } else {
    // ── กำลังเชื่อมต่อ ──────────────────────────
    display.setTextColor(C_ORANGE);
    display.setTextSize(2);
    display.drawString("Connecting...", cx, 62);

    display.setTextColor(C_HINT);
    display.setTextSize(1);
    display.drawString(WIFI_SSID, cx, 92);
  }
}

// ── public ────────────────────────────────────

void drawPageWifi() {
  s_tick = millis();

  display.fillScreen(TFT_BLACK);
  drawHeader("Wi-Fi", C_PAGE_HDR);

  if (WiFi.status() != WL_CONNECTED) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }

  renderWifi();
  drawFooter("BOOT:back");
}

void tickPageWifi() {
  if (millis() - s_tick < 2000) return;   // อัปเดตทุก 2 วินาที
  s_tick = millis();
  renderWifi();
}
