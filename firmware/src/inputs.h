#ifndef __INPUTS_H_
#define __INPUTS_H_

#include <Arduino.h>

#define THERMISTOR_PIN D0
#define ENCODER_A_PIN D8
#define ENCODER_B_PIN D9
#define ENCODER_SW_PIN D7

namespace Inputs {

  struct stateData {
    uint8_t enc_up : 1;
    uint8_t enc_down : 1;
    uint8_t btn_press : 1;
    uint8_t btn_long_press : 1;
    uint8_t dirty : 1;
    uint8_t : 3;  // blocked bits on the byte
    uint16_t temp;
  };

  void begin();
  void loop();
  void reset();
  stateData getInputs();

}  // namespace Inputs

#endif
