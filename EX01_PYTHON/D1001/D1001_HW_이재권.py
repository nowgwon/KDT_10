import os
## -----------------------------------------
## 주식 변동 게임 
## - 원금 재설정
## - 랜덤으로 숫자 출력 후 1에 가까울 수록 악재 10에 가까울수록 호재 이벤트 출력 (호재 악재)
## - 투자금 받기 (원금에서 + 10000원 )
## - 현재 금액 
## - 터미널을 통한 메뉴 출력 & 사용자 선택
## - 사용자의 종료 입력 전까지 반복
## -----------------------------------------
## 전역변수 선언 
##--------------------------------------
FILE_NAME='./stock_history.txt'
##--------------------------------------------
## 사용자 정의 함수들
## -----------------------------------------
## 함수기능 : 메인메뉴 출력 기능 
## 함수이름 : printMenu
## 매개변수 : 없음
## 결과반환 : 없음
##------------------------------------------------
def printMenu():
    print(f'{"선택":~^10}')
    print(f'{"1. 초기 투자금 재설정":<12}')
    print(f'{"2. 이벤트 출력":<12}')
    print(f'{"3. 투자금 받기":<12}')
    print(f'{"4. 현재 금액":<12}')
    print(f'{"X. 종  료":<14}')
    print(f'{"":~^12}')

## -----------------------------------------
## 함수기능 : 연산에 사용 될 데이터 2개 입력 받기 기능
## 함수이름 : inputData
## 매개변수 : 없음
## 결과반환 : 입력 받은 2개 데이터 
##------------------------------------------------
def inputData():
    try:
        fm=int(input("초기 투자금을 입력하시오 (예: 100000): "))
        return fm
    except:
        print("ERROR")
        return 0
## -----------------------------------------
## 함수기능 : 사용자 입력에 따라 주식 이벤트를 발생시켜 현재 자금을 변경하고 결과를 출력하는 기능
## 함수이름 : incounter
## 매개변수 : 없음
## 결과반환 : 없음
##------------------------------------------------
def incounter():
    global fm
    try:
        game=input("a b c d e 중 마음에 드는 것을 입력하십시오.")
        if game=='b':
            fm*=0.70
            print(f'("[특보] 핵심 기술 결함 발견! 투자자들의 패닉셀이 이어집니다.", -30%) {fm}원')
        elif game=='a':
            fm*=0.93
            print(f'("시장 기대치에 미치지 못하는 아쉬운 실적 발표.", -0.07%) {fm}원')
        elif game=='e':
            fm*=1.01
            print(f'("특별한 소식 없이 주가가 횡보하며 숨을 고르고 있습니다."0.01%) {fm}원')
        elif game=='d':
            fm*=1.10
            print(f'("예상치를 뛰어넘는 어닝 서프라이즈! 주가가 강하게 반응합니다."10%) {fm}원')
        elif game=='c':
            fm*=1.30
            print(f'("[속보] 글로벌 기업으로부터 인수 합병(M&A) 제안!"30%) {fm}원')
    except:
        print("ERROR")



## -----------------------------------------
## 함수기능 : 연산 결과 저장 함수 
## 함수이름 : saveHistory
## 매개변수 : filename - 경로포함한 파일명 [기] ./stock_history.txt
##           data     - 파일에 저장할 데이터
## 결과반환 : 파일에 쓴 문자 개수 반환 
##------------------------------------------------
def saveHistory(data, filename=FILE_NAME):
    with open(filename, mode='a', encoding='utf-8')as F:
        F.write(data+'\n')

## -----------------------------------------
## 함수기능 : 연산 결과 출력 함수 
## 함수이름 : printHistory
## 매개변수 : filename - 경로포함한 파일명 [기] ./stock_history.txt
## 결과반환 : 화면 출력으로 반환 없음 
##------------------------------------------------
def printHistory(filename=FILE_NAME):
    with open(filename, mode='r', encoding='utf-8')as F:
        lines = F.readlines()
    print(f'{"현재 게임 기록":<12}')
    for line in lines:
        print(line.strip('\n') )
    
## ------------------------------------------------
## 프로그램 구동 부분 
## ------------------------------------------------
print("주식 게임 프로그램 시작")
if os.path.exists(FILE_NAME):
    os.remove(FILE_NAME)
fm=inputData()
saveHistory(f'초기 자금 : {fm}원')
while True:
    # 메뉴 출력
    printMenu()
    cmd = input("선택 : ")

    # 종료 체크 및 처리
    if cmd in ['X', 'x']: 
         break
    elif cmd== '1':
        fm = inputData()
        print("초기 투자금 재설정 완료")
        saveHistory(f"자금 재설정: {int(fm):,}원")
    elif cmd== '2':
        incounter()
    elif cmd== '3':
        investment = fm * 0.1
        fm += investment
        print(f"투자가 완료되었습니다. 현재 금액: {int(fm):,}원")
        saveHistory(f"추가 투자: {int(investment):+,}원")
    elif cmd== '4':
        printHistory()
        print(f'현재 자본 : {int(fm):,}원')
    else:
        print("존재하지 않는 항목입니다.")

print("주식 게임 프로그램 종료")
import os
## -----------------------------------------
## 주식 변동 게임 
## - 원금 재설정
## - 랜덤으로 숫자 출력 후 1에 가까울 수록 악재 10에 가까울수록 호재 이벤트 출력 (호재 악재)
## - 투자금 받기 (원금에서 + 10000원 )
## - 현재 금액 
## - 터미널을 통한 메뉴 출력 & 사용자 선택
## - 사용자의 종료 입력 전까지 반복
## -----------------------------------------
## 전역변수 선언 
##--------------------------------------
FILE_NAME='./stock_history.txt'
##--------------------------------------------
## 사용자 정의 함수들
## -----------------------------------------
## 함수기능 : 메인메뉴 출력 기능 
## 함수이름 : printMenu
## 매개변수 : 없음
## 결과반환 : 없음
##------------------------------------------------
def printMenu():
    print(f'{"선택":~^10}')
    print(f'{"1. 초기 투자금 재설정":<12}')
    print(f'{"2. 이벤트 출력":<12}')
    print(f'{"3. 투자금 받기":<12}')
    print(f'{"4. 현재 금액":<12}')
    print(f'{"X. 종  료":<14}')
    print(f'{"":~^12}')

## -----------------------------------------
## 함수기능 : 연산에 사용 될 데이터 2개 입력 받기 기능
## 함수이름 : inputData
## 매개변수 : 없음
## 결과반환 : 입력 받은 2개 데이터 
##------------------------------------------------
def inputData():
    try:
        fm=int(input("초기 투자금을 입력하시오 (예: 100000): "))
        return fm
    except:
        print("ERROR")
        return 0
## -----------------------------------------
## 함수기능 : 덧셈 결과 출력하는 함수
## 함수이름 : incounter
## 매개변수 : 
## 결과반환 : 없음
##------------------------------------------------
def incounter():
    global fm
    try:
        game=input("a b c d e 중 마음에 드는 것을 입력하십시오.")
        if game=='b':
            fm*=0.70
            print(f'("[특보] 핵심 기술 결함 발견! 투자자들의 패닉셀이 이어집니다.", -30%) {fm}원')
        elif game=='a':
            fm*=0.93
            print(f'("시장 기대치에 미치지 못하는 아쉬운 실적 발표.", -0.07%) {fm}원')
        elif game=='e':
            fm*=1.01
            print(f'("특별한 소식 없이 주가가 횡보하며 숨을 고르고 있습니다."0.01%) {fm}원')
        elif game=='d':
            fm*=1.10
            print(f'("예상치를 뛰어넘는 어닝 서프라이즈! 주가가 강하게 반응합니다."10%) {fm}원')
        elif game=='c':
            fm*=1.30
            print(f'("[속보] 글로벌 기업으로부터 인수 합병(M&A) 제안!"30%) {fm}원')
    except:
        print("ERROR")



## -----------------------------------------
## 함수기능 : 연산 결과 저장 함수 
## 함수이름 : saveHistory
## 매개변수 : filename - 경로포함한 파일명 [기] ./stock_history.txt
##           data     - 파일에 저장할 데이터
## 결과반환 : 파일에 쓴 문자 개수 반환 
##------------------------------------------------
def saveHistory(data, filename=FILE_NAME):
    with open(filename, mode='a', encoding='utf-8')as F:
        F.write(data+'\n')

## -----------------------------------------
## 함수기능 : 연산 결과 출력 함수 
## 함수이름 : printHistory
## 매개변수 : filename - 경로포함한 파일명 [기] ./stock_history.txt
## 결과반환 : 화면 출력으로 반환 없음 
##------------------------------------------------
def printHistory(filename=FILE_NAME):
    with open(filename, mode='r', encoding='utf-8')as F:
        lines = F.readlines()
    print(f'{"현재 게임 기록":<12}')
    for line in lines:
        print(line.strip('\n') )
    
## ------------------------------------------------
## 프로그램 구동 부분 
## ------------------------------------------------
print("주식 게임 프로그램 시작")
if os.path.exists(FILE_NAME):
    os.remove(FILE_NAME)
fm=inputData()
saveHistory(f'초기 자금 : {fm}원')
while True:
    # 메뉴 출력
    printMenu()
    cmd = input("선택 :").strip()

    # 종료 체크 및 처리
    if cmd in ['X', 'x']: break
    elif cmd== '1':
        fm = inputData()
        print("초기 투자금 재설정 완료")
        saveHistory(f"자금 재설정: {int(fm):,}원")
    elif cmd== '2':
        incounter()
    elif cmd== '3':
        investment = fm * 0.1
        fm += investment
        print(f"투자가 완료되었습니다. 현재 금액: {int(fm):,}원")
        saveHistory(f"추가 투자: {int(investment):+,}원")
    elif cmd== '4':
        printHistory()
        print(f'현재 자본 : {int(fm):,}원')
    else:
        print("존재하지 않는 항목입니다.")

print("주식 게임 프로그램 종료")


