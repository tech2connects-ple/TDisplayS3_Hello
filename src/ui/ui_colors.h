#pragma once
// ================================================
// Color Palette (RGB565)
// คำนวณ: color = (R/8 << 11) | (G/4 << 5) | (B/8)
// ================================================
#define C_MENU_HDR  0x01EF   // น้ำเงินเข้ม   RGB( 0, 60,120)
#define C_PAGE_HDR  0x30EA   // ม่วงเข้ม     RGB(48, 28, 80)
#define C_SEL_BG    0x1325   // เขียวเข้ม   RGB(16,100, 40)
#define C_ACCENT    0x07FF   // ฟ้าสว่าง    RGB( 0,255,255)
#define C_TEXT_ON   0xFFFF   // ขาว
#define C_TEXT_OFF  0xAD75   // เทาอ่อน     RGB(168,172,168)
#define C_HINT      0x4208   // เทาเข้ม     RGB( 64, 64, 64)
#define C_ORANGE    0xFCA0   // ส้มทอง      RGB(248,144,  0)
