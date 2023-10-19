#include <display.h>

namespace Display {

// U8G2_SH1106_128X64_NONAME_1_HW_I2C oled(U8G2_R0, /* reset=*/U8X8_PIN_NONE);
U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, /* clock=*/SCL, /* data=*/SDA, /* reset=*/U8X8_PIN_NONE);

void begin() {
  Serial.println("Initializing display");
  Wire.begin();
  delay(500);

  // oled.setI2CAddress(0x3C);

  oled.begin();
  oled.setFont(FONT);
  oled.setContrast(100);
  oled.clearDisplay();
  oled.sendBuffer();

  test();
}

void scan() {
  byte error, address;
  int nDevices;

  Serial.println("Scanning...");

  nDevices = 0;
  for (address = 1; address < 127; address++) {
    // The i2c_scanner uses the return value of
    // the Write.endTransmisstion to see if
    // a device did acknowledge to the address.
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16)
        Serial.print("0");
      Serial.print(address, HEX);
      Serial.println("  !");

      nDevices++;
    } else if (error == 4) {
      Serial.print("Unknown error at address 0x");
      if (address < 16)
        Serial.print("0");
      Serial.println(address, HEX);
    }
  }
  if (nDevices == 0)
    Serial.println("No I2C devices found\n");
  else
    Serial.println("done\n");
}

void test() {
  Serial.println("testing display");
  for (uint8_t i = 0; i < 4; i++) {
    oled.clearDisplay();
    if (i % 2 == 0) {
      oled.drawButtonUTF8(10, 24, U8G2_BTN_BW1 + U8G2_BTN_XFRAME, 0, 1, 1, String(i).c_str());
    } else {
      oled.drawButtonUTF8(10, 24, U8G2_BTN_BW1 + U8G2_BTN_XFRAME + U8G2_BTN_INV, 0, 1, 1, String(i).c_str());
    }

    oled.updateDisplay();
    oled.sendBuffer();
    delay(1000);
  }

  // for (uint8_t i; i < 4; i++) {
  //   oled.clearDisplay();
  //   oled.drawButtonUTF8(i * 32, i * 8, U8G2_BTN_BW1 + U8G2_BTN_XFRAME, 0, 1, 1, "testo");
  //   oled.updateDisplay();
  //   oled.sendBuffer();
  //   delay(200);
  // }
}

}  // namespace Display
