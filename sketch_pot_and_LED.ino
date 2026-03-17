#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// LCD 설정: 주소 0x27, 16칸 2줄 (안 나오면 0x3F로 수정)
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gateServo;

// 핀 설정
const int trigPin = 2;   // 초음파 센서 Trig
const int echoPin = 3;   // 초음파 센서 Echo
const int btnPin = 4;    // 검정색 푸시 버튼
const int greenLed = 5;  // 초록색 LED
const int redLed = 6;    // 빨간색 LED
const int buzzerPin = 8; // 수동 부저
const int servoPin = 9;  // 서보 모터 (차단기)

bool carWaiting = false;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(btnPin, INPUT_PULLUP);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  gateServo.attach(servoPin);
  gateServo.write(0); // 차단기 초기 위치 (닫힘)

  lcd.init();
  lcd.backlight();
  showStandby();
}

void loop() {
  long distance = getDistance();

  // 1. 자동차 감지 (10cm 이내)
  if (distance > 0 && distance < 10) {
    if (!carWaiting) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("CAR DETECTED!");
      lcd.setCursor(0, 1);
      lcd.print("PRESS BUTTON");
      carWaiting = true;
    }

    // 2. 버튼 클릭 시 (정상 결제)
    if (digitalRead(btnPin) == LOW) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("PAID: 1000 WON");
      lcd.setCursor(0, 1);
      lcd.print("THANK YOU");

      digitalWrite(greenLed, HIGH);
      
      // 딩! 동! 효과음
      tone(buzzerPin, 523, 300); // 도
      delay(350);
      tone(buzzerPin, 659, 300); // 미
      
      gateServo.write(90); // 차단기 열기
      delay(3000);         // 3초 대기
      
      gateServo.write(0);  // 차단기 닫기
      digitalWrite(greenLed, LOW);
      carWaiting = false;
      showStandby();
    }
  } 
  
  // 3. 무단 통과 감지 (감지 후 버튼 안 누르고 차가 멀어짐)
  else if (carWaiting && distance >= 15) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WARNING!");
    lcd.setCursor(0, 1);
    lcd.print("ILLEGAL PASS");
    
    digitalWrite(redLed, HIGH);
    tone(buzzerPin, 1000); // 삐~ (경고음)
    delay(3000);
    noTone(buzzerPin);
    
    digitalWrite(redLed, LOW);
    carWaiting = false;
    showStandby();
  }
}

// 초기 대기 화면 함수
void showStandby() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("TOLLGATE READY");
  lcd.setCursor(0, 1);
  lcd.print("WAITING FOR CAR");
}

// 초음파 거리 측정 함수
long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  return pulseIn(echoPin, HIGH) * 17 / 1000;
}
