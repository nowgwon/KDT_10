import pandas as pd

def process_diesel_data(energy_file_path, ev_file_path, output_file_path):
    """
    에너지 공단 데이터에서 디젤 차량을 추출하고,
    전기차 데이터 컬럼을 참조하여 컬럼명을 변경 후 저장합니다.

    :param energy_file_path: 원본 '한국에너지공단' 파일 경로
    :param ev_file_path: 컬럼 참조용 '전기차_데이터완성' 파일 경로
    :param output_file_path: 저장할 '디젤_자동차_데이터_완성' 파일 경로
    """
    
    # --- 1. 파일 불러오기 ---
    try:
        df_energy = pd.read_csv(energy_file_path)
        # '전기차_데이터완성.csv' 파일은 실제 데이터가 필요한 것은 아니지만,
        # 컬럼명을 참조하기 위해 이름을 명시적으로 확인합니다.
        # df_ev = pd.read_csv(ev_file_path)
        # print(f"참조할 컬럼명 (from {ev_file_path}): ['제조사', '복합연비']")
        
        print(f"'{energy_file_path}' 파일 로드 완료. (총 {len(df_energy)}건)")

    except FileNotFoundError as e:
        print(f"오류: 파일을 찾을 수 없습니다. 파일 경로를 확인해주세요. ({e})")
        return
    except Exception as e:
        print(f"파일을 읽는 중 오류가 발생했습니다: {e}")
        return

    # --- 2. '디젤' 차량 데이터 필터링 ---
    # '모델명' 컬럼에 '디젤'이라는 단어가 포함된 모든 행을 선택합니다.
    # na=False는 '모델명'이 비어있는(NaN) 경우 오류를 방지합니다.
    # .copy()를 사용하여 SettingWithCopyWarning을 방지합니다.
    df_diesel = df_energy[df_energy['모델명'].str.contains("디젤", na=False)].copy()

    if df_diesel.empty:
        print("'디젤' 포함 차량을 찾을 수 없습니다.")
        return
        
    print(f"'디젤' 포함 차량 {len(df_diesel)}건 필터링 완료.")

    # --- 3. 컬럼명 변경 ---
    # '전기차_데이터완성.csv' 파일의 컬럼명('제조사', '복합연비')을 기준으로
    # '한국에너지공단' 데이터의 컬럼명을 변경합니다.
    rename_map = {
        '제조(수입사)': '제조사',
        '복합_연비': '복합연비'
    }
    
    df_diesel.rename(columns=rename_map, inplace=True)
    print("컬럼명 변경 완료: ('제조(수입사)' -> '제조사', '복합_연비' -> '복합연비')")

    # --- 4. 새 CSV 파일로 저장 ---
    try:
        # index=False는 DataFrame의 인덱스를 파일에 포함하지 않도록 설정합니다.
        # encoding='utf-8-sig'는 엑셀에서 한글이 깨지지 않도록 BOM을 추가합니다.
        df_diesel.to_csv(output_file_path, index=False, encoding='utf-8-sig')
        
        print(f"\n성공! '{output_file_path}' 파일이 생성되었습니다.")
        print("--- 저장된 데이터 (상위 5개) ---")
        print(df_diesel.head())
        
    except Exception as e:
        print(f"파일을 저장하는 중 오류가 발생했습니다: {e}")


# --- 스크립트 실행 ---
if __name__ == "__main__":
    # 파일 경로 설정
    original_energy_file = "한국에너지공단_자동차 표시연비 정보_20250818.csv"
    reference_ev_file = "전기차_데이터완성.csv"
    output_diesel_file = "디젤_자동차_데이터_완성.csv"
    
    # 함수 실행
    process_diesel_data(original_energy_file, reference_ev_file, output_diesel_file)