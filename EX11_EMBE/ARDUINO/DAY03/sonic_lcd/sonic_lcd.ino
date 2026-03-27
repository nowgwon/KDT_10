#include "DFRobot_RGBLCD1602.h"
#include "sonic.h"

#define LCD_ADDR 0x2D
#define LCD_COLS 16
#define LCD_ROWS 2 
#define TRIG_PIN 8
#define ECHO_PIN 9

DFRobot_RGBLCD1602 glcd(LCD_ADDR, 16, 2);

void setup() {
  glcd.init();
  soincinit(TRIG_PIN, ECHO_PIN);
  
  glcd.setRGB(0, 0, 0); 
  glcd.clear();
}

void loop() {
  unsigned long dist = getDistance(TRIG_PIN, ECHO_PIN);
  if (dist > 0 && dist < 10) {
    glcd.setRGB(255, 0, 0); 
  } 
  else {
    glcd.setRGB(0, 0, 0);
  }

  delay(100); 
}