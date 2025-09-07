#include "./main.h"

// #include <display.h>

// Parameter 1 = number of pixels in strip
// Parameter 2 = Arduino pin number (most are valid)
// Parameter 3 = pixel type flags, add together as needed:
//   NEO_KHZ800  800 KHz bitstream (most NeoPixel products w/WS2812 LEDs)
//   NEO_KHZ400  400 KHz (classic 'v1' (not v2) FLORA pixels, WS2811 drivers)
//   NEO_GRB     Pixels are wired for GRB bitstream (most NeoPixel products)
//   NEO_RGB     Pixels are wired for RGB bitstream (v1 FLORA pixels, not v2)
//   NEO_RGBW    Pixels are wired for RGBW bitstream (NeoPixel RGBW products)
Adafruit_NeoPixel leds = Adafruit_NeoPixel(4, LED_PIN, NEO_GRB + NEO_KHZ800);

double target_temperature = 180;

// Adjust LED color according to plate temperature
void updateLed(uint16_t temp) {
  if (temp > 150) {
    leds.fill(leds.Color(5, 1, 0));
  } else if (temp > 100) {
    leds.fill(leds.Color(5, 1, 0));
  } else if (temp > 50) {
    leds.fill(leds.Color(5, 1, 0));
  } else {
    leds.fill(leds.Color(5, 1, 0));
  }
  leds.show();
}

// TODO:: implement pid
//  proportionally adjust PWM duty cycle to reach target temp
// uint16_t getPWM(uint16_t temp, uint16_t targetTemp) {
//   static uint16_t pwm = 0;

//   if (targetTemp == 0) pwm = 0;
//   int16_t t_error = targetTemp - temp;

//   return pwm + (t_error * 0.1);

//   tPid.Compute();
//   return Output;
// }

void setup() {
  Inputs::begin();
  Display::begin();
  Serial.begin(115200);

  // blink leds 3 times
  leds.begin();

  uint32_t colors[] = {leds.Color(20, 0, 0), leds.Color(10, 10, 0), leds.Color(0, 20, 0), leds.Color(0, 10, 20), leds.Color(0, 0, 20), leds.Color(0, 0, 0)};
  for (uint8_t index = 0; index < 5; index++) {
    leds.fill(colors[index]);
    leds.show();
    delay(100);
  }

  delay(500);
  Serial.println("RDY");
}

// This is based on son random article, didn't put that much thought into it

uint16_t pid(uint16_t target, uint16_t current, uint16_t max = 255, uint16_t min = 0) {
  static uint32_t debounce = 0;
  static double total_error, last_error = 0;
  static double output = 0;

  if (millis() < debounce + PID_SAMPLE_TIME_MS) return output;

  double error = target - current;
  total_error += error;  // accumalates the error - integral term

  if (total_error >= max) {
    total_error = max;
  } else if (total_error <= min) {
    total_error = min;
  }

  double delta_error = error - last_error;  // difference of error for derivative term
  last_error = error;

  output = KP * error + (KI * PID_SAMPLE_TIME_MS) * total_error + (KD / PID_SAMPLE_TIME_MS) * delta_error;  // PID control compute
  Serial.printf("OUT: %f \n", output);
  if (output >= max)
    output = max;
  else if (output <= min)
    output = min;

  Serial.printf("te %f, er %f, ", total_error, error);
  Serial.printf("de %f, o %f, ", delta_error, output);
  Serial.printf("targ %i, curr %i \n", target, current);
  debounce = millis();

  return (uint16_t)output;
}

void loop() {
  static uint8_t state = STATES::IDLE;
  static uint16_t target_temperature = 180;

  Inputs::loop();
  Inputs::stateData st = Inputs::getInputs();
  uint16_t pwm_duty = 0;

  if (st.dirty) {  // if inputs ar dirty service them and clear
    Serial.printf("st sp %i, lnp %i, encdwn %i, encu %i \n", st.btn_press, st.btn_long_press, st.enc_down, st.enc_up);

    switch (state) {
      case IDLE:  // Idle state, state at the begining and end of a cycle, heating is off and so is cooling
        if (st.btn_press) {
          state = STATES::HEATING;
        }
        if (st.btn_long_press) {
          state = STATES::MENU;
        }
        if (st.enc_up && target_temperature < MAX_TEMP) target_temperature += 5;
        if (st.enc_down && target_temperature > 0) target_temperature -= 5;
        break;

      case HEATING:  // Button pressed during heating up event, hold at current temperature
        if (st.btn_press) state = STATES::HOLDING;
        if (st.btn_long_press) state = STATES::COOLING;  // go into cooling mode
        if (st.enc_up && target_temperature < MAX_TEMP) target_temperature += 5;
        if (st.enc_down && target_temperature > 0) target_temperature -= 5;
        break;

      case HOLDING:
        if (st.btn_long_press) state = STATES::IDLE;
        if (st.btn_press) state = STATES::COOLING;
        break;

      case COOLING:
        if (st.btn_press) state = STATES::HEATING;
        if (st.btn_long_press) state = STATES::IDLE;
        break;

      case MENU:
        if (st.btn_long_press) state = STATES::IDLE;
        // TODO:: handle menu items
        break;
    }

    Inputs::reset();
  }

  // TODO:: implement profile processing
  updateLed(st.temp);
  if (state == HEATING || state == HOLDING) {
    // remember target temperature is degrees, and st.temp is tenths of degrees
    pwm_duty = pid(target_temperature * 10, st.temp, 255, 0);
  }

  analogWrite(MOSFET_PIN, pwm_duty);
  Display::displayData d = {target_temperature, st.temp, (uint16_t)pwm_duty};
  Display::update(state, d);
}
