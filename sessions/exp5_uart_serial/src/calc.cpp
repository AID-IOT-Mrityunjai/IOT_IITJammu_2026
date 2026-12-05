#include <Arduino.h>

// Turns text into a number; returns false if the text isn't a valid number
bool parseNumber(String s, double &out) {
  s.trim();
  if (s.length() == 0) return false;
  char *end;
  out = strtod(s.c_str(), &end);
  return *end == '\0';  // the whole text must have been used
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}  // wait for USB serial to connect
  Serial.println("Serial Calculator");
  Serial.println("Type: a op b   e.g. 12.5 * 4   (ops: + - * /)");
}

void loop() {
  if (!Serial.available()) return;

  String line = Serial.readStringUntil('\n');
  line.trim();  // removes \r and spaces
  if (line.length() == 0) return;

  // Find the operator; start at index 1 so a leading '-' is read as a sign
  int opPos = -1;
  for (int i = 1; i < (int)line.length(); i++) {
    if (strchr("+-*/", line[i])) { opPos = i; break; }
  }

  double a, b;
  if (opPos < 0 ||
      !parseNumber(line.substring(0, opPos), a) ||
      !parseNumber(line.substring(opPos + 1), b)) {
    Serial.println("Error: use format  a op b");
    return;
  }

  char op = line[opPos];
  double result = 0;
  switch (op) {
    case '+': result = a + b; break;
    case '-': result = a - b; break;
    case '*': result = a * b; break;
    case '/':
      if (b == 0) { Serial.println("Error: divide by zero"); return; }
      result = a / b;
      break;
  }

  Serial.print(line);
  Serial.print(" = ");
  Serial.println(result, 4);  // 4 decimal places
}