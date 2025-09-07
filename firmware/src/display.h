#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#define FONT u8g2_font_spleen6x12_mf
#define FONT_BIG u8g2_font_spleen8x16_mf
#define FONT_BIGGER u8g2_font_spleen16x32_mf

#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// // U8G2_SSD1306_128X32_UNIVISION_1_SW_I2C u8g2(U8G2_R0, /* clock=*/ 21, /* data=*/ 20, /* reset=*/ U8X8_PIN_NONE);   // Adafruit Feather M0 Basic Proto + FeatherWing OLED
// // U8G2_SSD1306_128X32_UNIVISION_1_SW_I2C u8g2(U8G2_R0, /* clock=*/ SCL, /* data=*/ SDA, /* reset=*/ U8X8_PIN_NONE);   // Adafruit Feather ESP8266/32u4 Boards + FeatherWing OLED
// // U8G2_SSD1306_128X32_UNIVISION_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);   // Adafruit ESP8266/32u4/ARM Boards + FeatherWing OLED
// // U8G2_SSD1306_128X32_UNIVISION_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE, /* clock=*/ SCL, /* data=*/ SDA);   // pin remapping with ESP8266 HW I2C

// // U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// // U8G2_SH1106_128X32_VISIONOX_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

namespace Display {
// // U8G2_SH1106_128X64_NONAME_1_HW_I2C oled;

enum STATES {
  HEATING,
  HOLDING,
  IDLE,
  COOLING,
  MENU,
};

struct displayData {
  uint16_t target_temp;
  uint16_t current_temp;
  uint16_t pwm;
  uint16_t menu;
};

void test();
void scan();
void begin();
void update(uint8_t state, displayData data);

}  // namespace Display

#endif