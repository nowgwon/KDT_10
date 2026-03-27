##---------------------------------
##           내장 패키지 Calendar/time 활용
##
## - calendar 달력 출력 요일 계싼 윤년 확인
## -time      현재 시각, 포맷팅, 파싱, 시간제어
##----------------------------------------------
## 모듈 로딩
##------------------------------------------------
import calendar
import time

##------------------------------------------------
## [1] 모듈 기본 활용
##_----------------------------------------------
print('\n+++++++++++++++++++++++++++++++++')
print('calendar 모듈'.center(30))
print('\n+++++++++++++++++++++++++++++++++')

##=> 해당 월 달력 출력
print(calendar.month(2025,10), end='\n\n')

##=> 해당 연도 달력 출력
print(calendar.calendar(2025), end='\n\n')

##-> 특정 연/월의 요일 정보 가져오기
##-> (요일 값 : 월=0, 화=1,..., 일=6)
weekday=calendar.weekday(2025,10,2)
print("2025-10-2 요일: ", weekday, end='\n\n')

print("2024년은 윤년?", calendar.isleap(2024))
print("2025년은 윤년?", calendar.isleap(2025), end='\n\n')

# 한달의 주 단위 달력데이터
# 각 주는 [ 월 화 수 목 금 토 일]
## 0은 빈 칸 의미
month_days=calendar.monthcalendar(2025,10)
print("2025년 10월 주별 배열: ", month_days, end='\n\n')

##------------------------------------------------
## [2] time 모듈 활용
## -> UTC : 1970년 1월 1일 0시 0분 0초. 국제 표준
## -> GMT : UTC 전에 사용한 것으로 영국의 그리니찌 사용 
## -> KST : 한국표준시. 동경 135도 기준. UTC보다 9시간 빠름 
##_----------------------------------------------
print('\n+++++++++++++++++++++++++++++++++')
print('time 모듈'.center(30))
print('\n+++++++++++++++++++++++++++++++++')

print("현재 시간 (초): ",time.time())
print("현재 시간 :", time.ctime())
print()

## => 현재시간 구조체
## => 구조체란 관련된 데이터들의 묶음이다.
t= time.localtime()
 #time.struct_time(
 # tm_year=2025, 
 # tm_mon=10, 
 # tm_mday=14, 
 # tm_hour=13, 
 # tm_min=7, 
 # tm_sec=15,
 # tm_wday=1, 
 # tm_yday=287, 
 # tm_isdst=0)
print("현재 시간 구조체:", t)
print()
print("년:",t.tm_year, "월:", t.tm_mon, "일",t.tm_mday)
print()

##==> time을 str로 변환
print("포맷된 시간: ", time.strftime("%Y-%m-%d %H:%M%S", t))
print()

s=  '2025-10-14 13:13:13'
parsed=time.strptime(s, '%Y-%m-%d %H:%M:%S')
print("문자열 -> struct_time:", parsed)
print()

print("3초 대기 중...")
time.sleep(3)
print("다시 실행됨!")