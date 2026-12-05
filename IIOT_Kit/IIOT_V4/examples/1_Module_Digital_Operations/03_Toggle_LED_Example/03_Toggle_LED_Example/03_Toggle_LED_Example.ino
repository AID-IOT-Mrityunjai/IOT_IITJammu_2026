#include <Arduino.h>

#define PIN_BUTTON  4   // SW1, on board (active LOW, R7 is the pull-up)
#define PIN_BUZZER  16  // on board
#define PIN_EXT_LED 48  // J20 pin 6, EXTRA COMPONENT: LED + 330 ohm to GND

#define OUTPUT_PIN PIN_BUZZER  // or PIN_EXT_LED

// Runs on every press and release (both edges)
//ISR fxn
void IRAM_ATTR onButtonChange() {
  // Button is active LOW: pressed = 0, so output = !button
  digitalWrite(OUTPUT_PIN, !digitalRead(PIN_BUTTON));
}

void setup() {
  pinMode(OUTPUT_PIN, OUTPUT);
  pinMode(PIN_BUTTON, INPUT);  // the board's R7 is the pull-up

  // Set the starting state, then let the interrupt take over
  digitalWrite(OUTPUT_PIN, !digitalRead(PIN_BUTTON));
  attachInterrupt(  //function to map resource ,event and isr function
    digitalPinToInterrupt(PIN_BUTTON), //resource 
    onButtonChange,  //isr function
    CHANGE // event
  );
}

void loop() {
  // Nothing to do here: the interrupt handles the button
}