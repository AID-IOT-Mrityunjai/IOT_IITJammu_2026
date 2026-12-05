
/**
 * @file 05_01_Toggle_LED_Example.ino (05_03 simple version)
 * @author Mrityunjai Kumar (mrityunjai@sincgrid.com)
 * @brief
 * @version 0.1
 * @date 2022-09-20
 *
 * Copyright Sincgrid LLP
 *
 * Problem statement:- Toggle the status LED colour (blue, red, green) with
 * FastLED, all in loop()
 *
 * Board: IIOT LITE V4
 *   On board : 2 x WS2812B RGB LED on IO38 (the first, D3, shows the colour)
 *   EXTRA COMPONENT NEEDED : none
 */

#include <Arduino.h>
#include <FastLED.h>
// #include <Ws2812b_led.h>
#include <IIOT_V4_Pinout.h>

#define NUM_LEDS WS2812B_COUNT  // 2 on the board: D3, D10
#define STATUS_LED (leds[0])
#define NETWORK_LED (leds[1])
CRGB leds[NUM_LEDS];

void setup() {
    FastLED.addLeds<WS2812B, PIN_LED_WS2812_DATA, GRB>(leds, NUM_LEDS);  // GRB ordering is typical
    FastLED.setBrightness(80);
    FastLED.clear();  // second LED off
}

void loop() {

    STATUS_LED= CRGB::Blue;
    FastLED.show();
    delay(2000);
    
    STATUS_LED= CRGB::Red;
    FastLED.show();
    delay(2000);
    
    STATUS_LED = CRGB::Green;
    FastLED.show();
    delay(2000);
}