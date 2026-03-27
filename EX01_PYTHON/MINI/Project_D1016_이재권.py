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
from PIL import Image, ImageTk
from tkinter import messagebox
import random

class SeatSelectorGame:
    def __init__(self, root):
        self.root = root
        notice_message = """
        ## 예매안내 ##

        [시야방해석 안내]
        - 경기장 구조로 인해 시야 방해가 있을 수 있으며, 이미지 내 별도 표시된 좌석은 관람하시기에 불편이 있을 수 있습니다.
        - 익사이팅석 보수공사로 인해 시야방해 좌석이 추가되었습니다.
        - 취소 기간 이후, 시야 방해로 인한 취소는 불가능하며 세부사항은 예매안내 유의사항을 참고하여 주시기 바랍니다.
        """
        messagebox.showinfo("안내", notice_message)

        self.root.title("갈테야테야라팍갈테야")
        self.root.geometry("1100x750")
        self.root.resizable(False, False)

        # 좌석 데이터 
        self.seat_data = {
            'VIP석': {'total': 20, 'left': 5}, '중앙테이블석(2인)': {'total': 10, 'left': 3},
            '중앙테이블석(3인)': {'total': 10, 'left': 0}, '중앙테이블석(4인)': {'total': 15, 'left': 11},
            '3루 테이블석(2인)': {'total': 10, 'left': 1}, '3루 테이블석(3인)': {'total': 10, 'left': 8},
            '3루 테이블석(4인)': {'total': 15, 'left': 0}, '1루 테이블석(2인)': {'total': 10, 'left': 9},
            '1루 테이블석(3인)': {'total': 10, 'left': 4}, '1루 테이블석(4인)': {'total': 15, 'left': 11},
            '3루 익사이팅석': {'total': 30, 'left': 0}, '1루 익사이팅석': {'total': 30, 'left': 21},
            '블루존': {'total': 100, 'left': 88}, '원정응원석': {'total': 100, 'left': 95},
            '3루 내야지정석': {'total': 200, 'left': 150}, '1루 내야지정석': {'total': 200, 'left': 0},
            'SKY패밀리존(4인)': {'total': 5, 'left': 1}, '3루 SKY 지정석¹': {'total': 70, 'left': 30}
            
        }
        
        # 선택된 좌석 이름
        self.seat_name = None
        # 각 좌석 위젯 저장
        self.seat_widgets = {}
        # 선택된 티켓 수
        self.Number_of_tickets= 1
         
        # 화면
        self.c_header()
        self.c_main_layout()
        self.c_seat_list()
        self.c_info_panel()
        self.load_image("Final_Ticket_Image.png")
        
        # 이벤트
        self.popup_messages = [
                    # 선수 및 팀 관련
                    "오승환의 돌직구처럼 빠르고 강력하게 클릭하세요!",
                    "구자욱의 안타처럼 정확하게 원하는 좌석을 선택하세요!",
                    "원태인의 명품 투구를 직관할 수 있는 절호의 기회!",
                    "강민호의 리드처럼 경기를 지배하는 예매를 보여주세요!",
                    "김영웅의 홈런처럼 짜릿한 예매 성공의 순간이 기다립니다!",
                    "라이언킹 이승엽의 기운을 받아 예매에 성공하세요! 🦁",
                    "양신 양준혁도 당신의 티켓팅을 응원하고 있습니다!",
                    "최강삼성! 승리의 함성을 함께 외칠 준비되셨나요?",
                    "라팍의 푸른 사자들을 만나러 갈 시간입니다!",
                    "오늘의 승리 요정은 바로 당신! 직관 승률 100%에 도전하세요!",
                    
                    # 경기장(라팍) 및 응원 관련
                    "꿀팁🍯: 라팍에서는 땅땅치킨이 국룰입니다!",
                    "블루존에서 응원단장과 함께 목청껏 응원가를 불러봐요!",
                    "외야 잔디석에 돗자리 챙기셨나요? 피크닉 같은 직관!",
                    "새 유니폼 입고 야구장 갈 생각에 벌써 설레시죠?",
                    "파울볼은 무서우니 항상 경기에 집중 또 집중!",
                    "홈런볼 잡을 준비되셨나요? 글러브는 챙기셨죠? ⚾️",
                    "'We are the LIONS!' 함께 외칠 준비되셨나요?",
                    "깜짝 퀴즈: 삼성 라이온즈의 마스코트 이름은?",
                    "선수들에게 힘이 되는 우렁찬 함성을 준비해주세요!",
                    "가장 좋아하는 선수의 응원가는 무엇인가요?",

                    # 티켓팅 팁 및 유머
                    "서버 시간 1초 전, 당신의 손가락을 믿으세요!",
                    "새로고침(F5)은 신중하게, 클릭은 과감하게!",
                    "잠시 눈을 감고 명상... 그리고 광클릭!",
                    "행운의 좌석이 바로 당신을 기다리고 있습니다.",
                    "혹시... 당신이 구자욱 선수의 프린스...?! 👑",
                    "예매는 전쟁, 당신은 반드시 승리합니다!",
                    "이 티켓팅의 주인공은 바로 당신!",
                    "경쟁자들을 제치고 최후의 1인이 되세요.",
                    "결제창을 만날 때까지 긴장을 늦추지 마세요!",
                    "가을야구, 그 감동의 순간을 함께 만들어봐요!"]
        first_delay = random.randint(3000, 4000)
        self.root.after(first_delay, self._show_random_popup)
        # 제목
    def c_header(self):
        header_frame = tk.Frame(self.root,bg="#AFCBC9")
        header_frame.pack(side='top', fill='x', pady=10, padx=20)
        tk.Label(header_frame, text="2025 한국시리즈 3차전 - LG vs 삼성 I 대구 삼성라이온즈파크", bg="#AFCBC9",font=("Arial", 16)).pack(anchor='w',pady=20)
        tk.Label(header_frame, text="관람일 : 2025년 10월 28일 (화) 18:30", bg="#AFCBC9",font=("Arial", 10)).pack(anchor='e')
    
    # 전체 화면 레이아웃 나누기
    def c_main_layout(self):
        back_frame = tk.Frame(self.root,bg="#DBAF72")
        back_frame.pack(fill='both', expand=True, padx=10)

        self.seat_frame = tk.Frame(back_frame,bg="#DBAF72")
        self.seat_frame.pack(side='right', fill='y', padx=10)
        
        self.image_frame = tk.Frame(back_frame,bg="#73A8E4")
        self.image_frame.pack(side='left', fill='both', expand=True)

        self.info_frame = tk.Frame(back_frame)
        self.info_frame.pack(side='right', fill='y')

    # 이미지 불러오기
    def load_image(self, image_path):
            original_image = Image.open(image_path)
            resized_image = original_image.resize((600, 500))# 이거 안하면 사진이 너무큼
            self.tk_image = ImageTk.PhotoImage(resized_image) #tk가 인식가능
            
            image_label = tk.Label(self.image_frame, image=self.tk_image)
            image_label.pack(expand=True) #부모인 프레임 안에 이미지가 들어간다.

    # 좌석 버튼
    def c_seat_list(self):
        tk.Label(self.seat_frame, text="구역 선택", font=("Arial", 12, "bold")).pack(pady=10)
        
        # 좌석 데이터만큼 반복해서 화면에 보여주기
        for s_name in self.seat_data.keys():
            seat_info_text = f"{s_name} | {self.seat_data[s_name]['left']}석"
            
            seat_button = tk.Button(
                self.seat_frame,
                text=seat_info_text,
                font=("Courier New", 10),  # 못생겨서 글꼴사용
                command=lambda name=s_name: self.select_section(name) # name 전달
            ) # command = 활성화(active) 상태일 때 실행하는 메서드
            seat_button.pack(pady=2, fill='x')

           
            self.seat_widgets[s_name] = {'button': seat_button} # 업데이트 가능
            #프로그램 실행 중에 좌석이 예매되어 남은 좌석 수(left 값)가 변했을 때, 
            #  실시간 변경

    # info_패널
    def c_info_panel(self):
        tk.Label(self.info_frame, text="선택 정보", font=("Arial", 14, "bold")).pack(pady=10)
          
        #info_panel
        self.info_label_name = tk.Label(self.info_frame, text="구역 이름: -", font=("Arial", 12))
        self.info_label_name.pack(pady=5)
        
        self.info_label_seats = tk.Label(self.info_frame, text="남은 좌석: -", font=("Arial", 12))
        self.info_label_seats.pack(pady=5)
        
        self.auto_choose = tk.Button(self.info_frame, text="자동배정", command=self.reserve_seat, state='disabled')
        self.auto_choose.pack(pady=20)

        count_frame = tk.Frame(self.info_frame)
        count_frame.pack(pady=20)

        self.count_label = tk.Label(count_frame, text=f"{self.Number_of_tickets}장", font=("Arial", 12, "bold"))
        self.count_label.pack(side="left")

        plus_button = tk.Button(count_frame, text="+", command=self.c_count)
        plus_button.pack(padx=5)
        
    # 7. 좌석을 클릭했을 때 실행되는 함수 / 중간 애들이 바뀐다
    def select_section(self, s_name):
        if self.seat_data[s_name]['left'] == 0:
            return
        
        self.seat_name = s_name
        data = self.seat_data[s_name]
        
        self.info_label_name.config(text=f"구역 이름: {s_name}")
        self.info_label_seats.config(text=f"남은 좌석: {data['left']} / {data['total']}")
        
        self.auto_choose.config(state='normal') #눌렀을 때 또 눌러도 된다.

        # 새로운 구역을 선택하면 카운트 초기화
        self.Number_of_tickets = 1
        self.count_label.config(text=f"{self.Number_of_tickets}장")

    # 8. 자동배정 버튼을 눌렀을 때 실행되는 함수
    def reserve_seat(self):
        name = self.seat_name # 평소에 NONE
        
        # 선택한 티켓 수에 맞게 메시지 변경
        response = messagebox.askyesno("확인", f"'{name}' 구역 {self.Number_of_tickets}장을 선택하시겠습니까?")
                   #yes = True 반환
        if response:
            # 선택한 티켓 수만큼 남은 좌석 차감
            self.seat_data[name]['left'] -= self.Number_of_tickets
            messagebox.showinfo("완료", f"{name} 구역 {self.Number_of_tickets}장을 구매했습니다!")

            new_left = self.seat_data[name]['left'] # 잔여석 업데이트
            new_text = f"{name} | {new_left}석" # 그걸 텍스트로 보여줌
            self.seat_widgets[name]['button'].config(text=new_text)
                 #대상 위젯                       # 속성변경 위젯에 업데이트한다~
            self.seat_name = None  # 그럼 첨으로
            self.info_label_name.config(text="구역 이름: -")
            self.info_label_seats.config(text="남은 좌석: -")
            self.auto_choose.config(state='disabled') #좌석선택 비활성화

            # 초기화 작업
            self.Number_of_tickets = 1
            self.count_label.config(text="1장")
     
    def c_count(self):
        name = self.seat_name
        if self.Number_of_tickets >= self.seat_data[name]['left']:
            return  # 최대 갯수 맞춤
        elif self.Number_of_tickets < 4:
                self.Number_of_tickets += 1
                self.count_label.config(text=f"{self.Number_of_tickets}장")

    def _show_random_popup(self):
        message = random.choice(self.popup_messages)
        messagebox.showinfo("📢 깜짝 알림!", message)
        next_delay = random.randint(1000, 1500) 
        self.root.after(next_delay, self._show_random_popup)

if __name__ == "__main__":
    root = tk.Tk()
    game = SeatSelectorGame(root)
    root.mainloop()