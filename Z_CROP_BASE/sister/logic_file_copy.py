## ================================================================
## 모듈 로딩
## ================================================================
import os
import cv2


## ================================================================
## 영상 업로드
## ================================================================
def load_video(path):
    return cv2.VideoCapture(path)


## ================================================================
## 영상 재생
## ================================================================
def start_video(timer):
    timer.start(33)  # 약 1000ms/33ms= 30fps


## ================================================================
## x, y좌표 반환
## ================================================================
def _map_label_point_to_frame(px, py, frame_w, frame_h, label_w, label_h):
    """
    QLabel에 이미지를 '비율 유지(KeepAspectRatio)'로 띄웠을 때 생기는 
    검은 여백(offset)을 계산하여, 사용자가 클릭한 좌표(px, py)를 
    실제 원본 영상의 좌표(fx, fy)로 변환합니다.
    """
    
    # 0. 방어 코드: 영상이나 라벨 크기가 0이면 계산 불가
    if frame_w <= 0 or frame_h <= 0 or label_w <= 0 or label_h <= 0:
        return 0, 0

    # 1. 축소/확대 비율(Scale) 찾기
    # 가로 비율과 세로 비율 중 더 많이 줄어든 쪽을 기준으로 삼아야 영상이 잘리지 않습니다.
    scale = min(label_w / frame_w, label_h / frame_h)
    
    # 2. 화면에 실제로 표시되고 있는 영상의 크기 계산 (여백 제외)
    disp_w = frame_w * scale
    disp_h = frame_h * scale

    # 3. 검은 여백(Offset)의 크기 계산
    # 전체 라벨 크기에서 실제 영상 크기를 뺀 후 반으로 나누면 한쪽 여백의 크기가 나옵니다.
    off_x = (label_w - disp_w) / 2.0  # 왼쪽 검은 여백 너비
    off_y = (label_h - disp_h) / 2.0  # 위쪽 검은 여백 높이

    # 4. 여백 보정 및 1차 제한 (Clamp)
    # 클릭 좌표(px)에서 여백(off_x)을 빼서 영상 시작점을 0으로 만듭니다.
    # 만약 여백을 클릭했다면 0보다 작거나 실제 표시 크기보다 클 수 있으므로 범위를 제한합니다.
    x = min(max(px - off_x, 0.0), disp_w)
    y = min(max(py - off_y, 0.0), disp_h)

    # 5. 원본 좌표로 복구 (Scaling back)
    # 화면상의 좌표를 아까 계산한 비율(scale)로 나누어 원본 영상 해상도 위치로 되돌립니다.
    fx = int(x / scale)
    fy = int(y / scale)

    # 6. 최종 안전장치 (Frame Boundary Clamp)
    # 계산된 좌표가 원본 영상의 최대 크기(너비-1, 높이-1)를 벗어나지 않도록 최종 고정합니다.
    fx = max(0, min(frame_w - 1, fx))
    fy = max(0, min(frame_h - 1, fy))

    return fx, fy

def calc_roi_from_label(drag_start, drag_end, frame_shape, label_size):
    """
    drag_start/drag_end는 QPoint
    frame_shape: (h, w, c)
    label_size: (lw, lh)
    return: (fx1, fy1, fx2, fy2) with fx1<fx2, fy1<fy2
    """
    h, w, _ = frame_shape
    lw, lh = label_size

    p1x, p1y = drag_start.x(), drag_start.y()
    p2x, p2y = drag_end.x(), drag_end.y()

    fx1, fy1 = _map_label_point_to_frame(p1x, p1y, w, h, lw, lh)
    fx2, fy2 = _map_label_point_to_frame(p2x, p2y, w, h, lw, lh)

    x1, x2 = sorted([fx1, fx2])
    y1, y2 = sorted([fy1, fy2])

    return x1, y1, x2, y2


def crop_frame(frame, roi):
    fx1, fy1, fx2, fy2 = roi
    return frame[fy1:fy2, fx1:fx2]


def save_roi_image(roi_img, save_dir, base_name, index):
    os.makedirs(save_dir, exist_ok=True)
    filename = os.path.join(save_dir, f"{base_name}_{index:03d}.bmp")

    ok = cv2.imwrite(filename, cv2.cvtColor(roi_img, cv2.COLOR_RGB2BGR))
    return ok, filename
