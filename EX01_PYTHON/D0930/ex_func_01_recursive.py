## ---------------------------------------
## 재귀함수(Recursive Function)
## - 함수 내에서 자기자신을 호출하는 함수
## - 알고리즘 구현에 많이 사용됨
## - 대표적인 예 : 피보나찌수열, 팩토리얼 
## ---------------------------------------
## 함수기능 : 팩토리얼 결과 반환 함수
## 함수이름 : nomalFactorial
## 매개변수 : num    - int 정수
## 결과반환 : 팩토리얼 결과 반환
## ---------------------------------------
def nomalFactorial(num):
    total = 1 
    for n in range(num,0,-1):
        total=total*n

    print(f'{num}!={total}')
    return total

## 함수사용
## --------------------------------
nomalFactorial(5)

## 함수기능 : 재기호출기반의 팩토리얼 결과 반환 함수
## 함수이름 : recFactorial
## 매개변수 : num    - int 정수
## 결과반환 : 팩토리얼 결과 반환
## ---------------------------------------
def recFactorial(num):
    ## 종료조건
    if num == 1: return 1
    ## 재귀호출
    return num * recFactorial(num-1)
## 5*4
## 4*3
## 3*2
## 2*1
## 1 <= if num==1: return 1
print(recFactorial(5))