## ------------------------------------------------
## Python GUI programing - tkinter
##
## ** Label Widet : 텍스트, 이미지 출력 UI요소
## ------------------------------------------------
##  모듈 로딩
## ------------------------------------------------
from tkinter import *

import os                      ## 이미지 경로 관련 모듈 
from PIL import Image, ImageTk ## TK 미지원 이미지 처리위한 모듈

## ------------------------------------------------
##  사용자 정의 함수 
## ------------------------------------------------
##  함수 기능 : 이미지 데이터에서 TKinter용 이미지 추출 반환
##  함수 이름 : get_img
##  매개 변수 : imgpath        - 이미지명 포함 경로
##  반환 결과 : TKinter용 이미지 데이터 
## ------------------------------------------------
def get_img(imgpath):
# -> 지원&미지원 이미지 처리
    _ , ext = os.path.splitext(imgpath)
    if ext in ['.png','.bmp','.gif','.ppm','.pgm']:
        return PhotoImage(file=imgpath)
    else:
    # 순수 이미지 데이터 추출
        img =Image.open(imgpath)
    # 이미지 데이터 전달
        return ImageTk.PhotoImage(image=img)
    
##- 윈도우 창 생성
mainWin=Tk()

##- 타이틀 명
mainWin.title("MY APP") 

##- 윈도우 크기 설정,

mainWin.geometry("500x700+100+100") 
##- 크기 조절 여부, 상하, 좌우
mainWin.resizable(True, True) 

## ------------------------------------------------
##  윈도우에 배치될 UI요소들 - IMAGE Lable 요소
##  지원 이미지 확장자 : .png, .bmp, .gif, .ppm, .pgm
## ------------------------------------------------
## 인스턴스 생성
## => 지원 이미지 : png, bmp, gif, ppm, prn
IMG_FILE1 = r'C:\Users\wornj\KDT_10SL\EX_PYTHON_01\image\GN7.png'
IMG_FILE2 = r'C:\Users\wornj\KDT_10SL\EX_PYTHON_01\image\제목 없음.jpg'
IMG_FILE3 = r'C:\Users\wornj\KDT_10SL\EX_PYTHON_01\image\제목 없음.jpg'

photo1 = get_img(IMG_FILE1)
photo2 = get_img(IMG_FILE2)
photo3 = get_img(IMG_FILE3)

imgLB1=Label(mainWin, image=photo1)
imgLB2=Label(mainWin, image=photo2)
imgLB3=Label(mainWin, image=photo3)

## UI 인스턴스 윈도우에 배치
imgLB1.pack(side='left')
imgLB2.pack()
imgLB3.pack(side='right')
# msgLB2.pack(side='right')
## ------------------------------------------------
##  윈도우에서 발생하는 사용자 이벤트 수신 
## ------------------------------------------------
## 종료 전까지 동작

mainWin.mainloop()