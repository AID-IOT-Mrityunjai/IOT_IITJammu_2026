
/**
 * @file 02_DigitalRead_Example.ino
 * @author Mrityunjai Kumar (mrityunjai@sincgrid.com)
 * @brief
 * @version 0.1
 * @date 2022-09-20
 *
 * Copyright Sincgrid LLP
 *
 * Problem statement:- Switch the output on while the button is pressed, otherwise off
 *
 * Board: IIOT LITE V4
 *   On board : button SW1 on IO4 (10k pull-up, reads LOW while pressed),
 *              buzzer on IO16 (HIGH = on)
 *   EXTRA COMPONENT NEEDED : none for the buzzer version.
 *     The board has no plain LED. To "glow an LED" instead, fit an LED + 330 ohm
 *     resistor from J20 pin 6 (IO48) to J20 pin 1 (GND) and set OUTPUT_PIN
 *     to PIN_EXT_LED.
 */

#include <Arduino.h>

#define PIN_BUTTON  4   // SW1, on board
#define PIN_BUZZER  16  // on board
#define PIN_EXT_LED 48  // J20 pin 6, EXTRA COMPONENT: LED + 330 ohm to GND

#define OUTPUT_PIN PIN_BUZZER  // or PIN_EXT_LED

void setup() {
  // put your setup code here, to run once:
  pinMode(OUTPUT_PIN, OUTPUT);
  pinMode(PIN_BUTTON, INPUT);  // the board's R7 is the pull-up
}


void loop() {
  // put your main code here, to run repeatedly:
  if (!digitalRead(PIN_BUTTON)) {
    digitalWrite(OUTPUT_PIN, HIGH);
  }
  else {
    digitalWrite(OUTPUT_PIN, LOW);
  }
}
