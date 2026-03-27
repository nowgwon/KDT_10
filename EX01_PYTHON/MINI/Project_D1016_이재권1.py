## 티켓팅 게임
## 흐름 - 주의사항 안내
## --------------------

## --------------------
## ㅣX차전 티켓 X년X월X ㅣ
## --------------------
## ㅣ         ㅣ   좌ㅣ 구ㅣ
## ㅣ   이    ㅣ   석ㅣ 매ㅣ
## ㅣ   미    ㅣ   선ㅣ  ㅣ
## ㅣ   지    ㅣ   택ㅣ  ㅣ
## ㅣ         ㅣ    ㅣ   ㅣ
##--------------------------

import tkinter as tk
from tkinter import messagebox
from PIL import Image, ImageTk
import platform

class SeatSelectorGame:
    def __init__(self, root):
        self.root = root
        self.root.title("바쁘다바빠 현대 사회 티켓팅 연습하기")
        self.root.geometry("1100x750")
        self.root.resizable(False, False)

        self.seat_data = {
            'VIP석': {'total': 20, 'left': 5}, '중앙테이블석(2인)': {'total': 10, 'left': 3},
            '중앙테이블석(3인)': {'total': 10, 'left': 0}, '중앙테이블석(4인)': {'total': 15, 'left': 11},
            '3루 테이블석(2인)': {'total': 10, 'left': 1}, '3루 테이블석(3인)': {'total': 10, 'left': 8},
            '3루 테이블석(4인)': {'total': 15, 'left': 0}, '1루 테이블석(2인)': {'total': 10, 'left': 9},
            '1루 테이블석(3인)': {'total': 10, 'left': 4}, '1루 테이블석(4인)': {'total': 15, 'left': 11},
            '3루 익사이팅석': {'total': 30, 'left': 0}, '1루 익사이팅석': {'total': 30, 'left': 21},
            '블루존': {'total': 100, 'left': 88}
        }
    def 

if __name__ == "__main__":
    root = tk.Tk() #메인 윈도우 생성
    root.withdraw() # 그리고 뒤로 숨김 

    splash = tk.Toplevel(root) # root(메인윈도우)위에 임시 창 생성 
    splash.overrideredirect(True) ## 순수 이미지만 띄움 
    
    try:
        notice_img = ImageTk.PhotoImage(Image.open("notice_image.png"))
        img_width, img_height = notice_img.width(), notice_img.height()
        splash.geometry(f"{img_width}x{img_height}")
        x = (splash.winfo_screenwidth() / 2) - (img_width / 2)
        y = (splash.winfo_screenheight() / 2) - (img_height / 2)
        splash.geometry(f'+{int(x)}+{int(y)}')
        
        splash_label = tk.Label(splash, image=notice_img)
        splash_label.image = notice_img
        splash_label.pack()
    except:
        exit
    
    def show_main_window():
        splash.destroy() #삭제
        root.deiconify() #

    splash.after(3000, show_main_window) # 3초후 실행

    app = SeatSelectorGame(root) # 준비
    
    root.mainloop()