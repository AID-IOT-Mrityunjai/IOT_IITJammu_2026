# 1 "C:\\Users\\MRITYU~1\\AppData\\Local\\Temp\\tmpilf01udj"
#include <Arduino.h>
# 1 "D:/2027/Education/2026_IOT_Course/IIOT_Kit/IIOT_V4/examples/5_Module_Applications/05_02_BMP_OLED/05_02_BMP_OLED/05_02_BMP_OLED.ino"
# 24 "D:/2027/Education/2026_IOT_Course/IIOT_Kit/IIOT_V4/examples/5_Module_Applications/05_02_BMP_OLED/05_02_BMP_OLED/05_02_BMP_OLED.ino"
#include <Adafruit_BMP280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Arduino.h>
#include <IIOT_V4_Pinout.h>
#include <Wire.h>

#define SEALEVELPRESSURE_HPA (1013.25)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_BMP280 bmp;
bool bmpFound = false;
float temperature, humidity, pressure, altitude;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
void setup();
void loop();
#line 41 "D:/2027/Education/2026_IOT_Course/IIOT_Kit/IIOT_V4/examples/5_Module_Applications/05_02_BMP_OLED/05_02_BMP_OLED/05_02_BMP_OLED.ino"
void setup() {
    Serial.begin(115200);
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
    delay(100);

    bmpFound = bmp.begin(0x76) || bmp.begin(0x77);
    Serial.println(bmpFound ? "BMP280 found"
                            : "BMP280 not found on J8: showing the chip temperature instead");

    if (!display.begin(SSD1306_SWITCHCAPVCC, I2C_ADDR_OLED)) {
        Serial.println(F("SSD1306 allocation failed"));
        for (;;);
    }
    delay(2000);
}


void loop() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0, 20);

    if (!bmpFound) {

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





    display.println();

    display.display();
    delay(1000);
}