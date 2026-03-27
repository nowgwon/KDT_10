import pandas as pd
import numpy as np
import re  # 모델명 패턴 찾기

# --- 1. 파일 불러오기 ---
try:
    # 1단계에서 만든 파일과 전기차 파일을 불러옵니다.
    df_diesel = pd.read_csv("only_diesel_cars.csv")
    df_ev = pd.read_csv("전기차_데이터완성.csv")
    
    print(f"'only_diesel_cars.csv' 원본 row 개수: {len(df_diesel)}")

except FileNotFoundError as e:
    print(f"오류: {e.filename} 파일을 찾을 수 없습니다.")
    print("1단계 코드가 먼저 실행되었는지, 전기차 파일이 같은 폴더에 있는지 확인하세요.")
    exit() # 파일 없으면 중단

# --- 2. 디젤 데이터 전처리 (그룹화를 위한 컬럼 추출) ---
df_diesel['배기량'] = df_diesel['모델명'].str.extract(r'(\d\.\d)').astype(float) * 1000
df_diesel['배기량'] = df_diesel['배기량'].astype('Int64')

df_diesel['년도'] = '20' + df_diesel['모델명'].str.extract(r'\((\d{2})\)')[0]
df_diesel['년도'] = pd.to_numeric(df_diesel['년도'], errors='coerce').astype('Int64')

df_diesel['기본모델명'] = df_diesel['모델명'].str.extract(r'^(.*?(?:디젤|diesel|crdi))', flags=re.IGNORECASE)[0]
df_diesel['기본모델명'] = df_diesel['기본모델명'].str.strip()
df_diesel['기본모델명'] = df_diesel['기본모델명'].fillna(df_diesel['모델명'].str.split(' ').str[0])

# --- 3. 모델별로 그룹화 (타이어 크기 등 퉁치기) ---
# 🚨🚨🚨 오류 수정된 부분 🚨🚨🚨
# '복합_연비'의 평균을 계산하고, 결과 컬럼 이름을 '복합연비'(언더바 없음)로 지정합니다.
df_agg = df_diesel.groupby('기본모델명').agg(
    복합연비=('복합_연비', 'mean'),  # <--- 이 부분이 수정되었습니다.
    제조사=('제조(수입사)', 'first'),
    유종=('연료구분', 'first'),
    등급=('등급', 'first'),
    년도=('년도', 'median'),
    배기량=('배기량', 'first')
).reset_index()

df_agg = df_agg.rename(columns={'기본모델명': '모델명'})
df_agg['년도'] = df_agg['년도'].astype('Int64')

print(f"\n그룹화 후 row 개수: {len(df_agg)}")

# --- 4. '전기차_데이터완성' 컬럼에 맞춰주기 ---
AVG_MILEAGE_KM = 15000
DIESEL_PRICE_PER_LITER = 1550  # 디젤 L당 1550원으로 가정

# '복합연비' 컬럼을 사용 (이제 오류 없음)
df_agg['1년 유지비(원)'] = (AVG_MILEAGE_KM / df_agg['복합연비']) * DIESEL_PRICE_PER_LITER
df_agg['1년 유지비(원)'] = df_agg['1년 유지비(원)'].round().astype('Int64')

df_agg['평균주행거리(km)'] = AVG_MILEAGE_KM
df_agg['전비(km/kWh)'] = pd.NA
df_agg['에너지단가(원/kWh)'] = pd.NA
df_agg['순번'] = df_agg.index + 1

# 전기차 파일의 컬럼 순서대로 맞추기
final_columns_order = df_ev.columns.tolist()
final_diesel_df = df_agg[final_columns_order]

# --- 5. 최종 결과 저장 ---
output_filename = "diesel_cars_formatted_and_grouped.csv" # <- 이것이 최종 파일입니다.
final_diesel_df.to_csv(output_filename, index=False, encoding='utf-8-sig')

print(f"\n--- 2단계 완료 (최종) ---")
print(f"'{output_filename}' 파일로 저장되었습니다.")
print("\n--- 최종 데이터 상위 5개 행 ---")
print(final_diesel_df.head())