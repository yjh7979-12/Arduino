//회로도
//서보모터- 빨강선-> 5V, 갈색 -> 접지, 주황-> D9
//빨강LED- 양극->D4, 음극-> 220Ω 저항 -> 접지
//초록LED- 양극->D5, 음극 -> 220Ω 저항 -> 접지
//부저- 양극 -> D8, 음극 -> 접지
//LCD - GND -> GND, VCC-> 5V, SDA-> A4, SCL -> A5
//초음파 센서- VCC -> 5V, GND-> GND, TRIG -> D12, ECHO-> D11
//스위지는 첨부파일
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// 핀 설정
const int TRIG_PIN = 12;
const int ECHO_PIN = 11;
const int SERVO_PIN = 9;
const int LED_G = 7;
const int LED_R = 6;
const int BUZZER = 8;

Servo myServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_R, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  
  myServo.attach(SERVO_PIN);
  myServo.write(0); // 초기 상태: 닫힘
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Gate Ready");
}

void loop() {
  long duration, distance;

  // 초음파 발사
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 거리 계산 (cm 단위)
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration * 0.034 / 2;

  // 감지 거리 설정 (10cm 이내에 차가 오면)
  if (distance > 0 && distance < 10) {
    openGate();
    delay(3000); // 3초간 열어둠
    closeGate();
  } else {
    digitalWrite(LED_R, HIGH);
    digitalWrite(LED_G, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Status: CLOSED  ");
  }
  delay(100); 
}

void openGate() {
  lcd.setCursor(0, 1);
  lcd.print("Status: OPENING ");
  digitalWrite(BUZZER, HIGH); // 경고음
  digitalWrite(LED_R, LOW);
  digitalWrite(LED_G, HIGH);
  
  myServo.write(90); // 90도 회전
  delay(500);
  digitalWrite(BUZZER, LOW);
}

void closeGate() {
  lcd.setCursor(0, 1);
  lcd.print("Status: CLOSING ");
  myServo.write(0);  // 다시 닫힘
  delay(500);
}
