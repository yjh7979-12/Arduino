//프로잭트 12
const int trigPin = 9, echoPin = 10;
int leds[5] = {2, 3, 4, 5, 6};

void setup(){
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  for(int i = 0;i < 5;i++){
    pinMode(leds[i], OUTPUT);
  }
}

void loop(){
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long d = pulseIn(echoPin, HIGH) * 0.034 / 2;

  int level = constrain(map(d, 100, 10, 0, 5), 0, 5);

  for(int i = 0;i < 5;i++){
    digitalWrite(leds[i], i < level);
  }
  delay(200);
}