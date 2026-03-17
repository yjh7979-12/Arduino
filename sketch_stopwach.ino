//아두이노 프로잭트 북 NO.19
int red = 2;
int green = 3;
int btn = 4;

void setup(){
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(btn, INPUT_PULLUP);
}

void loop(){
  if (digitalRead(btn) == LOW){
    digitalWrite(red, HIGH);
    digitalWrite(green, LOW);
    delay(5000);

    digitalWrite(red, LOW);
    digitalWrite(green, HIGH);
    delay(5000);
  }
}