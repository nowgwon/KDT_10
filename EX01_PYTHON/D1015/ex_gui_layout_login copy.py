## ====================================================================
##              Python GUI Programming - TKinter 
## ====================================================================
## ====================================================================
## login 화면 구성
## - 사용 widget
##  * Label   - 타이틀/아이디/비밀번호 3개 
##  * Entry   - 아이디/비밀번호 2개
##  * Button  - 확인/취소 2개
## - 배치 layout
##   * 표 형식의 grid
## --------------------------------------------------------------------
## 모듈 로딩 
## --------------------------------------------------------------------
from tkinter import *
import tkinter
## --------------------------------------------------------------------
##- 윈도우 관련 
## --------------------------------------------------------------------
##- 윈도우 창 인스턴스 생성
mainWin=tkinter.Tk()
##- 윈도우 설정
##- 타이틀 명
mainWin.title("MY APP") 
##- 윈도우 크기 설정,
mainWin.geometry("400x200+100+100") 
##- 크기 조절 여부, 상하, 좌우
mainWin.resizable(True, True) 

## --------------------------------------------------------------------
##- 윈도우에 배치될 UI요소들 - Button 요소
## --------------------------------------------------------------------

msgLB1=Label(text="L TEST",
            background="yellow",
            foreground='red',
            padx=100,
            pady=100)

msgLB2=Label(text="R TEST",
            
            foreground='black',
            padx=100,
            pady=100)

okBTN1=Button(  mainWin,
                text="DON'T PUSH",
                background="yellow",
                foreground='red',
                padx=50)

okBTN2 = Button(  mainWin,
                text="OK",
                foreground='black',
                padx=10,
                pady=100
                )
okBTN3 = Button(  mainWin,
                text="CANCEL",
                foreground='black',
                padx=30,
                pady=200
                )                

## UI 인스턴스 윈도우에 배치
okBTN1.pack()
okBTN2.pack()
okBTN3.pack()
## UI 인스턴스 윈도우에 배치
msgLB1.pack(side='left')
msgLB2.pack(side='right')

## --------------------------------------------------------------------
##- 윈도우에서 발생하는 사용자 이벤트 수신
## --------------------------------------------------------------------
##- 종료 전까지 동작
mainWin.mainloop()
