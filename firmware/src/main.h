#include <Adafruit_NeoPixel.h>
#include <Arduino.h>
#include <display.h>
#include <inputs.h>
#define NOT_A_PIN -1

/** PIN MAPPING */
#define SDA_PIN D4
#define SCL_PIN D5

#define THERMISTOR_PIN D10
#define LED_PIN D0

#define MOSFET_PIN D9

#define STRIP_LEN 4
#define ISR_DEBOUNCE 5  // debounce isr by 5 ms to prevent noise

enum STATES {
  HEATING,
  HOLDING,
  IDLE,
  COOLING,
  MENU,
};

enum INPUT_STATES {
  ENC_UP,
  ENC_DOWN,
  BTN_PRESS,
  BTN_LONG_PRESS,
  NONE
};
