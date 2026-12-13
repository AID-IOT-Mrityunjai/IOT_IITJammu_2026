/* Basic Multi Threading Arduino Example
   This example code is in the Public Domain (or CC0 licensed, at your option.)
   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
// Please read file README.md in the folder containing this example.
//
// Board: IIOT LITE V4
//   On board : WS2812B RGB LED D3 on IO38 (blinked by TaskBlink)
//   EXTRA COMPONENT NEEDED for TaskAnalogRead: a 10k potentiometer.
//     Ends to 3V3 (J20 pin 2) and GND (J20 pin 1), wiper to IO3 (J26 pin 5),
//     the only free ADC pin; keep JP5 open. Never use 5 V: the ESP32-S3
//     pins take 3.3 V at most. Without the pot IO3 floats and the readings
//     are noise, but both tasks still run.
#include <Arduino.h>
#if CONFIG_FREERTOS_UNICORE
#define TASK_RUNNING_CORE 0
#else
#define TASK_RUNNING_CORE 1
#endif

// IO3 = J26 pin 5 (ADC1_CH2). A0 would be IO1, the board's I2C SDA line.
#define ANALOG_INPUT_PIN 3

// The IIOT V4 has no plain LED: blink the on-board WS2812B instead.
// (LED_BUILTIN of the DevKitC-1 variant is an RGB LED on IO48, which is not
// fitted here, and IO13 is the W5500's INT line.)
#define PIN_WS2812 38

// Define two tasks for Blink & AnalogRead.
void TaskBlink(void *pvParameters);
void TaskAnalogRead(void *pvParameters);
TaskHandle_t analog_read_task_handle;  // You can (don't have to) use this to be able to manipulate a task from somewhere else.

// The setup function runs once when you press reset or power on the board.
void setup() {
    // Initialize serial communication at 115200 bits per second:
    Serial.begin(115200);
    // Set up two tasks to run independently.
    uint32_t blink_delay = 1000;  // Delay between changing state on LED pin
    xTaskCreate(
        TaskBlink, "Task Blink"  // A name just for humans
        ,
        2048  // The stack size can be checked by calling `uxHighWaterMark = uxTaskGetStackHighWaterMark(NULL);`
        ,
        (void *)&blink_delay  // Task parameter which can modify the task behavior. This must be passed as pointer to void.
        ,
        1  // Priority
        ,
        NULL  // Task handle is not used here - simply pass NULL
    );

    // This variant of task creation can also specify on which core it will be run (only relevant for multi-core ESPs)
    xTaskCreatePinnedToCore(
        TaskAnalogRead, "Analog Read", 2048  // Stack size
        ,
        NULL  // When no parameter is used, simply pass NULL
        ,
        5  // Priority
        ,
        &analog_read_task_handle  // With task handle we will be able to manipulate with this task.
        ,
        0 // Core on which the task will run
    );

    log_v("Basic Multi Threading Arduino Example\n");
    // Now the task scheduler, which takes over control of scheduling individual tasks, is automatically started.
    log_d("Loop Core ID = %d",xPortGetCoreID());
    
}

void loop() {

    if (analog_read_task_handle != NULL) {  // Make sure that the task actually exists
         delay(1000);
        vTaskDelete(analog_read_task_handle);  // Delete task
        log_d("TaskAnalogRead Deleted");

        analog_read_task_handle = NULL;  // prevent calling vTaskDelete on non-existing task
    }
}

/*--------------------------------------------------*/
/*---------------------- Tasks ---------------------*/
/*--------------------------------------------------*/

void TaskBlink(void *pvParameters) {  // This is a task.
    uint32_t blink_delay = *((uint32_t *)pvParameters);

    /*
    Blink
    Turns on an LED on for one second, then off for one second, repeatedly.

    If you want to know what pin the on-board LED is connected to on your ESP32 model, check
    the Technical Specs of your board.
  */

    // neopixelWrite() drives the WS2812B through the RMT peripheral:
    // no pinMode() needed.
    log_v("TaskBlink created");
    log_w("TaskBlink Core ID = %d",xPortGetCoreID());

    for (;;) {                            // A Task shall never return or exit.
        neopixelWrite(PIN_WS2812, 0, 0, 20);  // LED on, dim blue (R, G, B)
        // arduino-esp32 has FreeRTOS configured to have a tick-rate of 1000Hz and portTICK_PERIOD_MS
        // refers to how many milliseconds the period between each ticks is, ie. 1ms.
        delay(blink_delay);
        neopixelWrite(PIN_WS2812, 0, 0, 0);  // LED off
        delay(blink_delay);
    }
    // vTaskDelete(NULL);
}

void TaskAnalogRead(void *pvParameters) {  // This is a task.
    (void)pvParameters;
    log_d("TaskAnalogRead created");
    // Check if the given analog pin is usable - if not - delete this task
    if (digitalPinToAnalogChannel(ANALOG_INPUT_PIN) == -1) {
        log_w("TaskAnalogRead cannot work because the given pin %d cannot be used for ADC - the task will delete itself.\n", ANALOG_INPUT_PIN);
        analog_read_task_handle = NULL;  // Prevent calling vTaskDelete on non-existing task
        vTaskDelete(NULL);               // Delete this task
    }

    /*
    AnalogReadSerial
    Reads an analog input on IO3, prints the result to the serial monitor.
    Graphical representation is available using serial plotter (Tools > Serial Plotter menu)
    EXTRA COMPONENT: attach the center pin of a potentiometer to IO3 (J26 pin 5),
    and the outside pins to 3V3 (J20 pin 2) and GND (J20 pin 1). Not 5 V.

    This example code is in the public domain.
  */
    log_d("TaskAnalogRead Core ID %d",xPortGetCoreID());
    for (;;) {
        // read the input on analog pin:
        int sensorValue = analogRead(ANALOG_INPUT_PIN);
        // print out the value you read:
        log_i("%d",sensorValue);
        delay(100);  // 100ms delay
    }
}