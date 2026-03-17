#include "Arduino_CapacitiveTouch.h"

CapacitiveTouch capSensor = CapacitiveTouch(1);
int potPin = A0;
int piezoPin = 8;

void setup() {
Serial.begin(9600);
capSensor.begin();
pinMode(piezoPin, OUTPUT);
}

void loop() {
int capValue = capSensor.read();
int potValue = analogRead(potPin);

int mappedValue = map(capValue, 5000, 20000, 0, 2000);

if(capValue > 5200){
  tone(piezoPin, mappedValue, potValue);
}

Serial.println(capValue);
delay(100);
}
