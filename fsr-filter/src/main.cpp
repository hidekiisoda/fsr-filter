/*
  FSR reading with filter by Dr. Hideki Isoda
*/

#include <Arduino.h>

const int pin = A0;

float filtered = 0.0f;
const float alpha = 0.05f;

int readAveraged(int n = 8)
{
  long sum = 0;
  for (int i = 0; i < n; i++)
  {
    sum += analogRead(pin);
    delayMicroseconds(200);
  }
  return sum / n;
}

void setup()
{
  Serial.begin(115200);
  filtered = readAveraged();
}

void loop()
{
  int raw = readAveraged(8);

  filtered += alpha * (raw - filtered);

  Serial.print(">");
  Serial.print("var1: ");
  Serial.print(raw);
  Serial.print(", ");
  Serial.print("var2: ");
  Serial.println(filtered, 1);

  delay(5);
}
