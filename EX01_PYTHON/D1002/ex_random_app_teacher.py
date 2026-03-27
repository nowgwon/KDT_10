## -------------------------------
##       내장 모듈 random 활용
## 
##-------------------------------
import random
##-------------------
## [실습1] 로또 프로그램을 구현하세요.
##          - 숫자 범위 : 1 ~ 45
##          - 추출 숫자 : 6개 중복 x
##          - 조    건 : randit 사용
##-------------------
## [방법 1]
from random import randint

lotto=[]

while True:
    if len(lotto) == 6: break

    num = randint(1,45)
    if num not in lotto:
        lotto.append(num)

print(f'이번주 로또 번호 : {lotto}')

lotto=set()
while True:
    if len(lotto) == 6: break

    lotto.add(randint(1,45))

print(f'이번주 로또 번호 : {lotto}')

from random import sample

print(f'이번주 로또 번호 : {sample(range(1,46),6)} ')