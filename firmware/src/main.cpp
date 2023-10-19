#include "./main.h"

#define LATCH_PIN 10

// #include <display.h>

// Parameter 1 = number of pixels in strip
// Parameter 2 = Arduino pin number (most are valid)
// Parameter 3 = pixel type flags, add together as needed:
//   NEO_KHZ800  800 KHz bitstream (most NeoPixel products w/WS2812 LEDs)
//   NEO_KHZ400  400 KHz (classic 'v1' (not v2) FLORA pixels, WS2811 drivers)
//   NEO_GRB     Pixels are wired for GRB bitstream (most NeoPixel products)
//   NEO_RGB     Pixels are wired for RGB bitstream (v1 FLORA pixels, not v2)
//   NEO_RGBW    Pixels are wired for RGBW bitstream (NeoPixel RGBW products)
Adafruit_NeoPixel leds = Adafruit_NeoPixel(4, LED_PIN, NEO_GRB + NEO_KHZ400);

uint16_t target_temperature = 0;

// Adjust LED color according to plate temperature
void updateLed(uint16_t temp) {
  // if (temp > 150) {
  //   for (uint8_t i; i < STRIP_LEN; i++) {
  //     leds.setPixelColor(i, leds.Color(255, 0, 0));
  //   }
  // } else if (temp > 100) {
  //   for (uint8_t i; i < STRIP_LEN; i++) {
  //     leds.setPixelColor(i, leds.Color(255, 100, 0));
  //   }
  // } else if (temp > 50) {
  //   for (uint8_t i; i < STRIP_LEN; i++) {
  //     leds.setPixelColor(i, leds.Color(100, 100, 0));
  //   }
  // } else {
  //   for (uint8_t i; i < STRIP_LEN; i++) {
  //     leds.setPixelColor(i, leds.Color(0, 100, 200));
  //   }
  // }
  // leds.fill(leds.Color(50, 10, 0));
  // leds.show();
}

// proportionally adjust PWM duty cycle to reach target temp
uint16_t getPWM(uint16_t temp, uint16_t targetTemp) {
  static uint16_t pwm = 0;
  if (targetTemp == 0) pwm = 0;

  return pwm;
}

/**
 * Performs required tasks depending on the mode we're running in
 *
 *
 */
uint8_t serviceState(Inputs::inputsState inputs, uint16_t current_temp) {
  uint8_t state = STATES::IDLE;
  // TODO:" states are temporrary to set a placeholder for future behaviour"

  switch (state) {
    case IDLE:  // Idle state, state at the begining and end of a cycle, heating is off and so is cooling
      if (inputs.btn_press) return STATES::HEATING;
      if (inputs.btn_long_press) return STATES::MENU;
      if (inputs.enc_up) target_temperature += 5;
      if (inputs.enc_down) target_temperature -= 5;
      break;

    case HEATING:  // Button pressed during heating up event, hold at current temperature
      if (inputs.btn_press) state = STATES::HOLDING;
      if (inputs.btn_long_press) state = STATES::COOLING;  // go into cooling mode
      if (inputs.enc_up) target_temperature += 5;
      if (inputs.enc_down) target_temperature += 5;
      break;

    case HOLDING:
      if (inputs.btn_long_press) state = STATES::IDLE;
      if (inputs.btn_press) state = STATES::COOLING;
      break;

    case COOLING:
      if (inputs.btn_press) state = STATES::HEATING;
      if (inputs.btn_long_press) state = STATES::IDLE;
      break;

    case MENU:
      if (inputs.btn_long_press) state = STATES::IDLE;
      break;
  }

  return state;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(5, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  // Display::begin();
  // Inputs::begin();

  // // blink leds 3 times
  // leds.begin();

  // uint32_t colors[] = {leds.Color(20, 0, 0), leds.Color(10, 10, 0), leds.Color(0, 20, 0), leds.Color(0, 10, 20), leds.Color(0, 0, 20), leds.Color(0, 0, 0)};
  // for (uint8_t index = 0; index < 5; index++) {
  //   leds.fill(colors[index]);
  //   leds.show();
  //   delay(1000);
  // }

  // delay(500);
  // Serial.println("RDY");
}

inline void sendByte(uint8_t data) {
  digitalWrite(9, LOW);
  digitalWrite(LATCH_PIN, LOW);
  // return the latch pin high to signal chip that it
  // no longer needs to listen for information
  shiftOut(5, 9, MSB_FIRST, data);
  // LSBFIRST
  delayMicroseconds(100);
  digitalWrite(LATCH_PIN, HIGH);
}

inline void clearRegs() {
  sendByte(0xFF);
  sendByte(0xFF);
  sendByte(0xFF);
}

void loop() {
  static uint8_t x = 0b10101010;

  // uint16_t temp = getTemp(8);
  // Inputs::loop();
  // // Display::test();
  // serviceState(Inputs::getInputs(), 33);

  // lets test the shift function by sedning some bits
  sendByte(x);
  delay(150);
  x = x ^ 0xFF;

  clearRegs();
  delay(150);
}
