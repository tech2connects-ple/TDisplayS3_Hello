#pragma once
// ป้องกันไม่ให้ไฟล์นี้ถูก include ซ้ำสองครั้ง (header guard)

#define LGFX_USE_V1
// บอกให้ LovyanGFX ใช้ API เวอร์ชัน 1 ซึ่งรองรับ Bus_Parallel8
// ต้องกำหนดก่อน #include <LovyanGFX.hpp> เสมอ

#include <LovyanGFX.hpp>
// โหลดไลบรารี LovyanGFX ที่ใช้ควบคุมหน้าจอ

// ------------------------------------------------
// สร้างคลาส LGFX สำหรับบอร์ด T-Display-S3 โดยเฉพาะ
// สืบทอดจาก lgfx::LGFX_Device ซึ่งเป็นคลาสหลักของ LovyanGFX
// ------------------------------------------------
class LGFX : public lgfx::LGFX_Device {

  // ประกาศ "อุปกรณ์" ภายในที่จำเป็น 3 ตัว:
  lgfx::Panel_ST7789   _panel;  // ตัวขับหน้าจอ ST7789 (chip บนจอ LCD)
  lgfx::Bus_Parallel8  _bus;    // บัสสื่อสาร 8-bit Parallel (ไม่ใช่ SPI!)
  lgfx::Light_PWM      _light;  // ควบคุมความสว่าง Backlight ด้วย PWM

public:
  LGFX() {
    // Constructor — ทุกการตั้งค่าทำที่นี่ตอนสร้าง object

    // ================================================
    // ส่วนที่ 1: ตั้งค่าบัส (Bus_Parallel8)
    // T-Display-S3 ส่งข้อมูลผ่านสาย 8 เส้น (D0–D7) พร้อมกัน
    // เร็วกว่า SPI เพราะส่งทีละ 8 บิตแบบขนาน
    // ================================================
    {
      auto cfg = _bus.config();       // ดึง struct ตั้งค่าของบัสมาแก้ไข

      cfg.freq_write = 8000000;       // ความเร็วในการส่งข้อมูล = 8 MHz
                                      // (ปรับสูงขึ้นได้ถ้าต้องการความเร็ว แต่อาจไม่เสถียร)

      // ขาสัญญาณควบคุมบัส:
      cfg.pin_wr  =  8;  // WR (Write Strobe) — pulse ทุกครั้งที่ส่งข้อมูล
      cfg.pin_rd  =  9;  // RD (Read Strobe)  — ใช้ตอนอ่านข้อมูลกลับ (ไม่ค่อยใช้)
      cfg.pin_rs  =  7;  // RS / DC (Data/Command) — บอกจอว่าที่ส่งไปคือ "คำสั่ง" หรือ "ข้อมูลภาพ"

      // ขาข้อมูล 8 เส้น (D0–D7) — ส่งพร้อมกันทีละ 1 byte
      cfg.pin_d0  = 39;
      cfg.pin_d1  = 40;
      cfg.pin_d2  = 41;
      cfg.pin_d3  = 42;
      cfg.pin_d4  = 45;
      cfg.pin_d5  = 46;
      cfg.pin_d6  = 47;
      cfg.pin_d7  = 48;

      _bus.config(cfg);         // บันทึกการตั้งค่าลงบัส
      _panel.setBus(&_bus);     // บอกแผง Panel ให้ใช้บัสที่ตั้งค่าไว้
    }

    // ================================================
    // ส่วนที่ 2: ตั้งค่าแผงหน้าจอ (Panel_ST7789)
    // ST7789 คือ chip ควบคุม LCD บนบอร์ด T-Display-S3
    // ================================================
    {
      auto cfg = _panel.config();     // ดึง struct ตั้งค่าของ Panel มาแก้ไข

      // ขาควบคุมแผง:
      cfg.pin_cs   =  6;  // CS (Chip Select) — เลือกว่าจะคุยกับจอนี้
      cfg.pin_rst  =  5;  // RST (Reset)      — รีเซ็ตจอ (ใช้ตอน init)
      cfg.pin_busy = -1;  // BUSY             — จอนี้ไม่มีขานี้ (-1 = ไม่ใช้)

      // ขนาดหน้าจอที่มองเห็นได้จริง (portrait):
      cfg.panel_width   = 170;  // กว้าง 170 pixel
      cfg.panel_height  = 320;  // สูง  320 pixel

      // ขนาด RAM ภายใน chip ST7789 (ใหญ่กว่าจอจริงเล็กน้อย):
      cfg.memory_width  = 240;  // RAM กว้าง 240 pixel (มีพื้นที่เหลือ 70 pixel)
      cfg.memory_height = 320;  // RAM สูง  320 pixel

      // offset คือ "จุดเริ่มต้น" ของจอจริงใน RAM:
      cfg.offset_x = 35;  // เริ่มที่ column 35 ใน RAM (= (240-170)/2 = กึ่งกลาง)
      cfg.offset_y =  0;  // เริ่มที่ row 0 ใน RAM (ไม่มี offset แกน Y)

      cfg.invert    = true;   // สีบนจอนี้ถูก invert — ต้องแก้ด้วย true เพื่อให้สีถูกต้อง
      cfg.rgb_order = false;  // ลำดับสี RGB ปกติ (ไม่ต้องสลับ R กับ B)
      cfg.readable  = false;  // ไม่รองรับการอ่านข้อมูลกลับจากจอ
      cfg.bus_shared = false; // บัสนี้ใช้เฉพาะจอ ไม่แชร์กับ SD card หรืออุปกรณ์อื่น

      _panel.config(cfg);     // บันทึกการตั้งค่าลงแผง Panel
    }

    // ================================================
    // ส่วนที่ 3: ตั้งค่า Backlight (Light_PWM)
    // ใช้ PWM ปรับความสว่างหน้าจอได้ 0–255
    // ================================================
    {
      auto cfg = _light.config();     // ดึง struct ตั้งค่า Backlight มาแก้ไข

      cfg.pin_bl      = 38;    // ขาที่ต่อกับ Backlight LED
      cfg.invert      = false; // ไม่ invert (HIGH = สว่าง, LOW = ดับ)
      cfg.freq        = 44100; // ความถี่ PWM (Hz) — 44100 Hz เพื่อหลีกเลี่ยงเสียงรบกวน
      cfg.pwm_channel = 7;     // ใช้ช่อง PWM หมายเลข 7 ของ ESP32

      _light.config(cfg);         // บันทึกการตั้งค่า Backlight
      _panel.setLight(&_light);   // ติด Backlight เข้ากับ Panel
    }

    // ================================================
    // ส่วนที่ 4: เชื่อม Panel เข้ากับ LGFX_Device
    // ต้องเรียกสุดท้ายเสมอ หลังตั้งค่าทุกอย่างเสร็จ
    // ================================================
    setPanel(&_panel);
  }
};
