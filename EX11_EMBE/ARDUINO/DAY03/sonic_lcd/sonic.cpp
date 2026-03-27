#include "sonic.h"

//초기화 함수
void soincinit(int TRIG_PIN, int ECHO_PIN)
{ 
  pinMode(TRIG_PIN, OUTPUT); 
  pinMode(ECHO_PIN, INPUT); 
}
// 거리 반환 함수
unsigned long getDistance(int TRIG_PIN, int ECHO_PIN)
{
long duration, distance;
//-(1) TRIG_PIN : 초음파 송신 시작 신호 생성 
digitalWrite(TRIG_PIN, LOW);
delayMicroseconds(5);
digitalWrite(TRIG_PIN, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG_PIN, LOW);
//-(2) ECHO_PIN : 입력 신호 읽기 => HIGH 신호만 시간 측정 
//                microsecond 단위
duration = pulseIn(ECHO_PIN, HIGH, 24000); 

  if (duration == 0) {
    return 0; // 측정 실패시 0 반환
  }

  distance = duration / 58;
return distance;
}
