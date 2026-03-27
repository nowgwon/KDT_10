import tkinter as tk
from tkinter import messagebox
from PIL import Image, ImageTk # 이미지 처리를 위한 라이브러리 (pip install Pillow)

class SeatSelectorGame:
    def __init__(self, root):
        self.root = root
        self.root.title("좌석 선택 게임")
        self.root.geometry("1100x750")
        self.root.resizable(False, False)

        # 게임 데이터 (이전과 동일)
        self.seat_data = {
            '100A': {'total': 50, 'left': 25}, '100B': {'total': 50, 'left': 10},
            '100C': {'total': 50, 'left': 0},  '100D': {'total': 50, 'left': 40},
            '201A': {'total': 60, 'left': 60}, '201B': {'total': 60, 'left': 0},
            '201C': {'total': 60, 'left': 33}, '201D': {'total': 60, 'left': 12},
            '301A': {'total': 70, 'left': 5},  '301B': {'total': 70, 'left': 0},
            '301C': {'total': 70, 'left': 70}, '301D': {'total': 70, 'left': 65},
            '401A': {'total': 40, 'left': 10}, '401B': {'total': 40, 'left': 0},
            '401C': {'total': 40, 'left': 20}, '401D': {'total': 40, 'left': 30},
        }

        self.selected_section_name = None
        self.seat_buttons = {}

        # --- 1. 헤더 프레임 (상단) ---
        self.header_frame = tk.Frame(self.root, bg="#2C2C2C", height=100)
        self.header_frame.pack(side='top', fill='x', pady=0)
        self.header_frame.pack_propagate(False)

        # 헤더 왼쪽 텍스트 (수정된 부분)
        self.header_left_text = tk.Label(self.header_frame,
                                        text="NOL ticket\n\n2025 한국시리즈 3차전 - LG vs 삼성 I 대구 삼성라이온즈파크",
                                        font=("Arial", 12), fg="white", bg="#2C2C2C", justify='left')
        self.header_left_text.pack(side='left', padx=20, pady=10, anchor='nw')

        # 헤더 오른쪽 정보 (수정된 부분)
        self.header_right_info = tk.Label(self.header_frame,
                                          text="관람일 : 2025년 10월 28일 (화) 18:30",
                                          font=("Arial", 10), fg="white", bg="#2C2C2C", justify='right')
        self.header_right_info.pack(side='right', padx=20, pady=10, anchor='se')
        
        # --- (이하 코드는 이전과 동일) ---
        
        # --- 2. 메인 컨텐츠 프레임 (중앙) ---
        self.main_content_frame = tk.Frame(self.root)
        self.main_content_frame.pack(side='top', fill='both', expand=True)

        # 이미지 표시 프레임 (메인 컨텐츠의 왼쪽)
        self.image_frame = tk.Frame(self.main_content_frame, bd=2, relief='solid', padx=5, pady=5)
        self.image_frame.pack(side='left', fill='both', expand=True, padx=5, pady=5)
        
        # 좌석 버튼 프레임 (메인 컨텐츠의 가운데)
        self.seat_buttons_frame = tk.Frame(self.main_content_frame, bd=2, relief='groove', padx=10, pady=10)
        self.seat_buttons_frame.pack(side='left', fill='y', padx=5, pady=5)

        # 정보 프레임 (메인 컨텐츠의 오른쪽)
        self.info_frame = tk.Frame(self.main_content_frame, padx=10, pady=10)
        self.info_frame.pack(side='right', fill='y', padx=5, pady=5)

        self.load_image("interpark_stadium.png")

        tk.Label(self.seat_buttons_frame, text="구역 선택", font=("Arial", 12, "bold")).grid(row=0, column=0, columnspan=2, pady=5)
        
        rows = (len(self.seat_data) + 1) // 2
        section_names = list(self.seat_data.keys())
        for i in range(len(section_names)):
            section_name = section_names[i]
            btn = tk.Button(self.seat_buttons_frame, text=section_name, width=10, height=2,
                            command=lambda name=section_name: self.select_section(name))
            btn.grid(row=(i // 2) + 1, column=i % 2, padx=3, pady=3)
            self.seat_buttons[section_name] = btn 
        
        tk.Label(self.info_frame, text="선택된 구역 정보", font=("Arial", 14, "bold")).pack(pady=10)
        
        self.info_label_name = tk.Label(self.info_frame, text="구역 이름: -", font=("Arial", 12))
        self.info_label_name.pack(pady=5)

        self.info_label_seats = tk.Label(self.info_frame, text="남은 좌석: -", font=("Arial", 12))
        self.info_label_seats.pack(pady=5)
        
        self.reserve_button = tk.Button(self.info_frame, text="이 구역으로 선택", font=("Arial", 12, "bold"), 
                                        command=self.reserve_seat, state='disabled')
        self.reserve_button.pack(pady=20)
        
        self.update_button_colors()

    def load_image(self, image_path):
        try:
            original_image = Image.open(image_path)
            
            frame_width = 600 
            frame_height = self.image_frame.winfo_height() if self.image_frame.winfo_height() > 1 else 500
            
            img_width, img_height = original_image.size
            
            if img_width > frame_width or img_height > frame_height:
                ratio = min(frame_width / img_width, frame_height / img_height)
                new_width = int(img_width * ratio)
                new_height = int(img_height * ratio)
                resized_image = original_image.resize((new_width, new_height), Image.LANCZOS)
            else:
                resized_image = original_image
            
            self.tk_image = ImageTk.PhotoImage(resized_image)
            
            self.image_label = tk.Label(self.image_frame, image=self.tk_image)
            self.image_label.pack(expand=True)
            
        except FileNotFoundError:
            tk.Label(self.image_frame, text=f"이미지를 찾을 수 없습니다:\n{image_path}", fg="red").pack(pady=20)
            messagebox.showerror("오류", f"이미지 파일 '{image_path}'을(를) 찾을 수 없습니다. 경로를 확인해주세요.")
        except Exception as e:
            tk.Label(self.image_frame, text=f"이미지 로드 오류: {e}", fg="red").pack(pady=20)
            messagebox.showerror("오류", f"이미지 로드 중 오류 발생: {e}")


    def update_button_colors(self):
        for name, btn in self.seat_buttons.items():
            seats_left = self.seat_data[name]['left']
            if seats_left == 0:
                btn.config(bg='red', state='disabled', fg='white')
            else:
                btn.config(bg='lightgreen', state='normal', fg='black')

    def select_section(self, section_name):
        if self.selected_section_name:
            if self.seat_data[self.selected_section_name]['left'] > 0:
                 self.seat_buttons[self.selected_section_name].config(bg='lightgreen', fg='black')
            else:
                 self.seat_buttons[self.selected_section_name].config(bg='red', fg='white')

        self.seat_buttons[section_name].config(bg='orange', fg='black')
        self.selected_section_name = section_name
        
        data = self.seat_data[section_name]
        self.info_label_name.config(text=f"구역 이름: {section_name}")
        self.info_label_seats.config(text=f"남은 좌석: {data['left']} / {data['total']}")
        
        self.reserve_button.config(state='normal')

    def reserve_seat(self):
        if not self.selected_section_name:
            return

        name = self.selected_section_name
        if self.seat_data[name]['left'] > 0:
            self.seat_data[name]['left'] -= 1
            messagebox.showinfo("선택 완료", f"{name} 구역을 선택했습니다!")
            
            self.select_section(name) 
            self.update_button_colors()
            
            self.reserve_button.config(state='disabled') 
            self.selected_section_name = None 
            
        else:
            messagebox.showerror("선택 실패", "선택하신 구역은 이미 매진되었습니다.")

if __name__ == "__main__":
    root = tk.Tk()
    app = SeatSelectorGame(root)
    root.mainloop()