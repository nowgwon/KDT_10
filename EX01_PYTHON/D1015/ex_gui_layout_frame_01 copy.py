## ====================================================================
##              Python GUI Programming - TKinter 
## ====================================================================
## - 컨테이너        위젯 : 여러개의 widget을 담을 수 있는 widget
## - 대표           위젯 : Frame, TopLevel
## - Frame          위젯 : 포함된 widget들의 부모가 됨!
##   * 사용  : Frame 인스턴스 생성
##             UI 위젯 인스턴스 생성 시 Frame 인스턴스를 master로 설정 
## ====================================================================

## --------------------------------------------------------------------
## 모듈 로딩 
## --------------------------------------------------------------------
import tkinter

## --------------------------------------------------------------------
## - 윈도우 관련 
## --------------------------------------------------------------------
## 윈도우 창 인스턴스 생성 및 설정
window=tkinter.Tk()
window.title("** Container widget - Frame **")
window.geometry("900x400")


##- 전역변수
ROWS    = 3
COLS    = 3
COLORS  = ('yellow', 'lightblue', 'pink')    #("#E3F2FD", "#BBDEFB", "#90CAF9")
WEIGHTS = (1, 2, 3)

## --------------------------------------------------------------------
## - widget 인스턴스 생성 및 설정 
## --------------------------------------------------------------------

## - ID 라벨과 입력필드
idLB    = tkinter.Label(window,text="ID")
idENT   = tkinter.Entry(window)
# idLB.pack(side='left')
# idENT.pack(side='left', fill='x')
idLB.pack(anchor='w', padx=10)
idENT.pack(anchor='w', fill='x', padx=10)

## - PW 라벨과 입력필드
pwFR  = tkinter.Frame(window, bg='lightyellow', bd=2, relief='solid') # 프레임이 부모다 
pwLB  = tkinter.Label(pwFR,text="PW") 
pwENT = tkinter.Entry(pwFR) 

## 
pwFR.pack(anchor='e',padx=10,pady=10)
pwLB.grid(row=0, column=0)
pwENT.grid(row=1, column=2)


##
## --------------------------------------------------------------------
##- 윈도우에서 발생하는 사용자 이벤트 수신
## --------------------------------------------------------------------
##- 종료 전까지 동작
window.mainloop()