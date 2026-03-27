## --------------------------------------------------------------------------------------------------------
## [복습, 클래스와 객체 활용]
## - 학생, 의사 클래스 정의
## - 객체 연산 가능하도록 구현 => 연산자는 마음대로
## --------------------------------------------------------------------------------------------------------
## 클래스 기능 : 학생 데이터 표현
## 클래스 이름 : 
## 속성/특징   : 
## 기능/역할   :
## ----------------------
class stu:
    def __init__(self, name, gpa, age, major):
        self.name=name
        self.gpa=gpa
        self.age=age
        self.major=major

    def __add__(self, other):
        print("__add__()")
        return self.age + other.age

LEE = stu("이재권", 'A', 25, '전자공학과')
KIM = stu("김고은", 'A+', 23, '패션디자인과')

print('나이 합 :' , LEE+KIM)

class doc:
   def __init__(self, exp, age ,major):
       self.exp=exp
       self.age=age
       self.major=major
