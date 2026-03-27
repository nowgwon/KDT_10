# ----------------------------------
# 35.5 연습문제: 날짜 클래스 만들기
#--------------------------------------
class Date:
    @staticmethod
    def is_date_vaild(date_string):
        y, m, d = map(int,date_string.split('-'))
        return m <= 12 and d <=31
                                                                
 
if Date.is_date_valid('2000-10-31'):
    print('올바른 날짜 형식입니다.')
else:
    print('잘못된 날짜 형식입니다.')


## ---------------------------------------------------------------------------
## 35.6 심사문제: 시간 클래스 만들기
## ---------------------------------------------------------------------------
class Time:
    def __init__(self, hour_, minute_, second_):
        self.hour = hour_
        self.minute = minute_
        self.second = second_

    @classmethod
    def is_time_valid(cls,msg):
        try:
            
            cls.hour, cls.minute, cls.second = map(int,msg.split(':'))
            return cls.hour<=24 and cls.minute<=59 and cls.second<=60

        except ValueError:
            return False
    
    @classmethod
    def from_string(cls,msg):
        hour, minute, second = map(int,msg.split(':'))
        return cls(hour, minute, second)

time_string = input()

if Time.is_time_valid(time_string):
    t = Time.from_string(time_string)
    print(t.hour, t.minute, t.second)
else:
    print('잘못된 시간 형식입니다.')

## ---------------------------------------------------------------------------
## 36.8 연습문제: 리스트에 기능 추가하기
## ---------------------------------------------------------------------------
class AdvancedList:
    def replace(self, before, after):
        while before in self:
            self[self.index(before)] = after
                         
 
x = AdvancedList([1, 2, 3, 1, 2, 3, 1, 2, 3])
x.replace(1, 100)
print(x)

## ---------------------------------------------------------------------------
## 36.9 심사문제: 다중 상속 사용하기
## ---------------------------------------------------------------------------
class Animal:
    def eat(self):
        print('먹다')

class Wing:
    def flap(self):
        print('파닥거리다')

class Bird(Animal, Wing):
    def fly(self):
        print('날다')

b = Bird()
b.eat()
b.flap()
b.fly()
print(issubclass(Bird,Animal))
print(issubclass(Bird,Wing))

# ----------------------------------
# 37.2 연습문제: 사각형의 넓이 구하기
#--------------------------------------
class Rectangle:
    def __init__(self, x1, y1, x2, y2):
        self.x1 = x1
        self.y1 = y1
        self.x2 = x2
        self.y2 = y2
 
rect = Rectangle(x1=20, y1=20, x2=40, y2=30)
 
w=abs(rect.x2-rect.x1)
h=abs(rect.y2-rect.y1)                          
area= w*h                              
print(area)

## ---------------------------------------------------------------------------
## 37.3 심사문제: 두 점 사이의 거리 구하기
## ---------------------------------------------------------------------------
from math import *

class Point2D:
    def __init__(self,x=0,y=0):
        self.x=x
        self.y=y

length = 0.0
p = [Point2D(),Point2D(),Point2D(),Point2D()]
p[0].x, p[0].y, p[1].x, p[1].y, p[2].x, p[2].y, p[3].x, p[3].y = map(int,input().split())
###
for i in range(len(p)-1):
    dx = p[i+1].x - p[i].x
    dy = p[i+1].y - p[i].y
    length += hypot(dx, dy)
###
print(length)
