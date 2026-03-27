## ------------------------------------------------
## Python GUI programing - tkinter
##
## ** Label Widet : 텍스트, 이미지 출력 UI요소
## ------------------------------------------------
##  모듈 로딩
## ------------------------------------------------
from tkinter import *

##- 윈도우 창 생성
mainWin=Tk()
##- 윈도우 설정
##- 타이틀 명
mainWin.title("MY APP") 
##- 윈도우 크기 설정,
mainWin.geometry("500x700+100+100") 
##- 크기 조절 여부, 상하, 좌우
mainWin.resizable(True, True) 

## ------------------------------------------------
##  윈도우에 배치될 UI요소들 - Text Lable 요소
## ------------------------------------------------
## 인스턴스 생성
msgLB1=Label(text="L TEST",
            background="yellow",
            foreground='red',
            padx=100,
            pady=100)

msgLB2=Label(text="R TEST",
            background="yellow",
            foreground='red',
            padx=100,
            pady=100)

## UI 인스턴스 윈도우에 배치
msgLB1.pack(side='left')
msgLB2.pack(side='right')
## ------------------------------------------------
##  윈도우에서 발생하는 사용자 이벤트 수신 
## ------------------------------------------------
## 종료 전까지 동작

mainWin.mainloop()