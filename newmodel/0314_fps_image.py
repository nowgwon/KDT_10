import cv2
import time
import os
import numpy as np
from ultralytics import RTDETR

# ==========================================
# 💡 [설정] 비교할 모델 경로 및 파라미터
# ==========================================
MODEL_B_PATH = 'rtdetr-x.pt'  # 비교할 원본 모델
VIDEO_PATH = './10m/0313_1.mp4'

OUTPUT_DIR = './model_com_0313_fps/'
os.makedirs(OUTPUT_DIR, exist_ok=True)

CONF_VAL = 0.4
IOU_VAL = 0.1

COLOR_ROI_LINE = (0, 0, 255) # 빨간색 점선

# ==========================================
# 💡 [핵심] 스위치형 통합 필터링 함수
# ==========================================
def process_and_filter_boxes(boxes_data, left_limit, allowed_classes=None, use_aspect_ratio=False, use_pacman=False, overlap_threshold=0.6):
    valid_items = []
    
    for data in boxes_data:
        x1, y1, x2, y2, conf, cls = data
        cls = int(cls)
        
        # [1] 클래스 필터링 
        if allowed_classes is not None and cls not in allowed_classes:
            continue
            
        # [2] ROI 40% 필터링 
        cx = (x1 + x2) / 2.0
        if cx > left_limit:
            continue
            
        # [3] 종횡비 필터링 
        w = x2 - x1
        h = y2 - y1
        if h == 0: continue
        
        if use_aspect_ratio:
            aspect_ratio = w / h
            if not (0.3 <= aspect_ratio <= 3.5):
                continue
            
        area = w * h
        valid_items.append({'box': [int(x1), int(y1), int(x2), int(y2)], 'area': area})
        
    # [4] 팩맨(Swallowed) 알고리즘 
    if use_pacman:
        valid_items.sort(key=lambda x: x['area'], reverse=True)
        surviving_boxes = []
        
        for item in valid_items:
            box = item['box']
            area = item['area']
            is_swallowed = False
            
            for s_box in surviving_boxes:
                ix1, iy1 = max(box[0], s_box[0]), max(box[1], s_box[1])
                ix2, iy2 = min(box[2], s_box[2]), min(box[3], s_box[3])
                
                if ix2 > ix1 and iy2 > iy1:
                    inter_area = (ix2 - ix1) * (iy2 - iy1)
                    if area > 0 and (inter_area / area) >= overlap_threshold:
                        is_swallowed = True
                        break
                        
            if not is_swallowed:
                surviving_boxes.append(box)
        return surviving_boxes
    
    else:
        return [item['box'] for item in valid_items]

# ==========================================
# 💡 메인 렌더링 함수
# ==========================================
def save_visual_benchmark(model_name, model_path, video_path, output_filename, color, allowed_classes, use_aspect_ratio, use_pacman):
    print(f"\n🚀 [{model_name}] 추론 및 렌더링 시작... ({output_filename})")
    model = RTDETR(model_path)
    cap = cv2.VideoCapture(video_path)
    
    if not cap.isOpened():
        print(f"❌ 영상을 불러올 수 없습니다: {video_path}")
        return 0

    width = int(cap.get(cv2.CAP_PROP_FRAME_WIDTH))
    height = int(cap.get(cv2.CAP_PROP_FRAME_HEIGHT))
    video_fps = cap.get(cv2.CAP_PROP_FPS)
    roi_limit = int(width * 0.4) 

    fourcc = cv2.VideoWriter_fourcc(*'mp4v')
    out_path = os.path.join(OUTPUT_DIR, output_filename)
    out = cv2.VideoWriter(out_path, fourcc, video_fps, (width, height))

    frame_count = 0
    total_inference_time = 0.0 

    while cap.isOpened():
        ret, frame = cap.read()
        if not ret: break

        start_time = time.perf_counter()
        results = model.predict(frame, conf=CONF_VAL, iou=IOU_VAL, verbose=False)
        end_time = time.perf_counter()

        inference_time = end_time - start_time
        total_inference_time += inference_time
        fps = 1.0 / inference_time if inference_time > 0 else 0

        if len(results[0].boxes) > 0:
            boxes_data = results[0].boxes.data.cpu().numpy()
            
            final_boxes = process_and_filter_boxes(
                boxes_data, 
                roi_limit, 
                allowed_classes=allowed_classes,
                use_aspect_ratio=use_aspect_ratio,
                use_pacman=use_pacman
            )
            
            for box in final_boxes:
                x1, y1, x2, y2 = box
                cv2.rectangle(frame, (x1, y1), (x2, y2), color, 3)

        for y in range(0, height, 30):
            cv2.line(frame, (roi_limit, y), (roi_limit, y + 15), COLOR_ROI_LINE, 2)
        cv2.putText(frame, "ROI 40%", (roi_limit + 10, 30), cv2.FONT_HERSHEY_SIMPLEX, 1, COLOR_ROI_LINE, 2)

        text = f"[{model_name}] FPS: {fps:.1f}"
        cv2.putText(frame, text, (30, 60), cv2.FONT_HERSHEY_SIMPLEX, 1.5, (0, 0, 0), 5)
        cv2.putText(frame, text, (30, 60), cv2.FONT_HERSHEY_SIMPLEX, 1.5, color, 3)

        out.write(frame)
        frame_count += 1

        if frame_count % 100 == 0:
            print(f"   🔥 처리 중... {frame_count} 프레임 완료")

    cap.release()
    out.release()
    
    avg_fps = frame_count / total_inference_time if total_inference_time > 0 else 0
    print(f"📊 [{model_name}] 평균 FPS: {avg_fps:.2f} FPS")
    
    return avg_fps

def main():
    print("🎬 === RTDETR-X 단독 성능 테스트 시작 ===")
    
    # RTDETR-X: 클래스 2, 5, 7 / 종횡비 ON / 팩맨 OFF 만 단독 실행!
    fps_b = save_visual_benchmark(
        model_name="RTDETR-X Baseline", 
        model_path=MODEL_B_PATH, 
        video_path=VIDEO_PATH, 
        output_filename="fps_test_rtdetr_x_standalone.mp4", 
        color=(0, 165, 255), 
        allowed_classes=[2, 5, 7],
        use_aspect_ratio=True,
        use_pacman=False
    )

    print("\n🏆 === 최종 평균 FPS 결과 ===")
    print(f"✔️ 비교 모델 (RTDETR-X 단독 실행) : {fps_b:.2f} FPS")

if __name__ == "__main__":
    main()