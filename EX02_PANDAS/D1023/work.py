import random

menu = ['짜장', '짬뽕', '해물짬뽕', '볶음밥', '야끼우동', '탕수육']

def magic_soragodong():
    return random.choice(menu)

print("오늘의 점심 메뉴는??????")

while True:
    signal = input("👉 'ㄱㄱ' 입력하면 메뉴 추천, 'q' 입력하면 종료: ").strip()
    
    if signal == 'ㄱㄱ':
        print(f" 오늘의 점심은 『{magic_soragodong()}』 입니다!\n")
    elif signal.lower() == 'q':
        print("맛점")
        break
    else:
        print("❗️잘못된 입력이에요. 'ㄱㄱ' 또는 'q'만 입력하세요.\n")
