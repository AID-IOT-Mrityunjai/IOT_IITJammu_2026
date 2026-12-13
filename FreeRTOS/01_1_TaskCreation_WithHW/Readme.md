# 01_1 · Task creation with hardware (IIOT LITE V4)

Two FreeRTOS tasks at different priorities. `TaskBlink` blinks the on-board
WS2812B RGB LED (D3, IO38). `TaskAnalogRead` reads IO3 every 100 ms, and
`loop()` deletes it after one second.

| Part | Where | |
|---|---|---|
| WS2812B D3 | IO38 | on board |
| 10 kΩ potentiometer | wiper to IO3 (J26 pin 5), ends to 3V3 (J20 pin 2) and GND (J20 pin 1) | **EXTRA COMPONENT NEEDED** |

Keep JP5 open: it ties IO3 to J9 and a 10 kΩ pull-up. Never wire the pot to
5 V: the ESP32-S3 pins take 3.3 V at most. Without the pot IO3 floats, so the
readings are noise, but both tasks still run.

## Monitor output with two priority settings

```
Blink Led - Priority 2
Analog - Priority 1
Loop Task - priority 1
Basic Multi Threading Arduino Example<\n>
TaskBlink created<\r><\n>
TaskAnalogRead created<\r><\n>
0<\r><\n>
0<\r><\n>
0<\r><\n>
TaskAnalogRead Deleted



Blink Led - Priority 1
Analog - Priority 5
Loop Task - priority 1
TaskAnalogRead created
TaskBlink created
12
Basic Multi Threading Arduino Example
0
0
0
TaskAnalogRead Deleted
```
