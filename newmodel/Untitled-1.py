# %%
from ultralytics import YOLO

# 1. 모델 로드 (자동으로 yolov8n.pt를 다운로드 받습니다)
# v8 Nano 모델 사용
model = YOLO('yolov8n.pt') 

# 2. 추론 (Inference) 실행
# source: 테스트할 영상 파일 이름 (예: test_video.mp4)
# save: 결과 영상 저장 여부
# project: 저장할 상위 폴더
# name: 결과가 저장될 하위 폴더 이름
results = model.predict(
    source='test_video.mp4', 
    save=True, 
    project='runs/detect', 
    name='result_v8',  # 결과가 runs/detect/result_v8 폴더에 저장됨
    verbose=True
)

print("✅ YOLOv8 처리 완료! 'runs/detect/result_v8' 폴더를 확인하세요.")


