import tkinter as tk
from tkinter import messagebox
from PIL import Image, ImageTk

# --- 프로그램을 구성하는 설계도 ---
class SeatSelectorGame:
    # 1. 프로그램이 처음 시작될 때 실행되는 부분
    def __init__(self, root):
        self.root = root
        
        # ▼▼▼▼▼ 프로그램 시작 시 안내 메시지 표시 ▼▼▼▼▼
        notice_message = """
        ## 예매안내 ##

        [시야방해석 안내]
        - 경기장 구조로 인해 시야 방해가 있을 수 있으며, 이미지 내 별도 표시된 좌석은 관람하시기에 불편이 있을 수 있습니다.
        - 익사이팅석 보수공사로 인해 시야방해 좌석이 추가되었습니다.
        - 취소 기간 이후, 시야 방해로 인한 취소는 불가능하며 세부사항은 예매안내 유의사항을 참고하여 주시기 바랍니다.
        """
        messagebox.showinfo("안내", notice_message)
        # ▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲

        self.root.title("어려운 티켓팅 연습하기")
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
            'SKY패밀리존(4인)': {'total': 5, 'left': 1}, '3루 SKY 지정석¹': {'total': 70, 'left': 30},
            '3루 SKY 지정석²': {'total': 80, 'left': 55}
        }
        
        # 선택된 좌석 이름을 기억하기 위한 변수
        self.selected_section_name = None
        # 각 좌석 줄의 들을 저장하기 위한 변수
        self.seat_widgets = {}
        self.selected_count = 1
        # 화면을 구성하는 함수들을 순서대로 실행
        self._create_header()
        self._create_main_layout()
        self._create_seat_list()
        self._create_info_panel()
        self.increment_count()
        
        # 이미지 불러오기 실행
        self.load_image("Final_Ticket_Image.png")

    # 2. 상단 제목 부분 만들기
    def _create_header(self):
    # 1. 액자는 딱 하나만 만듭니다.
        header_frame = tk.Frame(self.root,bg="#AFCBC9")
    
    # 2. 이 액자를 가로로 꽉 채워서 라벨이 움직일 공간을 확보합니다. (핵심!)
        header_frame.pack(side='top', fill='x', pady=10, padx=20)

    # 3. 두 라벨을 모두 이 하나의 액자에 넣고 각각 정렬합니다.
        tk.Label(header_frame, text="2025 한국시리즈 3차전 - LG vs 삼성 I 대구 삼성라이온즈파크", bg="#AFCBC9",font=("Arial", 16)).pack(anchor='w',pady=20)
        tk.Label(header_frame, text="관람일 : 2025년 10월 28일 (화) 18:30", bg="#AFCBC9",font=("Arial", 10)).pack(anchor='e')
    # 3. 전체 화면 레이아웃 (이미지, 좌석 목록, 정보) 나누기
    def _create_main_layout(self):
        main_content_frame = tk.Frame(self.root)
        main_content_frame.pack(fill='both', expand=True, padx=10, pady=10)
        
        self.image_frame = tk.Frame(main_content_frame)
        self.image_frame.pack(side='left', fill='both', expand=True)

        self.seat_list_container = tk.Frame(main_content_frame)
        self.seat_list_container.pack(side='right', fill='y', padx=10)

        self.info_frame = tk.Frame(main_content_frame)
        self.info_frame.pack(side='right', fill='y')

    # 4. 좌석 목록 만들기
    def _create_seat_list(self):
        tk.Label(self.seat_list_container, text="구역 선택", font=("Arial", 12, "bold")).pack(pady=10)
        
        # 좌석 데이터만큼 반복해서 화면에 보여주기
        for section_name in self.seat_data.keys():
            # ▼▼▼▼▼ 이 부분이 버튼으로 수정되었습니다 ▼▼▼▼▼
            seat_info_text = f"{section_name} | {self.seat_data[section_name]['left']}석"
            
            seat_button = tk.Button(
                self.seat_list_container,
                text=seat_info_text,
                font=("Courier New", 10),  # 텍스트 정렬을 위해 고정 폭 글꼴 사용
                anchor='w',  # 버튼 내 텍스트를 왼쪽으로 정렬
                command=lambda name=section_name: self.select_section(name)
            )
            seat_button.pack(pady=2, fill='x')

            # 나중에 버튼의 텍스트를 바꾸기 위해 버튼 자체를 저장
            self.seat_widgets[section_name] = {'button': seat_button}
            # ▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲

    # 5. 선택 정보 패널 만들기
    def _create_info_panel(self):
        tk.Label(self.info_frame, text="선택 정보", font=("Arial", 14, "bold")).pack(pady=10)
        
        self.info_label_name = tk.Label(self.info_frame, text="구역 이름: -", font=("Arial", 12))
        self.info_label_name.pack(pady=5)
        
        self.info_label_seats = tk.Label(self.info_frame, text="남은 좌석: -", font=("Arial", 12))
        self.info_label_seats.pack(pady=5)
        
        self.reserve_button = tk.Button(self.info_frame, text="자동ㅇ선택", command=self.reserve_seat, state='disabled')
        self.reserve_button.pack(pady=20)

        ## 카운트 
        count_frame = tk.Frame(self.info_frame)
        count_frame.pack(pady=20)
        self.count_label = tk.Label(count_frame, text=f"{self.selected_count}장", font=("Arial", 12, "bold"))
        self.count_label.pack(side="left")
        plus_button = tk.Button(count_frame, text="+", command=self.increment_count)
        plus_button.pack(side="left", padx=5)
    # 6. 이미지 불러오기
    def load_image(self, image_path):
        try:
            original_image = Image.open(image_path)
            resized_image = original_image.resize((600, 500), Image.LANCZOS)
            self.tk_image = ImageTk.PhotoImage(resized_image)
            
            image_label = tk.Label(self.image_frame, image=self.tk_image)
            image_label.pack(expand=True)
        except Exception:
            tk.Label(self.image_frame, text="X").pack()

    # 7. 좌석을 클릭했을 때 실행되는 함수
    def select_section(self, section_name):
        if self.seat_data[section_name]['left'] == 0:
            return
            
        self.selected_section_name = section_name
        data = self.seat_data[section_name]
        
        self.info_label_name.config(text=f"구역 이름: {section_name}")
        self.info_label_seats.config(text=f"남은 좌석: {data['left']} / {data['total']}")
        
        self.reserve_button.config(state='normal')

    # 8. '선택하기' 버튼을 눌렀을 때 실행되는 함수
    def reserve_seat(self):
        name = self.selected_section_name
        
        response = messagebox.askyesno("확인", f"'{name}' 구역을 선택하시겠습니까?")
        
        if response:
            self.seat_data[name]['left'] -= 1
            messagebox.showinfo("완료", f"{name} 구역을 선택했습니다!")

            # ▼▼▼▼▼ 버튼의 텍스트를 직접 업데이트하도록 수정 ▼▼▼▼▼
            new_left = self.seat_data[name]['left']
            new_text = f"{name} | {new_left}석"
            self.seat_widgets[name]['button'].config(text=new_text)
            # ▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲
            
            self.selected_section_name = None
            self.info_label_name.config(text="구역 이름: -")
            self.info_label_seats.config(text="남은 좌석: -")
            self.reserve_button.config(state='disabled')
    def increment_count(self):
        if self.selected_count < 4:  # 최대 4개
            self.selected_count += 1
            self.count_label.config(text=f"{self.selected_count}장")

    

# --- ▼▼▼▼▼ 프로그램 실행 ▼▼▼▼▼ ---
if __name__ == "__main__":
    root = tk.Tk()
    app = SeatSelectorGame(root)
    root.mainloop()