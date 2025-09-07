#include <Adafruit_NeoPixel.h>
#include <Arduino.h>
#include <display.h>
#include <inputs.h>

#define NOT_A_PIN -1

#define LED_PIN D1
#define MOSFET_PIN D10
#define STRIP_LEN 4

#define MAX_TEMP 250

#define KI 0.01
#define KP 0.002
#define KD 0.003
#define PID_SAMPLE_TIME_MS 200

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
