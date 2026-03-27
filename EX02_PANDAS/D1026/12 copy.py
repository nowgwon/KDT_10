import pandas as pd
import numpy as np
import re # 정규표현식 라이브러리 (모델명 정제에 사용)

def clean_and_group_diesel_data(input_file, output_file):
    """
    디젤 데이터 파일을 읽어 모델명을 정제하고,
    동일 차종의 연비 평균을 계산하여 새 파일로 저장합니다.

    :param input_file: '디젤_자동차_데이터_완성.csv' 파일 경로
    :param output_file: '디젤_자동차_데이터_평균값_완성.csv' 저장 경로
    """
    
    # --- 1. 파일 불러오기 ---
    try:
        df_diesel = pd.read_csv(input_file)
        print(f"'{input_file}' 파일 로드 완료. (총 {len(df_diesel)}건)")
    except FileNotFoundError:
        print(f"오류: '{input_file}' 파일을 찾을 수 없습니다.")
        print("이전 단계에서 이 파일이 생성되었는지 확인해주세요.")
        return
    except Exception as e:
        print(f"파일을 읽는 중 오류가 발생했습니다: {e}")
        return

    # --- 2. 연비 관련 컬럼을 숫자형으로 변환 ---
    # errors='coerce'는 변환 중 오류가 발생하는 값(예: '-')을 NaN(결측치)으로 변경합니다.
    df_diesel['복합연비'] = pd.to_numeric(df_diesel['복합연비'], errors='coerce')
    df_diesel['도심_연비'] = pd.to_numeric(df_diesel['도심_연비'], errors='coerce')
    df_diesel['고속도로_연비'] = pd.to_numeric(df_diesel['고속도로_연비'], errors='coerce')
    print("연비 컬럼 숫자형 변환 완료.")

    # --- 3. '기본 모델명' 생성 (옵션 정보 제거) ---
    
    def clean_model_name(name):
        """모델명에서 타이어, 인승, 연식 등 옵션을 제거하는 함수"""
        
        # 1. 괄호와 그 안의 내용 제거 (예: (22), (MT), (18인치 타이어))
        name = re.sub(r'\s*\(.*\)', '', str(name))
        
        # 2. 인승 정보 제거 (예: 6인, 5인승, 7인승)
        # \s* : 앞쪽 공백 (0개 이상)
        # \d+ : 숫자 (1개 이상)
        # 인(승)? : '인' 또는 '인승'
        name = re.sub(r'\s*\d+인(승)?', '', name)
        
        # 3. 타이어 정보 제거 (예: 18인치, 20인치타이어, 16" 타이어, 17"")
        # \d+("|\d인치) : 16" 또는 18인치
        # ( 타이어)? : ' 타이어' 문자열 (선택적)
        name = re.sub(r'\s*\d+("|\d인치)( 타이어)?', '', name)
        
        # 4. 불필요한 공백 정리 (연속 공백 -> 단일 공백, 양끝 공백 제거)
        name = re.sub(r'\s+', ' ', name).strip()
        
        return name

    df_diesel['기본 모델명'] = df_diesel['모델명'].apply(clean_model_name)
    print("'기본 모델명' 생성 완료.")

    # --- 4. '기본 모델명' 기준으로 그룹화 및 평균 계산 ---

    # 그룹화 기준: '제조사', '기본 모델명', '차종', '유형'
    # 같은 차라도 '차종'(승용차/화물차)이나 '유형'(다목적형/덤프형)이 다르면 다른 차로 간주
    group_cols = ['제조사', '기본 모델명', '차종', '유형']

    # 집계(aggregation) 작업 정의
    agg_funcs = {
        '복합연비': 'mean',       # 복합연비는 평균값
        '도심_연비': 'mean',       # 도심연비도 평균값
        '고속도로_연비': 'mean',    # 고속도로연비도 평균값
        '등급': 'first'          # 등급은 동일할 것으로 가정하고 첫 번째 값 사용
    }

    # 그룹화 및 집계 실행
    df_grouped = df_diesel.groupby(group_cols).agg(agg_funcs)

    # 평균값은 소수점 둘째 자리까지 반올림
    df_grouped = df_grouped.round(2)

    # 그룹 키(group_cols)를 다시 일반 컬럼으로 변환
    df_grouped = df_grouped.reset_index()

    print(f"그룹화 및 평균 계산 완료. (원본 {len(df_diesel)}건 -> 집계 {len(df_grouped)}건)")

    # --- 5. '전기차_데이터완성' 컬럼 형식에 맞게 조정 ---

    # '유종' 컬럼 추가 및 '디젤' 값 할당
    df_grouped['유종'] = '디젤'

    # '기본 모델명' 컬럼을 최종 '모델명'으로 변경
    df_grouped.rename(columns={'기본 모델명': '모델명'}, inplace=True)

    # '전기차_데이터완성.csv'의 주요 컬럼 순서를 참조하여 컬럼 재정렬
    # (원본 디젤 데이터에만 있던 '차종', '유형' 등 유용한 정보도 함께 포함)
    final_cols = [
        '모델명', 
        '제조사', 
        '유종',
        '차종', 
        '유형', 
        '복합연비', 
        '도심_연비', 
        '고속도로_연비', 
        '등급'
    ]
    
    # 혹시 모를 누락 컬럼 방지를 위해 현재 있는 컬럼만 선택
    final_cols_present = [col for col in final_cols if col in df_grouped.columns]
    df_final = df_grouped[final_cols_present]

    print("컬럼 형식 조정 완료 ('유종' 컬럼 추가 및 순서 변경)")

    # --- 6. 최종 파일로 저장 ---
    try:
        # index=False : CSV에 인덱스(0, 1, 2...) 미포함
        # encoding='utf-8-sig' : Excel에서 한글 깨짐 방지
        df_final.to_csv(output_file, index=False, encoding='utf-8-sig')
        
        print(f"\n성공! '{output_file}' 파일이 생성되었습니다.")
        print("--- 저장된 데이터 (상위 5개) ---")
        print(df_final.head())
        
    except Exception as e:
        print(f"파일을 저장하는 중 오류가 발생했습니다: {e}")


# --- 스크립트 실행 ---
if __name__ == "__main__":
    # 입력 파일 (이전 단계에서 생성됨)
    input_diesel_file = "디젤_자동차_데이터_완성.csv"
    
    # 최종 결과 파일
    output_grouped_file = "디젤_자동차_데이터_평균값_완성.csv"
    
    # 함수 실행
    clean_and_group_diesel_data(input_diesel_file, output_grouped_file)