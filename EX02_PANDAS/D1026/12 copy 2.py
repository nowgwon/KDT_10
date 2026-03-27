import pandas as pd
import numpy as np

try:
    # 1. '전기차_데이터완성.csv' 파일을 읽어와서 정확한 컬럼명을 가져옵니다.
    df_ev = pd.read_csv("전기차_데이터완성.csv")
    ev_columns = df_ev.columns.tolist()
    print(f"'전기차_데이터완성.csv' 컬럼명: {ev_columns}")

    # 2. 이전에 작업한 '디젤_자동차_데이터_평균값_완성.csv' 파일을 읽어옵니다.
    df_diesel = pd.read_csv("디젤_자동차_데이터_평균값_완성.csv")
    print(f"\n'디젤_자동차_데이터_평균값_완성.csv' 로드 완료. (총 {len(df_diesel)}건)")

except FileNotFoundError as e:
    print(f"오류: {e}")
    print("필요한 파일이 모두 있는지 확인해주세요. (전기차_데이터완성.csv, 디젤_자동차_데이터_평균값_완성.csv)")
    exit()
except Exception as e:
    print(f"파일을 읽는 중 오류가 발생했습니다: {e}")
    exit()

# 3. 최종 디젤 데이터를 저장할 새 DataFrame 생성
df_final_diesel = pd.DataFrame()

# 4. '전기차_데이터완성'의 컬럼을 기준으로 데이터 재구성
# '모델명' (EV 파일에도 있고, 디젤 파일에도 있음)
if '모델명' in df_diesel.columns:
    df_final_diesel['모델명'] = df_diesel['모델명']

# '제조사' (EV 파일에도 있고, 디젤 파일에도 있음)
if '제조사' in df_diesel.columns:
    df_final_diesel['제조사'] = df_diesel['제조사']

# '유종' (EV 파일에도 있고, 디젤 파일에도 있음)
if '유종' in df_diesel.columns:
    df_final_diesel['유종'] = df_diesel['유종']
else:
    df_final_diesel['유종'] = '디젤' # 혹시 컬럼이 없다면 '디젤'로 채움

# '배기량' (EV 파일에 있음, 디젤 파일에 없음)
# 디젤차는 배기량이 있지만, 원본 에너지 공단 파일에 정보가 없었으므로 NaN으로 채웁니다.
df_final_diesel['배기량'] = np.nan

# '복합연비' (EV 파일에도 있고, 디젤 파일에도 있음)
if '복합연비' in df_diesel.columns:
    df_final_diesel['복합연비'] = df_diesel['복합연비']

# '등급' (EV 파일에도 있고, 디젤 파일에도 있음)
if '등급' in df_diesel.columns:
    df_final_diesel['등급'] = df_diesel['등급']

# '평균주행거리(km)' (EV 파일에 있음, 디젤 파일에 없음)
# 1년 유지비 계산의 기준값이므로, EV 파일의 기준값(예: 15000)을 상수로 넣어줍니다.
df_final_diesel['평균주행거리(km)'] = 15000

# '전비(km/kWh)' (EV 파일에 있음, 디젤 파일에 없음)
# 디젤 차량에는 해당 없는 값이므로 NaN으로 채웁니다.
df_final_diesel['전비(km/kWh)'] = np.nan

# '에너지단가(원/kWh)' (EV 파일에 있음, 디젤 파일에 없음)
# 디젤 차량에는 해당 없는 값이므로 NaN으로 채웁니다. (디젤 단가는 원/L 이므로)
df_final_diesel['에너지단가(원/kWh)'] = np.nan

# '1년 유지비(원)' (EV 파일에 있음, 디젤 파일에 없음)
# EV 파일의 '1년 유지비'는 전비를 기준으로 계산된 값입니다.
# 디젤은 계산 방식이 다르므로, 컬럼만 맞추고 값은 NaN으로 채웁니다.
df_final_diesel['1년 유지비(원)'] = np.nan

# 5. '전기차_데이터완성'의 컬럼 순서(사용자가 요청한 주요 컬럼)에 맞게 재정렬
final_column_order = [
    '모델명',
    '제조사',
    '유종',
    '배기량',
    '복합연비',
    '등급',
    '평균주행거리(km)',
    '전비(km/kWh)',
    '에너지단가(원/kWh)',
    '1년 유지비(원)'
]

# 위에서 정의한 final_column_order에 따라 컬럼을 선택합니다.
df_final_diesel = df_final_diesel[final_column_order]

print("\n--- '전기차_데이터완성' 컬럼 형식에 맞게 디젤 데이터 조정 완료 ---")
print(df_final_diesel.head())

# 6. 새 파일로 저장
output_filename = "디젤_자동차_데이터_EV컬럼적용_완성.csv"
df_final_diesel.to_csv(output_filename, index=False, encoding='utf-8-sig')

print(f"\n성공적으로 '{output_filename}' 파일을 생성했습니다.")