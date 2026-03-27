import tkinter
#==================== 변수 3개
first_num = 0
operator = ""
is_new_number = True
#+=====================
def button_click(value):
    global first_num, operator, is_new_number

    current_text = display_var.get()

    if value == 'C':
        display_var.set("0")
        first_num = 0
        operator = ""
        is_new_number = True 

    elif value in ['+', '-', '*', '/']:
        if not is_new_number and operator: # (is_new_number false = 예: 화면에 5가 표시된 상태)
            try:                                # (operator는 값이 이미 들어가 있는 상태 )
                second_num = float(current_text)
                
                if operator == '+': result = first_num + second_num
                elif operator == '-': result = first_num - second_num
                elif operator == '*': result = first_num * second_num
                elif operator == '/': result = first_num / second_num
                
                if result.is_integer():     
                    display_var.set(str(int(result)))   #정수
                else:
                    display_var.set(str(round(result, 5)))  #정수가 아니면
                
                first_num = float(display_var.get())  ## 화면 숫자를 가져와 덮어씌운다
            except:
                display_var.set("0")
                first_num = 0
        else:
            try:
                first_num = float(current_text)
            except:
                display_var.set("0")

        operator = value
        is_new_number = True
        
    elif value == '=':
        if not operator:
            return

        try:
            second_num = float(current_text)
            
            if operator == '+': result = first_num + second_num
            elif operator == '-': result = first_num - second_num
            elif operator == '*': result = first_num * second_num
            elif operator == '/': result = first_num / second_num
            
            if result.is_integer():
                display_var.set(str(int(result)))
            else:
                display_var.set(str(round(result, 5)))
        
        except:
            display_var.set("0")

            
        operator = ""
        is_new_number = True

    else:
        if is_new_number or current_text == "0" or current_text == "Error":
             display_var.set(value)
             is_new_number = False
        else:
             display_var.set(current_text + value)
###
window=tkinter.Tk()
window.title("** 계산기 **")
window.geometry("400x500")
window.resizable(False, False)
WEIGHTS = (2, 1, 1, 1, 1) # 젤 윗칸 2
###
display_var = tkinter.StringVar()
display_var.set("0")
#### 입력창
resultLB = tkinter.Label(window, textvariable=display_var, font=("Arial", 32, "bold"), anchor='e', bg="white", padx=10)
####
b1=tkinter.Button(window, text="7", bg='white', font=("Arial", 18), command=lambda: button_click('7'))
b2=tkinter.Button(window, text="8", bg='white', font=("Arial", 18),command=lambda: button_click('8'))
b3=tkinter.Button(window, text="9", bg='white', font=("Arial", 18),command=lambda: button_click('9'))
b4=tkinter.Button(window, text="+", bg='white', font=("Arial", 18),command=lambda: button_click('+'))
b5=tkinter.Button(window, text="4", bg='white',font=("Arial", 18), command=lambda: button_click('4'))
b6=tkinter.Button(window, text="5", bg='white',font=("Arial", 18), command=lambda: button_click('5'))
b7=tkinter.Button(window, text="6", bg='white', font=("Arial", 18),command=lambda: button_click('6'))
b8=tkinter.Button(window, text="-", bg='white', font=("Arial", 18),command=lambda: button_click('-'))
b9=tkinter.Button(window, text="1", bg='white', font=("Arial", 18),command=lambda: button_click('1'))
b10=tkinter.Button(window, text="2", bg='white', font=("Arial", 18),command=lambda: button_click('2'))
b11=tkinter.Button(window, text="3", bg='white', font=("Arial", 18),command=lambda: button_click('3'))
b12=tkinter.Button(window, text="X", bg='white', font=("Arial", 18),command=lambda: button_click('*'))
b13=tkinter.Button(window, text="C", bg='white',font=("Arial", 18), command=lambda: button_click('C'))
b14=tkinter.Button(window, text="0", bg='white', font=("Arial", 18),command=lambda: button_click('0'))
b15=tkinter.Button(window, text="=", bg='white', font=("Arial", 18),command=lambda: button_click('='))
b16=tkinter.Button(window, text="÷", bg='white', font=("Arial", 18),command=lambda: button_click('/'))

b1.grid(row=1, column=0, sticky='nsew')
b2.grid(row=1, column=1, sticky='nsew')
b3.grid(row=1, column=2, sticky='nsew')
b4.grid(row=1, column=3, sticky='nsew')
b5.grid(row=2, column=0, sticky='nsew')
b6.grid(row=2, column=1, sticky='nsew')
b7.grid(row=2, column=2, sticky='nsew')
b8.grid(row=2, column=3, sticky='nsew')
b9.grid(row=3, column=0, sticky='nsew')
b10.grid(row=3, column=1, sticky='nsew')
b11.grid(row=3, column=2, sticky='nsew')
b12.grid(row=3, column=3, sticky='nsew')
b13.grid(row=4, column=0, sticky='nsew')
b14.grid(row=4, column=1, sticky='nsew')
b15.grid(row=4, column=2, sticky='nsew')
b16.grid(row=4, column=3, sticky='nsew')
resultLB.grid(row=0, column=0, columnspan=4, sticky='nsew')
########
for i in range(5): #가로
    window.grid_rowconfigure(i, weight=WEIGHTS[i])
for i in range(4): #세로
    window.grid_columnconfigure(i, weight=1)

window.mainloop()

