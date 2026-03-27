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
            '블루존': {'total': 100, 'left': 88}, '원정응원석': {'total': 100, 'left': 95},
            '3루 내야지정석': {'total': 200, 'left': 150}, '1루 내야지정석': {'total': 200, 'left': 0},
            'SKY요기보패밀리존(4인)': {'total': 5, 'left': 1}, '3루 SKY 지정석¹': {'total': 70, 'left': 30},
            '3루 SKY 지정석²': {'total': 80, 'left': 55}, '중앙 SKY 지정석': {'total': 50, 'left': 45},
            '1루 SKY 지정석': {'total': 150, 'left': 148}, '캠핑존(6인)': {'total': 3, 'left': 0},
            '파티플로어라이브': {'total': 10, 'left': 10}, '루프탑 테이블석(4인)': {'total': 8, 'left': 3},
            '3루 외야지정석': {'total': 100, 'left': 80}, '1루 외야지정석': {'total': 100, 'left': 92},
            '외야패밀리석(2인)': {'total': 10, 'left': 7}, '외야패밀리석(3인)': {'total': 10, 'left': 0},
            '외야패밀리석(4인)': {'total': 10, 'left': 4}, '외야테이블석(4인)': {'total': 12, 'left': 8},
            '외야테이블석(8인)': {'total': 5, 'left': 2}, '3루 외야커플테이블석(2인)': {'total': 10, 'left': 0},
            '1루 외야커플테이블석(2인)': {'total': 10, 'left': 9}, '1루 스윗박스(15인)': {'total': 1, 'left': 1},
            '1루 스윗박스(25인)': {'total': 1, 'left': 0}, '1루 스윗박스(30인)': {'total': 1, 'left': 1},
            '1루 테이블휠체어장애인석': {'total': 4, 'left': 2}, '원정응원 휠체어장애인석': {'total': 4, 'left': 3},
            '3루 내야휠체어장애인석': {'total': 4, 'left': 0}, '잔디그린존': {'total': 50, 'left': 48},
        }

        self.selected_section_name = None
        self.seat_widgets = {}

        self._create_header()
        self._create_main_layout()
        self._create_seat_list()
        self._create_info_panel()
        
        self.load_image("Final_Ticket_Image.png")
        self._update_all_widget_colors()

    def _create_header(self):
        header_frame = tk.Frame(self.root, bg="#2C2C2C", height=100)
        header_frame.pack(side='top', fill='x')
        header_frame.pack_propagate(False)
        tk.Label(header_frame, text="NOL ticket\n\n2025 한국시리즈 3차전 - LG vs 삼성 I 대구 삼성라이온즈파크", font=("Arial", 12), fg="white", bg="#2C2C2C", justify='left').place(x=20, y=10)
        tk.Label(header_frame, text="관람일 : 2025년 10월 28일 (화) 18:30", font=("Arial", 10), fg="white", bg="#2C2C2C", justify='right').place(relx=1.0, rely=1.0, x=-20, y=-10, anchor='se')

    def _create_main_layout(self):
        main_content_frame = tk.Frame(self.root)
        main_content_frame.pack(side='top', fill='both', expand=True, pady=(10,0))
        self.image_frame = tk.Frame(main_content_frame, bd=2, relief='solid')
        self.image_frame.pack(side='left', fill='both', expand=True, padx=5, pady=5)
        self.info_frame = tk.Frame(main_content_frame)
        self.info_frame.pack(side='right', fill='y', padx=10, pady=5)
        self.seat_list_container = tk.Frame(main_content_frame, bd=2, relief='groove')
        self.seat_list_container.pack(side='right', fill='y', padx=5, pady=5)

    def _create_seat_list(self):
        self.seat_list_container.grid_rowconfigure(0, weight=1)
        self.seat_list_container.grid_columnconfigure(0, weight=1)
        canvas = tk.Canvas(self.seat_list_container)
        canvas.grid(row=0, column=0, sticky='nsew')
        scrollbar = tk.Scrollbar(self.seat_list_container, orient='vertical', command=canvas.yview)
        scrollbar.grid(row=0, column=1, sticky='ns')
        canvas.configure(yscrollcommand=scrollbar.set)
        scrollable_frame = tk.Frame(canvas)
        canvas.create_window((0, 0), window=scrollable_frame, anchor='nw')
        scrollable_frame.bind('<Configure>', lambda e: canvas.configure(scrollregion=canvas.bbox('all')))
        tk.Label(scrollable_frame, text="구역 선택", font=("Arial", 12, "bold")).pack(pady=10)
        
        all_widgets_for_scrolling = [scrollable_frame, canvas]
        for section_name in self.seat_data.keys():
            row_frame = tk.Frame(scrollable_frame, bd=1, relief='solid')
            row_frame.pack(padx=10, pady=2, fill='x')
            name_label = tk.Label(row_frame, text=section_name, font=("Malgun Gothic", 10), anchor='w', width=15)
            name_label.pack(side='left', padx=5, pady=5)
            sep_label = tk.Label(row_frame, text="|", font=("Malgun Gothic", 10), fg="gray")
            sep_label.pack(side='left')
            count_label = tk.Label(row_frame, text=f"{self.seat_data[section_name]['left']}석", font=("Malgun Gothic", 10, "bold"), anchor='e')
            count_label.pack(side='right', padx=5, pady=5)
            self.seat_widgets[section_name] = {'frame': row_frame, 'name': name_label, 'sep': sep_label, 'count': count_label}
            widgets_to_bind = [row_frame, name_label, sep_label, count_label]
            for widget in widgets_to_bind:
                widget.bind("<Button-1>", lambda e, name=section_name: self.select_section(name))
                all_widgets_for_scrolling.append(widget)

        def _on_mousewheel(event):
            if platform.system() == 'Windows':
                canvas.yview_scroll(int(-1*(event.delta/120)), "units")
            elif platform.system() == 'Darwin':
                 canvas.yview_scroll(int(-1 * event.delta), "units")
            else:
                if event.num == 4:
                    canvas.yview_scroll(-1, "units")
                elif event.num == 5:
                    canvas.yview_scroll(1, "units")
        
        for widget in all_widgets_for_scrolling:
            widget.bind_all("<MouseWheel>", _on_mousewheel)
            widget.bind_all("<Button-4>", _on_mousewheel)
            widget.bind_all("<Button-5>", _on_mousewheel)

    def _create_info_panel(self):
        tk.Label(self.info_frame, text="선택된 구역 정보", font=("Arial", 14, "bold")).pack(pady=10)
        self.info_label_name = tk.Label(self.info_frame, text="구역 이름: -", font=("Arial", 12), width=20, anchor='w')
        self.info_label_name.pack(pady=5)
        self.info_label_seats = tk.Label(self.info_frame, text="남은 좌석: -", font=("Arial", 12), width=20, anchor='w')
        self.info_label_seats.pack(pady=5)
        self.reserve_button = tk.Button(self.info_frame, text="이 구역으로 선택", font=("Arial", 12, "bold"), command=self.reserve_seat, state='disabled')
        self.reserve_button.pack(pady=20, ipady=5, fill='x')

    def load_image(self, image_path):
        try:
            original_image = Image.open(image_path)
            frame_width, frame_height = 600, 500
            img_width, img_height = original_image.size
            ratio = min(frame_width / img_width, frame_height / img_height)
            new_width, new_height = int(img_width * ratio), int(img_height * ratio)
            resized_image = original_image.resize((new_width, new_height), Image.LANCZOS)
            self.tk_image = ImageTk.PhotoImage(resized_image)
            self.image_label = tk.Label(self.image_frame, image=self.tk_image)
            self.image_label.image = self.tk_image
            self.image_label.pack(expand=True)
        except Exception as e:
            self.image_label = tk.Label(self.image_frame, text=f"이미지 로드 오류:\n{image_path}\n{e}", fg="red").pack(pady=20)

    def _set_widget_style(self, section_name, style):
        if style == 'selected':
            bg_color, fg_color, count_fg_color = 'orange', 'black', 'black'
        elif self.seat_data[section_name]['left'] > 0:
            bg_color, fg_color, count_fg_color = 'white', 'black', 'black'
        else: # sold out
            bg_color, fg_color, count_fg_color = '#F0F0F0', 'gray', 'red'
        widgets = self.seat_widgets[section_name]
        for key in ['frame', 'name', 'sep', 'count']:
            widgets[key].config(bg=bg_color)
        widgets['name'].config(fg=fg_color)
        widgets['count'].config(fg=count_fg_color)

    def _update_all_widget_colors(self):
        for name in self.seat_widgets.keys():
            self._set_widget_style(name, 'default')
            self.seat_widgets[name]['count'].config(text=f"{self.seat_data[name]['left']}석")

    def select_section(self, section_name):
        if self.seat_data[section_name]['left'] == 0:
            self.reserve_button.config(state='disabled')
            return
        if self.selected_section_name:
            self._set_widget_style(self.selected_section_name, 'default')
        self.selected_section_name = section_name
        self._set_widget_style(self.selected_section_name, 'selected')
        data = self.seat_data[section_name]
        self.info_label_name.config(text=f"구역 이름: {section_name}")
        self.info_label_seats.config(text=f"남은 좌석: {data['left']} / {data['total']}")
        self.reserve_button.config(state='normal')

    def reserve_seat(self):
        if not self.selected_section_name: return
        name = self.selected_section_name
        response = messagebox.askyesno("좌석 선택 확인", f"'{name}' 구역을 선택하시겠습니까?")
        if response:
            if self.seat_data[name]['left'] > 0:
                self.seat_data[name]['left'] -= 1
                messagebox.showinfo("선택 완료", f"{name} 구역을 선택했습니다!")
                previous_selection = self.selected_section_name
                self.selected_section_name = None
                self._set_widget_style(previous_selection, 'default')
                self._update_all_widget_colors()
                self.reserve_button.config(state='disabled')
                self.info_label_name.config(text="구역 이름: -")
                self.info_label_seats.config(text="남은 좌석: -")
            else:
                messagebox.showerror("선택 실패", "선택하신 구역은 이미 매진되었습니다.")

# --- ▼▼▼▼▼ 프로그램 시작 로직 (스플래시 스크린 복원) ▼▼▼▼▼ ---
if __name__ == "__main__":
    root = tk.Tk()
    root.withdraw()

    splash = tk.Toplevel(root)
    splash.overrideredirect(True)
    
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
    except FileNotFoundError:
        error_label = tk.Label(splash, text="경고: notice_image.png 파일을 찾을 수 없습니다.", fg="red", font=("Arial", 12))
        error_label.pack(padx=20, pady=50)
        splash.geometry(f"400x100+{int(splash.winfo_screenwidth()/2-200)}+{int(splash.winfo_screenheight()/2-50)}")
    
    def show_main_window():
        splash.destroy()
        root.deiconify()

    splash.after(3000, show_main_window)

    app = SeatSelectorGame(root)
    
    root.mainloop()