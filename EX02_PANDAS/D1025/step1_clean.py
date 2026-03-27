import pandas as pd
import numpy as np
import re # 모델명 분석을 위해 import

# 1. 파일 이름 정의
# --- (이 2개 파일이 폴더에 있어야 합니다) ---
file_name = "[한국에너지공단] 자동차 연비표시제도 정보.xlsx - sheet.csv"
ref_file = "전기차_데이터완성.csv" # 컬럼 순서 참고용
# -------------------------------------

# --- (이 파일을 새로 생성할 것입니다) ---
output_file = "한국에너지공단_연비정보_cleaned.csv" 
# -------------------------------------

try:
    # 2. 파일 읽기
    df = pd.read_csv(file_name)
    df_ref = pd.read_csv(ref_file)
    
    print(f"--- 원본 '{file_name}' 파일 정리 시작 ---")

    # 3. 불필요한 빈 컬럼 제거 (Unnamed: 6, Unnamed: 9)
    # errors='ignore'는 해당 컬럼이 없어도 오류 없이 넘어가게 해줍니다.
    df = df.drop(columns=['Unnamed: 6', 'Unnamed: 9'], errors='ignore')

    # 4. 연비 관련 컬럼을 숫자로 변환
    df['복합연비'] = pd.to_numeric(df['복합연비'], errors='coerce')
    df['고속도로연비'] = pd.to_numeric(df['고속도로연비'], errors='coerce')
    df['도심연비'] = pd.to_numeric(df['도심연비'], errors='coerce')
    df['1회충전주행거리'] = pd.to_numeric(df['1회충전주행거리'], errors='coerce')

    # 5. '등급' 컬럼 정리 (숫자 등급 외의 값 'NaN' 처리)
    grades_to_remove = ['고속', '저속', '중속', '초소형']
    df['등급'] = df['등급'].replace(grades_to_remove, np.nan)

    # 6. '유종' 컬럼 빈 값 채우기 (모델명 기반으로 유추)
    print(f"'유종' 컬럼 빈 값 채우기 시작 (원본: {df['유종'].count()}개)")
    
    # 1순위: 전기 (1회충전주행거리 값이 있는 경우)
    cond_electric = (df['유종'].isna()) & (df['1회충전주행거리'].notna()) & (df['1회충전주행거리'] > 0)
    df.loc[cond_electric, '유종'] = '전기'
    
    # 2순위: 하이브리드 (모델명에 '하이브리드' 포함)
    cond_hybrid = (df['유종'].isna()) & (df['모델명'].str.contains('하이브리드', na=False, case=False))
    df.loc[cond_hybrid, '유종'] = '하이브리드'
    
    # 3순위: 경유 (모델명에 '디젤', 'diesel', 'crdi' 포함)
    cond_diesel = (df['유종'].isna()) & (df['모델명'].str.contains('디젤|diesel|crdi', na=False, case=False))
    df.loc[cond_diesel, '유종'] = '경유'
    
    # 4순위: LPG (모델명에 'LPG', 'LPI' 포함)
    cond_lpg = (df['유종'].isna()) & (df['모델명'].str.contains('LPG|LPI', na=False, case=False))
    df.loc[cond_lpg, '유종'] = 'LPG'
    
    # 5순위: 휘발유 (모델명에 '가솔린', 'GDI', 'MPI', 'T-GDI' 포함)
    cond_gasoline = (df['유종'].isna()) & (df['모델명'].str.contains('가솔린|GDI|MPI|T-GDI', na=False, case=False))
    df.loc[cond_gasoline, '유종'] = '휘발유'

    print(f"'유종' 컬럼 정리 완료 (최종: {df['유종'].count()}개)")

    # 7. '전기차_데이터완성' 컬럼 순서 참고하여 정리
    ref_columns = df_ref.columns.tolist()
    present_ref_columns = [col for col in ref_columns if col in df.columns]
    other_columns = [col for col in df.columns if col not in present_ref_columns]
    final_columns_order = present_ref_columns + other_columns
    df_cleaned = df[final_columns_order]

    # 8. 정리된 파일(클린 파일) 저장
    df_cleaned.to_csv(output_file, index=False, encoding='utf-8-sig')
    
    print(f"\n--- 1단계 완료 ---")
    print(f"정리된 파일이 '{output_file}'로 저장되었습니다.")
    print("\n--- 정리된 데이터 상위 5개 행 ---")
    print(df_cleaned.head())

except FileNotFoundError as e:
    print(f"오류: 파일을 찾을 수 없습니다. {e.filename}")
    print("원본 파일('[한국에너지공단]...' and '전기차_데이터완성.csv')이 같은 폴더에 있는지 확인하세요.")
except Exception as e:
    print(f"파일을 읽는 중 오류가 발생했습니다: {e}")