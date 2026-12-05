#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);
int result =0;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
    Serial.setDebugOutput(true);  // route log_x() output to Serial

   result = myFunction(2, 3);

}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("Hello");
  log_e("world");
  log_w("AID-IOT");
  delay(1000);
  log_d("value of sum = %d",result);
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}