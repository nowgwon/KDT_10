// =========================================
// PWM 제어
// - 출력핀의 HIGH/LOW 출력 값을 조절하여 파형 생성
// - analogWrite(핀번호, 값) : 값(0~255)에 따른
//                             듀티사이클 생성
// =========================================

#define SERVO 6  // PWM 기능 핀 지정

#define SERIAL_SPEED 9600

void setup() {
  // put your setup code here, to run once:
  pinMode(SERVO, OUTPUT);
  digitalWrite(SERVO, LOW);

  Serial.begin(SERIAL_SPEED);
}

// ========================================
// Embedded System의 주 기능 코드 부분
// ========================================
void loop() {
  // put your main code here, to run repeatedly:
  moving(SERVO, 1000);
  delay(1000);

  moving(SERVO, 1500);
  delay(1000);

  moving(SERVO, 2000);
  delay(1000);

  for (int us = 1000; us<=2000; us+=100)
    moving(SERVO, us);
    delay(300);
}

void ledUpDown(int pin, unsigned long ms){
  // LED 밝기 조절
  for (int value = 0 ; value<=255; value+=15)
  {
    analogWrite(pin, value);
    delay(1000);
  }
    for (int value = 255 ; value>=0; value-=15)
  {
    analogWrite(pin, value);
    delay(1000);
  }
}

void moving(int pin, unsigned long pulse_us)
{

  Serial.println(String(pulse_us)+"ms");

    for (int cnt = 0 ; cnt<=255; cnt+=15)
  {
    analogWrite(pin, HIGH);
    delayMicroseconds(pulse_us);

    analogWrite(pin, LOW);
    delayMicroseconds(20000 - pulse_us);
  }
 
  
}