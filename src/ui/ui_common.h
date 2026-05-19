#pragma once
#include "LGFX_TDisplayS3.h"   // อยู่ใน src/ เข้าถึงได้ผ่าน -I src
#include "ui_colors.h"         // อยู่ใน folder เดียวกัน

#define DEBOUNCE_MS 200

extern LGFX display;

void drawHeader(const char* title, uint32_t bgColor);
void drawFooter(const char* hint);
bool btnPressed(int pin, unsigned long& t);
