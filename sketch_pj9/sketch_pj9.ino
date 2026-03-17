const int switchPin = 2;
const int moterPin = 9;
int switchState = 0;
void setup(){
  pinMode(moterPin, OUTPUT);
  pinMode(switchPin, INPUT);
}
void loop(){
  switchState = digitalRead(switchPin);

  if (switchState == HIGH){
    digitalWrite(moterPin, HIGH);
  }
  else{
    digitalWrite(moterPin, LOW);
  }
}