import os
import glob
from collections import Counter

def analyze_and_clean_dataset(lbl_dir, img_dir, delete_mode=False):
    txt_files = glob.glob(os.path.join(lbl_dir, "*.txt"))
    
    if not txt_files:
        print(f"❌ '{lbl_dir}' 폴더에 txt 파일이 없습니다.")
        return

    total_classes = Counter()
    only_zero_files = []

    print("🔍 데이터 분석을 시작합니다...\n")

    # 1. 모든 txt 파일을 돌면서 통계 조사
    for txt_path in txt_files:
        with open(txt_path, 'r', encoding='utf-8') as f:
            lines = f.readlines()
        
        if not lines: # 빈 파일 무시
            continue
            
        classes_in_file = set()
        for line in lines:
            parts = line.strip().split()
            if parts:
                cls_id = int(parts[0])
                total_classes[cls_id] += 1
                classes_in_file.add(cls_id)
                
        # 💡 핵심: 오직 '0번(승용차)'만 있는 파일인지 판별
        if len(classes_in_file) == 1 and 0 in classes_in_file:
            only_zero_files.append(txt_path)

    # 2. 통계 출력
    print("📊 [현재 데이터 클래스 바운딩 박스 개수]")
    for cls_id, count in sorted(total_classes.items()):
        class_name = "승용차" if cls_id == 0 else ("버스" if cls_id == 1 else ("트럭" if cls_id == 2 else ("가려진 승용차" if cls_id == 3 else "가려진 대형차")))
        print(f" - 클래스 {cls_id} ({class_name}): {count}개")

    print(f"\n🚗 오직 '0(승용차)'만 있는 파일 세트: 총 {len(only_zero_files)}개")
    print(f"전체 파일 {len(txt_files)}개 중 {round((len(only_zero_files)/len(txt_files))*100, 1)}% 차지")
    print("-" * 40)

    # 3. 삭제 모드 작동
    if delete_mode:
        print("🗑️ '0만 있는 파일' 삭제를 시작합니다...")
        deleted_count = 0
        
        for txt_path in only_zero_files:
            # 짝꿍인 이미지 파일 경로 찾기
            base_name = os.path.splitext(os.path.basename(txt_path))[0]
            img_path = os.path.join(img_dir, f"{base_name}.jpg")
            
            try:
                # 텍스트 파일 삭제
                os.remove(txt_path)
                # 이미지 파일도 세트로 삭제 (매우 중요!)
                if os.path.exists(img_path):
                    os.remove(img_path)
                deleted_count += 1
            except Exception as e:
                print(f"삭제 에러 ({base_name}): {e}")
                
        print(f"✅ 총 {deleted_count}세트의 승용차 전용 파일이 성공적으로 삭제되었습니다!")
    else:
        print("💡 현재는 [단순 통계 확인 모드]입니다. 실제 파일은 삭제되지 않았습니다.")
        print("삭제를 원하시면 코드 맨 아래의 delete_mode를 True로 변경하세요.")

if __name__ == "__main__":
    LBL_DIR = "./dataset/labels/train"
    IMG_DIR = "./dataset/images/train"
    
    # ⚠️ 1단계: 일단 False로 두고 통계만 먼저 확인하세요!
    # ⚠️ 2단계: 비율을 보고 지워도 되겠다 싶으면 True로 바꾸고 다시 실행하세요!
    analyze_and_clean_dataset(LBL_DIR, IMG_DIR, delete_mode=False)