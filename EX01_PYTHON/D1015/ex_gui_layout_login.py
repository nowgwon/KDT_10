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
##   * 표 형식의 grid 4행 4열
#   행/열별 여백 설정##
#   * padx 왼쪽 오른쪽 바깥여백 설정
#   * pady 위쪽 아래쪽 바깥여백 설정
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
mainWin.title("LOGIN") 
##- 윈도우 크기 설정,
mainWin.geometry("200x200+100+100") 
##- 크기 조절 여부, 상하, 좌우
mainWin.resizable(False, False) 

## --------------------------------------------------------------------
##- 윈도우에 배치될 UI요소들 - Button 요소
## --------------------------------------------------------------------
titleLB=tkinter.Label(mainWin, text="LOGIN")


idLB=tkinter.Label(mainWin, text="LOGIN")
idENT=tkinter.Entry(mainWin, text="LOGIN")

pwLB=tkinter.Label(mainWin, text="PASSWORD")
pwENT=tkinter.Entry(mainWin, text="PASSWORD")

YESBT  =tkinter.Button(mainWin, text="YES")
NOBT  =tkinter.Button(mainWin, text="NO")



#===============================================
titleLB.grid(row=0, column=0,columnspan=4)

idLB.grid(row=1, column=0, pady=(10,5))
idENT.grid(row=1, column=1,columnspan=3, pady=(10,5),padx=(5,30))

## 2번행 배치 label 1개 컬럼, entry 3개 컬럼 병합
## pady=(위_여백값, 아래_여백값)
pwLB.grid(row=2, column=0)
pwENT.grid(row=2, column=1,columnspan=3, pady=(10,5),padx=(5,30))

YESBT.grid(row=3, column=0,columnspan=2,padx=(10,5))
NOBT.grid(row=3, column=2,columnspan=2,padx=(5,100))
## --------------------------------------------------------------------
##- 윈도우에서 발생하는 사용자 이벤트 수신
## --------------------------------------------------------------------
##- 종료 전까지 동작
mainWin.mainloop()
