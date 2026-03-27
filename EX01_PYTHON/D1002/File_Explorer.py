## ----------------------------------------------
## [실습]
## ----------------------------------------------
## 프로그램 : File_Explorer
## 주요기능 : Windows의 탐색기 기능
##   - 특정 폴더 아래 : 파일, 폴더 목록 출력
##   - 특정 폴더 선택 : 파일, 폴더 목록 출력
#           파일 선택 : 크기, 생성일자 
##   - 상위 폴더 이동 : 상위 폴더의 목록 출력
##  실행화면 : 바탕화면의 목록들
## ---------------------------------------------
import os

def printMenu():
    print(f'{"선택":~^10}')
    print(f'{"1. 현재 위치":<12}')
    print(f'{"2. 현재 위치 파일 목록":<12}')
    print(f'{"3. 위치 변경":<12}')
    print(f'{"4. 파일 크기, 생성일자 시간 출력":<12}')
    print(f'{"5. 상위 폴더 이동":<12}')
    print(f'{"X. 종  료":<14}')
    print(f'{"":~^12}')

def filelist():
    """현재 위치의 파일과 폴더 목록을 구분하여 출력합니다."""
    print("\n--- 현재 위치 목록 ---")
    try:
        # 1. 먼저 현재 폴더의 모든 목록을 리스트로 가져옵니다.
        items = os.listdir('.') # '.'은 현재 디렉토리를 의미합니다.

        if not items:
            print("폴더가 비어있습니다.")
            return

        # 2. 반복문을 사용해 목록의 각 항목(item)을 하나씩 꺼내어 확인합니다.
        for item in items:
            # 3. os.path.isdir(item)으로 폴더인지 파일인지 구분하여 출력합니다.
            if os.path.isdir(item):
                print(f"[폴더] {item}")
            else:
                print(f"[파일] {item}")

    except Exception as e:
        print(f"목록을 불러오는 중 오류가 발생했습니다: {e}")
    finally:
        print("----------------------")

def wherefile():
        try:
            where=input()
            os.chdir(where)
        except:
            print("존재하지 않는 파일/경로입니다.")

def file_size():
    FILE_NAME=input("파일 이름을 입력하시오 : ")
    file_size = os.path.getsize(FILE_NAME)
    ftime=os.path.getctime(FILE_NAME) 
    print('File Size:', file_size, 'bytes')
    print('1970년 1월 1일 0시 0분 0초 이후로',ftime,'초가 지났습니다')

os.chdir("C:/Users/wornj/Desktop")

while True:
    # 메뉴 출력
    printMenu()
    cmd = input("선택 : ")

    # 종료 체크 및 처리
    if cmd in ['X', 'x']: 
        break
    elif cmd== '1':
        print(f'현재 위치 : {os.getcwd()}')
    elif cmd== '2':
        filelist()
    elif cmd== '3':
        print(f'현재 위치 : {os.getcwd()}')
        print(f'이동할 경로를 입력하십시오 : ', end="")
        wherefile()
    elif cmd== '4':
        filelist()
        file_size()
    elif cmd== '5':
        os.chdir('..')
        print(f'현재 위치 : {os.getcwd()}')
    else:
        print("존재하지 않는 항목입니다.")