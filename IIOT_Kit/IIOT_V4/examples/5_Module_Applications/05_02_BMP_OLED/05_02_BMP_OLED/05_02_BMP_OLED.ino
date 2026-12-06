
/**
 * @file 05_02_BMP_OLED.ino
 * @author Mrityunjai Kumar (mrityunjai@sincgrid.com)
 * @brief
 * @version 0.1
 * @date 2022-09-20
 *
 * Copyright Sincgrid LLP
 *
 * Problem statement:- Show temperature, pressure and altitude on the OLED
 *
 * Board: IIOT LITE V4
 *   On board : SSD1306 128x64 OLED at 0x3C on I2C (SDA IO1, SCL IO2);
 *              JP1/JP2 set the OLED supply
 *   EXTRA COMPONENT NEEDED : BMP280 temperature / pressure module. The board
 *     has no environmental sensor: plug the module into the I2C header J8
 *     (3V3, GND, SDA, SCL). Address 0x76 or 0x77.
 *   Without the BMP280 the sketch still runs and the OLED shows the ESP32-S3
 *   die temperature (temperatureRead()). That is the chip's own temperature,
 *   so it reads well above room temperature.
 */

#include <Adafruit_BMP280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Arduino.h>
#include <IIOT_V4_Pinout.h>
#include <Wire.h>

#define SEALEVELPRESSURE_HPA (1013.25)  // standard sea-level pressure
#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels

Adafruit_BMP280 bmp;   // EXTRA COMPONENT on J8
bool bmpFound = false;
float temperature, humidity, pressure, altitude;
// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
void setup() {
    Serial.begin(115200);
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
    delay(100);
        Serial.setDebugOutput(true);  // route log_x() output to Serial

    bmpFound = bmp.begin(0x76) || bmp.begin(0x77);
    Serial.println(bmpFound ? "BMP280 found"
                            : "BMP280 not found on J8: showing the chip temperature instead");
    if(!bmpFound){
        log_e("Sensor not found");
    }else{
        log_i("found");
    }

    if (!display.begin(SSD1306_SWITCHCAPVCC, I2C_ADDR_OLED)) {  // on-board OLED
        Serial.println(F("SSD1306 allocation failed"));
        for (;;);
    }
    delay(2000);
}

// long _stage_millis=0;
void loop() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0, 20);

    if (!bmpFound) {
        // No BMP280: show something the board itself can measure
        display.println("BMP280 not fitted");
        display.println("(extra part, on J8)");
        display.println();
        display.print("Chip temp = ");
        display.print(temperatureRead());
        display.println(" *C");
        display.display();
        delay(1000);
        return;
    }

    temperature = bmp.readTemperature();
    // humidity = bmp.readHumidity();
    pressure = bmp.readPressure() / 100.0F;
    altitude = bmp.readAltitude(SEALEVELPRESSURE_HPA);

    display.print("Temp = ");
    display.print(bmp.readTemperature());
    display.println(" *C");

    display.print("Pressure = ");
    display.print(bmp.readPressure() / 100.0F);
    display.println(" hPa");

    display.print("Alt = ");
    display.print(bmp.readAltitude(SEALEVELPRESSURE_HPA));
    display.println(" m");

    // display.print("Humidity = ");
    // display.print(bmp.readHumidity());
    // display.println(" %");

    display.println();

    display.display();
    delay(1000);
}