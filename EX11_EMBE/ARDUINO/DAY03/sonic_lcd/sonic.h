#ifndef __sonic__h
#define __sonic__h

#include <Arduino.h> // Master header file

//초기화 함수
void soincinit(int trigPin, int echo_pin);

// 거리 반환 함수
unsigned long getDistance(int trigPin, int echo_pin);

#endif