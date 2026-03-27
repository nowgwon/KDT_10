## ------------------------------------------------
## Python GUI programing - tkinter
## ------------------------------------------------
## 모듈 로딩
## ------------------------------------------------
from tkinter import *

##- 윈도우 창 생성
mainWin=Tk()
##- 윈도우 설정
##- 타이틀 명
mainWin.title("굿모닝굿이브닝굿나이트") 
##- 윈도우 크기 설정,
mainWin.geometry("500x700+50+50") 
##- 크기 조절 여부, 상하, 좌우
mainWin.resizable(True, True) 
##- 윈도우에서 발생하는 이벤트 메시지 수신
mainWin.mainloop()