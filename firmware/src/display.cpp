#include <display.h>

namespace Display {

// U8G2_SH1106_128X64_NONAME_1_HW_I2C oled(U8G2_R0, /* reset=*/U8X8_PIN_NONE);
U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, /* clock=*/SCL, /* data=*/SDA, /* reset=*/U8X8_PIN_NONE);

void begin() {
  Serial.println("Initializing display");
  Wire.begin();
  delay(500);
  scan();
  // oled.setBusClock(100000L);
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
    Serial.printf("Scanning addr %i \n", address);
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
  Serial.println("testing d");
  oled.setDrawColor(0);
  oled.drawBox(0, 0, 128, 64);
  oled.updateDisplay();
  oled.setDrawColor(1);
  delay(200);
  oled.drawBox(0, 0, 128, 64);
  oled.updateDisplay();
  delay(200);
  oled.drawUTF8(10, 32, "Starting...");
  oled.updateDisplay();
  oled.sendBuffer();
}

void showIdleScreen(displayData data) {
  oled.setFont(FONT_BIG);
  oled.drawUTF8(24, 12, "== IDLE ==");
  oled.drawLine(4, 14, 124, 14);

  oled.setFont(FONT_BIGGER);
  oled.drawUTF8(20, 42, String(data.current_temp / 10).c_str());
  oled.drawUTF8(84, 42, "c");

  oled.setFont(FONT);
  oled.drawLine(4, 50, 124, 50);
  oled.drawUTF8(0, 62, "TARGET");
  oled.drawUTF8(42, 62, String(data.target_temp).c_str());
  oled.drawUTF8(64, 62, "c");

  oled.drawUTF8(84, 62, "PWM");
  oled.drawUTF8(94, 62, String(((float)data.pwm / (float)255) * (float)100).c_str());
}

void showHeatingScreen(displayData data) {
  oled.setFont(FONT_BIG);
  oled.drawUTF8(10, 12, "== HEATING ==");
  oled.drawLine(4, 14, 124, 14);

  oled.setFont(FONT_BIGGER);
  oled.drawUTF8(20, 42, String(data.current_temp / 10).c_str());
  oled.drawUTF8(84, 42, "c");

  oled.setFont(FONT);
  oled.drawLine(4, 50, 124, 50);
  oled.drawUTF8(0, 62, "TARGET");
  oled.drawUTF8(42, 62, String(data.target_temp).c_str());
  oled.drawUTF8(64, 62, "c");

  oled.drawUTF8(84, 62, "PWM");
  oled.drawUTF8(94, 62, String(((float)data.pwm / (float)255) * (float)100).c_str());
}

void showProfileMenu(displayData data) {
  oled.drawUTF8(64, 50, "Profile:");
  oled.drawUTF8(76, 50, "standard");
}

void showHoldingScreen(displayData data) {
  oled.setFont(FONT_BIG);
  oled.drawUTF8(18, 12, "_ HOLDING _");
  oled.drawLine(4, 14, 124, 14);

  oled.setFont(FONT_BIGGER);
  oled.drawUTF8(20, 42, String(data.current_temp / 10).c_str());
  oled.drawUTF8(84, 42, "c");

  oled.setFont(FONT);
  oled.drawLine(4, 50, 124, 50);
  oled.drawUTF8(0, 62, "TARGET");
  oled.drawUTF8(42, 62, String(data.target_temp).c_str());
  oled.drawUTF8(64, 62, "c");

  oled.drawUTF8(84, 62, "PWM");
  oled.drawUTF8(94, 62, String(((float)data.pwm / (float)255) * (float)100).c_str());
}

void showCoolingScreen(displayData data) {
  oled.setFont(FONT_BIG);
  oled.drawUTF8(18, 12, "_ COOLING _");
  oled.drawLine(4, 14, 124, 14);

  oled.setFont(FONT_BIGGER);
  oled.drawUTF8(20, 42, String(data.current_temp / 10).c_str());
  oled.drawUTF8(84, 42, "c");

  oled.setFont(FONT);
  oled.drawLine(4, 50, 124, 50);
  oled.drawUTF8(0, 62, "TARGET");
  oled.drawUTF8(42, 62, String(data.target_temp).c_str());
  oled.drawUTF8(64, 62, "c");

  oled.drawUTF8(84, 62, "P");
  oled.drawUTF8(94, 62, String(((float)data.pwm / (float)255) * (float)100).c_str());
}

void update(uint8_t state, displayData data) {
  oled.setDrawColor(0);
  oled.drawBox(0, 0, 128, 64);
  oled.setDrawColor(1);
  oled.setDrawColor(0);
  oled.drawBox(0, 0, 128, 64);
  oled.setDrawColor(1);

  switch (state) {
    case STATES::IDLE:
      showIdleScreen(data);
      break;

    case STATES::HEATING:
      showHeatingScreen(data);
      break;

    case STATES::HOLDING:
      showHoldingScreen(data);
      break;

    case STATES::COOLING:
      showCoolingScreen(data);
      break;

    case STATES::MENU:
      showProfileMenu(data);
      break;
  }

  oled.sendBuffer();
  oled.display();
}
}  // namespace Display