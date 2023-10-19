#ifndef __INPUTS_H_
#define __INPUTS_H_

#include <Arduino.h>

#define THERMISTOR_PIN D10
#define ENCODER_A_PIN D3
#define ENCODER_B_PIN D2
#define ENCODER_SW_PIN D1

namespace Inputs {
struct inputsState {
  uint8_t enc_up : 1;
  uint8_t enc_down : 1;
  uint8_t btn_press : 1;
  uint8_t btn_long_press : 1;
  uint8_t : 4;  // blocked 4 bits on the byte
};

void begin();
uint16_t getTemp();
void loop();
inputsState getInputs();
}  // namespace Inputs

#endif
