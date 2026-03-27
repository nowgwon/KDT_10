## ----------------------------------------------------------------------------
## 파일 입출력 - [1] 파일 읽기
## ----------------------------------------------------------------------------
## - 내장함수 : open()
##  *filepath+filename : 존재하면 파일 열기, 없으면 error 발생
##  * mode : 파일 작업 모드 설정 
##              'r' - 파일 읽기모드
##  * encoding  : 기계어 변환(코드화)위한 기준 테이블
##  * 반환값     : 파일 접근 가능한 객체/주소
## ------------------------------------------------------------------------------
## 전역변수 정의
F_NAME1 = './homework.txt'
F_NAME2 = './message.txt'
F_NAME3 = './data.txt'
F_NAME4 = './data_copy.txt'

def print_file(filename, encode='uft-8'):
    with open(filename, mode='r', encoding=encode) as f:
        print(f.read())

print_file(F_NAME1)
print_file(F_NAME1, 'ansi')

## 
## data.txt 복사해서 data_copy.txt 생성
## 
## 함수기능 : 원본을 복사해서 복사본 파일 생성
## 함수이름 : 
## 매개변수 : 
## 결과반환 : 
def copy_file(originF, copyF, encode='utf-8'):
    ##원본 파일 열기
    with open(originF, mode='r', encoding=encode) as rf:
        # 새로운 파일 열기
        with open(copyF, mode='r', encoding=encode) as wf:
            # 원본 내용 읽어서 새로운 파일에 쓰기
            wf.write(rf.read())

copy_file(F_NAME3, F_NAME4)