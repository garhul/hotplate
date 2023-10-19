#include <inputs.h>

namespace Inputs {
inputsState inputs = {0, 0, 0};
uint32_t inputDirty = 0;

void inputChangeISR() {
  if (inputDirty != 0) return;
  // static uint32_t debounce_timer = millis() + 10;  // debounce by 1 ms
  // if (millis() < debounce_timer) return;
  // debounce_timer = millis() + 10;  // will prevent reentrancy for 1ms

  inputDirty = millis();
}

void begin() {
  Serial.println("Initializing inputs");

  // setup pins
  pinMode(ENCODER_A_PIN, INPUT_PULLUP);
  pinMode(ENCODER_B_PIN, INPUT_PULLUP);
  pinMode(ENCODER_SW_PIN, INPUT_PULLUP);

  attachInterrupt(ENCODER_A_PIN, inputChangeISR, FALLING);
  attachInterrupt(ENCODER_SW_PIN, inputChangeISR, CHANGE);

  // setup ADC
  ADC->CTRLB.reg = ADC_CTRLB_PRESCALER_DIV512 |  // Divide Clock ADC GCLK by 512 (48MHz/512 = 93.7kHz)
                   ADC_CTRLB_RESSEL_16BIT;       // Set ADC resolution to either 16-bit accumulation/averaging mode
  while (ADC->STATUS.bit.SYNCBUSY)
    ;                                            // Wait for synchronization
  ADC->AVGCTRL.reg = ADC_AVGCTRL_ADJRES(0x4) |   // Divide the accumulated 16-bit value by 4 generating an averaged 12-bit result
                     ADC_AVGCTRL_SAMPLENUM_256;  // Accumulates 256 samples generating 16-bit value
  ADC->SAMPCTRL.reg = 0x3f;                      // Set max Sampling Time Length to half divided ADC clock pulse times SAMPCTRL (341.33us)
  ADC->INPUTCTRL.bit.MUXPOS = 0x0;               // Set the analog input to A0
  while (ADC->STATUS.bit.SYNCBUSY)
    ;                         // Wait for synchronization
  ADC->CTRLA.bit.ENABLE = 1;  // Enable the ADC
  while (ADC->STATUS.bit.SYNCBUSY)
    ;
}

void resetInputs() {
  inputs.enc_down = false;
  inputs.enc_up = false;
  inputs.btn_long_press = false;
  inputs.btn_press = false;
}

void serviceInputs() {
  static bool btn_state = true;
  static uint32_t btn_down_time = 0;

  if (inputDirty == 0 || (millis() - inputDirty) < 5) return;

  bool btn = digitalRead(ENCODER_SW_PIN);
  bool enc_a = digitalRead(ENCODER_A_PIN);
  bool enc_b = digitalRead(ENCODER_B_PIN);

  if (!btn_state && btn) {
    if (millis() - btn_down_time > 200) {
      Serial.print(millis() - btn_down_time);
      inputs.btn_long_press = true;
      inputs.btn_press = false;
    } else {
      inputs.btn_press = true;
      inputs.btn_long_press = false;
      Serial.println("regular press");
    }
  }

  if (btn_state && !btn) {  // is a button release
    btn_down_time = millis();
  }

  // get button state
  btn_state = btn;
  if (!enc_a && !enc_b) {
    inputs.enc_down = true;
    inputs.enc_up = false;
  }
  if (!enc_a && enc_b) {
    inputs.enc_down = false;
    inputs.enc_up = true;
  }

  inputDirty = 0;
}

/** returns the current temp*/
uint16_t getTemp(uint8_t averages) {
  // Initiate a software trigger to start an ADC conversion
  ADC->SWTRIG.bit.START = 1;
  // Wait for write synchronization
  while (ADC->STATUS.bit.SYNCBUSY)
    ;
  // Wait for the conversion to complete
  while (!ADC->INTFLAG.bit.RESRDY)
    ;
  ADC->INTFLAG.bit.RESRDY = 1;  // Clear the result ready (RESRDY) interrupt flag
  while (ADC->STATUS.bit.SYNCBUSY)
    ;  // Wait for read synchronization
  return ADC->RESULT.reg;
}

void loop() {
  serviceInputs();
}

inputsState getInputs() {
  return inputs;
}

}  // namespace Inputs
