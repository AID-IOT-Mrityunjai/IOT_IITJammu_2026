#pragma once
/************************************************************************
 * IIOT LITE V4 (ESP32-S3-WROOM-1-N16R2): the pins these examples use.
 * Taken from the board's KiCad PCB; connector names are the silkscreen's.
 *
 * ON BOARD (nothing to add): SW1 button, buzzer, 2 x WS2812B RGB LED,
 * SSD1306 OLED, PCF8563 RTC, W5500 Ethernet, microSD socket, 2 x RS-485,
 * RS-232, A7672S LTE modem, Wi-Fi and BLE (inside the ESP32-S3), and the
 * ESP32-S3 die temperature sensor (temperatureRead()).
 *
 * NOT on the board. An example that needs one of these says
 * "EXTRA COMPONENT NEEDED" in its header:
 *   - a plain LED: fit LED + 330 ohm from J20 pin 6 (IO48) to J20 pin 1 (GND),
 *     or use the WS2812B / buzzer instead
 *   - any temperature, pressure or humidity sensor (BMP280, BME280, DHT...):
 *     plug the module into the I2C header J8
 *   - a potentiometer or other analog source: IO3 on J26 pin 5 is the only
 *     free ADC pin (keep JP5 open)
 ************************************************************************/

/* ---------------------------------------------------------- on-board I/O */
#define PIN_BUTTON_ON_BOARD 4   // SW1 to GND, 10k pull-up: reads LOW while pressed
#define PIN_BUZZER          16  // BC817 low-side switch: HIGH = buzzer on

// WS2812B D3 -> D10, 3V3-powered; the data chain continues on J13 pin 2
#define PIN_WS2812B         38
#define PIN_LED_WS2812_DATA 38  // same pin, the name FastLED code uses
#define WS2812B_COUNT       2   // LEDs fitted on the board

/* ------------------------------------------------- I2C (and header J8) */
#define PIN_I2C_SDA 1
#define PIN_I2C_SCL 2
#define I2C_ADDR_OLED 0x3C      // SSD1306 128x64, on board (JP1/JP2 set its supply)
#define I2C_ADDR_RTC  0x51      // PCF8563, on board; its ~INT pin is not routed

/* --------------------------------------------- W5500 Ethernet (MOD3) */
#define PIN_ETH_CS   15
#define PIN_ETH_SCLK 10
#define PIN_ETH_MISO 11
#define PIN_ETH_MOSI 12
#define PIN_ETH_INT  13
#define PIN_ETH_RST  14

/* ----------------------------------------- microSD (socket P1, SPI) */
// Shares the W5500's SPI bus. Fit all four J27 jumpers (1-2, 3-4, 5-6, 7-8).
#define PIN_SD_CARD_CLK  10
#define PIN_SD_CARD_MISO 11
#define PIN_SD_CARD_MOSI 12
#define PIN_SD_CARD_CS   36

/* -------------------------------------------------------- RS-485 x 2 */
// RTS = DE and ~RE tied together: HIGH = transmit, LOW = receive
#define PIN_RS485_1_RX  5       // MAX485 U4, terminal J7
#define PIN_RS485_1_TX  6
#define PIN_RS485_1_RTS 7

#define PIN_RS485_2_RX  40      // MAX485 U10, terminal J18
#define PIN_RS485_2_TX  41
#define PIN_RS485_2_RTS 42

/* ------------------------------------------------------------ RS-232 */
#define PIN_RS232_TX 8          // MAX3232 U6, terminal J11
#define PIN_RS232_RX 9

/* ------------------------------------------------- A7672S LTE (MOD2) */
// Runs from +12 V on J19 only: on USB power alone the modem is dead.
// Needs a SIM card and the LTE antenna. Its STATUS pin is not routed.
// The names below are the MODEM's side: pass them to Serial1.begin() as
// (baud, config, rxPin = PIN_SIM_TX, txPin = PIN_SIM_RX).
#define PIN_GSM_PWR_KEY 21
#define PIN_SIM_RX      17      // modem RX  <- ESP32 TX
#define PIN_SIM_TX      18      // modem TX  -> ESP32 RX

/* ---------------------------------------------- free pins for add-ons */
// J20: 1 GND, 2 3V3, 3 IO39, 4 IO37, 5 IO35, 6 IO48, 7 IO47.
// IO35/37/39/47 carry 4.7k pull-ups and level shifters, so they idle HIGH.
#define PIN_EXT_LED  48         // J20 pin 6: the plain pin, for an external LED
#define PIN_EXT_ADC  3          // J26 pin 5: only free ADC / touch pin (keep JP5 open)
