import os
import csv

# 3분할 이미지가 있는 폴더 (이름을 가져오기 위함)
IMAGE_DIR = './image/'
OUTPUT_CSV = './make.csv'

def main():
    if not os.path.exists(IMAGE_DIR):
        print(f"❌ 폴더를 찾을 수 없습니다: {IMAGE_DIR}")
        return

    image_files = sorted([f for f in os.listdir(IMAGE_DIR) if f.endswith('.jpg')])
    
    # 엑셀 헤더(첫 줄)
    headers = ["파일 이름", "정답(GT) 개수", 
               "[내 모델] TP (맞춤)", "[내 모델] FP (헛것)", "[내 모델] FN (놓침)", 
               "[X 모델] TP (맞춤)", "[X 모델] FP (헛것)", "[X 모델] FN (놓침)", 
               "📝 비고 (원인 분석)"]

    with open(OUTPUT_CSV, 'w', newline='', encoding='utf-8-sig') as f:
        writer = csv.writer(f)
        writer.writerow(headers)
        
        # 파일 이름만 쫙 채워서 빈 양식 생성
        for img in image_files:
            writer.writerow([img, "", "", "", "", "", "", "", ""])

    print(f"🎉 채점용 엑셀 양식이 준비되었습니다: {OUTPUT_CSV}")
    print("이제 듀얼 모니터 켜시고 폭풍 채점을 시작하세요!")

if __name__ == "__main__":
    main()