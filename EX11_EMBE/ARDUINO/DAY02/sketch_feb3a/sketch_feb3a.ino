#define SERIAL_BPS 9600
/******************************************
  Serial 통신 이해하기
  - 2개 핀(RX : 수신핀, TX : 송신핀)으로 통신 진행 
  - MCU에 따라 Serial 통신 핀 개수와 번호 다름! 
  - [실습] 보내기 받기 
*******************************************/

// 통신 관련 상수 선언


// 전역변수 및 인스턴스

// --------------------------------------
// MCU에게 사용하는 판 정보 전달
// 전원 ON했을 때 1번만 실행 
// -----------------------------------
void setup() {
    // put your setup code here, to run once:
  Serial.begin(SERIAL_BPS);
  
  // 핀 동작모드 초기화 
  String greeting = "HELLO, Arduino";
  Serial.println("메시지 : " + greeting);

}

// --------------------------------------------
// 초음파 거리 측정 기능 구현
// --------------------------------------------
//- 시간, 거리 저장 변수 선언
void loop() {
  int SensorValue = 450;
  // 문자열 생성 : String(데이터) 형변환
  String result = "Sensor Data : " + String(SensorValue);
  Serial.println(result);

  //문자열 함수들
  // => 문자열 길이 확인 length()
  Serial.print("result.length() : ");
  Serial.println(result.length());

  // 찾을 문자/문자열 인덱스 반환, 없으면 -1
  // IndexOf(): 처음부분부터 찾기
  // lastIndexOf() : 끝부분부터 찾기
  Serial.print("result.indexOf(\"Data\") : ");
  Serial.println(result.indexOf("Data"));

  Serial.print("result.indexOf('S') : ");
  Serial.println(result.indexOf('S'));

  Serial.print("result.indexOf('E') : ");
  Serial.println(result.indexOf('E'));  

  //-> 문자열 숫자 ===> 숫자 정수, 실수로 변환
  // toInt()
  // toFloat(), toDouble() : only 6-7 decimal digits
  String.print("year.toint() : ");
  Serial.println(year.toInt());

   String.print("avg.toDouble() : ");
  Serial.println(avg.toFloat());

   String.print("avg.toDouble()) : ");
  Serial.println(avg.toFloat());
delay(1000);
}

// ------------------------------------------------
// 시리얼 데이터 수신시 자동 실행 함수 : Callback 함수
// 함수명 오타 시 동작 안함! 오타 시 에러 안남!
// ------------------------------------------------
// void serialEvent(){
//     gValue = (int)Serial.read();
//     Serial.print("Receive Data:");
//     Serial.println(gValue);                              .
// }