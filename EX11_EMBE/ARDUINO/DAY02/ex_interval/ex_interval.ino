#define SERIAL_BPS 9600
#define LED_R A0
#define LED_G A1 
#define LED_Y A2 
// =================================
// 여러 개이 핀 센서 제어 시 일정 시간 간격 반복 수행
// 하는 경우 => delay() 사용 어려움!
// 직접 간격 설정 기능 구현 필요 
// =================================


// 전역변수 및 인스턴스
unsigned long preMillis_R = 0;
unsigned long preMillis_G = 0;
unsigned long preMillis_Y = 0;
const long INTERVAL_R = 700;
const long INTERVAL_G = 1000;
const long INTERVAL_Y = 3300;

int ledStat_R = LOW;
int ledStat_G = LOW;
int ledStat_Y = LOW;

// --------------------------------------
// MCU에게 사용하는 판 정보 전달
// 전원 ON했을 때 1번만 실행 
// -----------------------------------
void setup() {
    // put your setup code here, to run once:
  
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_Y, OUTPUT);
  Serial.begin(SERIAL_BPS);
  // 핀 동작모드 초기화 
  

}

void loop() {
  unsigned long curMillis = millis();

  if (curMillis - preMillis_R >= INTERVAL_R){
    // 현재 시간으로 업데이트
    preMillis_R = curMillis;
    
    ledStat_R = !ledStat_R;
    digitalWrite(LED_R, ledStat_R);
    Serial.println("LED STATE : " + String(digitalRead(LED_R) ) );
  }
  if (curMillis - preMillis_Y >= INTERVAL_Y){
    // 현재 시간으로 업데이트
    preMillis_Y = curMillis;
    
    ledStat_Y = !ledStat_Y;
    digitalWrite(LED_Y, ledStat_Y);
    Serial.println("LED STATE : " + String(digitalRead(LED_Y) ) );
  }

  if (curMillis - preMillis_G >= INTERVAL_G){
    // 현재 시간으로 업데이트
    preMillis_G = curMillis;
    
    ledStat_G = !ledStat_G;
    digitalWrite(LED_G, ledStat_G);
    Serial.println("LED STATE : " + String(digitalRead(LED_G) ) );
  }

}
