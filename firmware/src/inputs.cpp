#include <inputs.h>
#include <thermistor.h>

namespace Inputs {
stateData state = {0, 0};

bool checkBtn = false;

void btnChangeISR() {
  checkBtn = true;
}

void inputChangeISR() {
  static uint32_t triggers = 0;
  static uint32_t debounce_timer = millis();
  // noInterrupts();

  if (millis() < debounce_timer + 30) return;  // will prevent reentrancy for 30ms
  delayMicroseconds(2000);                     // wait for inputs to stabilize

  // Serial.printf("trig_%i debounce_timer: %i, milis: %i", triggers, debounce_timer, millis());
  // Serial.printf(" a: %i, b: %i - t: %i \n", digitalRead(ENCODER_A_PIN), digitalRead(ENCODER_B_PIN), micros());

  bool enc_b = digitalRead(ENCODER_B_PIN);
  if (enc_b) {
    state.enc_down = true;
    state.enc_up = false;
  } else {
    state.enc_down = false;
    state.enc_up = true;
  }

  state.dirty = true;
  debounce_timer = millis();
  triggers++;
}

void begin() {
  Serial.println("Initializing inputs");

  // setup pins
  pinMode(ENCODER_A_PIN, INPUT_PULLUP);
  pinMode(ENCODER_B_PIN, INPUT_PULLUP);
  pinMode(ENCODER_SW_PIN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(ENCODER_A_PIN), inputChangeISR, RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODER_SW_PIN), btnChangeISR, CHANGE);
  analogReference(AR_DEFAULT);
  analogReadResolution(16);
  interrupts();
}

void reset() {
  state.enc_down = false;
  state.enc_up = false;
  state.btn_long_press = false;
  state.btn_press = false;
  state.dirty = false;
}

void serviceBtn() {
  static bool prev_btn_state = HIGH;
  static uint32_t btn_down_time = 0;

  if (!checkBtn) return;
  bool btn = digitalRead(ENCODER_SW_PIN);

  if (!prev_btn_state && btn) {  // btn state
    if (millis() - btn_down_time > 400) {
      Serial.print(millis() - btn_down_time);
      Serial.println();
      state.btn_long_press = true;
      state.btn_press = false;
      Serial.println("long press");
    } else {
      state.btn_press = true;
      state.btn_long_press = false;
      Serial.println("regular press");
    }
    state.dirty = true;
  }

  if (prev_btn_state && !btn) {  // is a button release
    btn_down_time = millis();
  }

  // get button state
  prev_btn_state = btn;
  checkBtn = false;
}

/**
 *  returns the temperature mapped value
 *  in tenths of centigrade :ie: 375 -> 37.5c
 */
uint16_t getMappedValue(uint16_t adc_val) {
  uint16_t x1, x2 = 0;
  uint16_t y1, y2 = 0;

  // do some simple rough, and most likely innacurate approximation
  // y = y1 + ((x – x1)/(x2 - x1) * (y2 - y1)) (linear interpolation)

  uint8_t tblLen = sizeof(thermistorTbl) / sizeof(thermistorTbl[0]);
  for (uint8_t idx = 0; idx < tblLen; idx++) {
    x2 = thermistorTbl[idx][1];
    y2 = thermistorTbl[idx][0];

    if (idx > 0) {
      x1 = thermistorTbl[idx - 1][1];
      y1 = thermistorTbl[idx - 1][0];
    }

    if (adc_val < x2) {  // table is sorted so we search for the first readout that is greater than our adc_val
      uint16_t value = (y1 + (float)((float)(adc_val - x1) / (x2 - x1) * (y2 - y1))) * 10;
      return value;
    }
  }
}

void getTemp() {
  static uint8_t sampleIdx = 0;
  static uint16_t sampled = 0;

  static uint32_t debounce = millis();

  if (millis() < debounce + 100) return;  // take a measurement maximally once every 100 ms
  debounce = millis();

  sampled = (sampled + analogRead(THERMISTOR_PIN)) / 2;

  sampleIdx = ++sampleIdx % 8;  // take 8 samples before using the averaged value
  if (sampleIdx == 0) {
    state.temp = getMappedValue(sampled);
    // Serial.printf("adcval: %i, mapped: %i", avgs, state.temp);
  }
}

void loop() {
  serviceBtn();
  getTemp();
}

stateData getInputs() {
  return state;
}
}  // namespace Inputs
