#pragma once
#include "ui/ui_common.h"

// ================================================
// Page descriptor — ลงทะเบียน page ใน main.cpp
// ================================================
struct Page {
  const char*  label;       // ชื่อที่แสดงในเมนู
  void        (*draw)();    // วาดหน้า (เรียกครั้งเดียวตอนเข้า)
  void        (*tick)();    // live update ทุก loop() — nullptr ถ้าไม่ต้องการ
};

void drawMenu(const Page pages[], int count, int cursor);
void tickMenu();   // เรียกทุก loop() ตอน MENU state — อัปเดต date/time
