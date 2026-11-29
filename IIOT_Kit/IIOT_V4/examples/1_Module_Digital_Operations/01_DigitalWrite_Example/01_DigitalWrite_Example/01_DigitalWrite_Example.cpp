/**
 * @file 01_DigitalWrite_Example.ino
 * @brief digitalWrite: switch one output HIGH and LOW.
 *
 * Board: IIOT LITE V4
 *   On board : buzzer on IO16 (BC817 low-side switch, HIGH = on)
 *   EXTRA COMPONENT NEEDED : none for the buzzer version.
 *     The board has no plain LED. For the LED version of the idea, fit an
 *     LED + 330 ohm resistor from J20 pin 6 (IO48) to J20 pin 1 (GND) and
 *     set OUTPUT_PIN to PIN_EXT_LED below.
 *
 * Do not use IO4 as an output: it is the SW1 button, and pressing SW1 while
 * the pin drives HIGH shorts the pin to GND.
 */
#include <Arduino.h>

#define PIN_BUZZER  16  // on board
#define PIN_EXT_LED 48  // J20 pin 6, EXTRA COMPONENT: LED + 330 ohm to GND

#define OUTPUT_PIN PIN_BUZZER  // or PIN_EXT_LED

void setup() {
  // put your setup code here, to run once:
  pinMode(OUTPUT_PIN, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(OUTPUT_PIN, HIGH);
  delay(100);  // short "on": a buzzer is loud. Use 500 for an LED.

  digitalWrite(OUTPUT_PIN, LOW);
  delay(900);
}
