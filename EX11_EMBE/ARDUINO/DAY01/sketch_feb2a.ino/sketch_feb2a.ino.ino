#define LED_1 7
#define LED_2 A0

// 전역변수 및 인스턴스

// --------------------------------------
// MCU에게 사용하는 판 정보 전달
// 전원 ON했을 때 1번만 실행 
// -----------------------------------
void setup() {
  // put your setup code here, to run once:
    pinMode(LED_1, OUTPUT);
    pinMode(LED_2, OUTPUT);
}

// --------------------------------------------
// 센서 및 연결 핀 제어 함수
// 전원 OFF 전까지 무한 반복 실행
// --------------------------------------------

void loop() {
  // put your main code here, to run repeatedly:
  // - LED ON : 디지털 제어 => HIGH, LOW
  digitalWrite(LED_1, LOW); // MCU-LED+핀 연결
  digitalWrite(LED_2, LOW); // MCU-LED+핀 연결
  delay(1000);

  digitalWrite(LED_1, HIGH); // MCU-LED-핀 연결
  digitalWrite(LED_2, HIGH); // MCU-LED-핀 연결
  delay(1000);
  
}
