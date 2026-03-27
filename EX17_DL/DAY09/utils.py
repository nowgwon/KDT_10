### ------------------------------------------------------------------ 
## 이미지 관련 공통 기능의 함수
### ------------------------------------------------------------------ 
import torch 
import numpy as np   
import matplotlib.pyplot as plt      
from torch.utils.data import Dataset  

### ------------------------------------------------------------------ 
### 함수기능 : 이미지 데이터의 기본 정보 출력
### 함수이름 : print_info
### 매개변수 : 이미지 데이터 => 타입 Numpy, PIL.Image
### 함수결과 : 없음
### ------------------------------------------------------------------ 
def print_info(imgData):
    if isinstance(imgData, np.ndarray):
        ## Numpy의 ndarray 인스턴스
        print(f'TYPE  : {type(imgData)}')
        print(f'SHAPE : {imgData.shape}')
        print(f'DIM   : {imgData.ndim}D')
        print(f'VALUE : {imgData.min()} ~ {imgData.max()}')
    else:
        ## Pillow의 Image 인스턴스
        print(f'TYPE    : {type(imgData)}')
        print(f'SHAPE   : {imgData.size}')
        print(f'MODE    : {imgData.mode}')
        print(f'FORMAT  : {imgData.format}')
        
### ------------------------------------------------------------------ 
### 함수기능 : 이미지 화면에 시각화
### 함수이름 : print_image
### 매개변수 : 이미지 데이터 => 타입 PIL.Image, 타이틀
### 함수결과 : 없음
### ------------------------------------------------------------------ 
def print_image(imgData, title):
    plt.imshow(imgData)
    plt.title(title)
    plt.show()
    
### ------------------------------------------------------------------ 
### 함수기능 : 여러개 이미지 화면에 시각화
### 함수이름 : print_images
### 매개변수 : 행 수 rows, 열 수 cols
###           이미지 데이터 => 타입 PIL.Image, 타이틀
### 함수결과 : 없음
### ------------------------------------------------------------------ 
def print_images(rows, cols, imgData, title):
    fig, axes = plt.subplots(rows, cols, figsize=(20, 4))
    axes = axes.flatten() if (rows*cols) >1 else [axes]
    for ax, img, title in zip(axes, imgData, title):
        ax.imshow(img)
        ax.set_title(title)
    plt.show()

### ------------------------------------------------------------------   
## 함수기능 : 학습과 검증의 성능 비교 시각화 함수
## 함수이름 : print_lines
## 매개변수 : rows  - 행 수
##           cols  - 컬럼 수
##           kinds - 성능 비교 항목 리스트 (예: ['LOSS', 'VALID'])
##           trainDict - kinds를 키로 가지는 학습용 결과 데이터 
##           validDict - kinds를 키로 가지는 검증/테스트용 결과 데이터 
##           pre_title - 그래프 메인 타이틀 접두어
## 함수결과 : 없음
### ------------------------------------------------------------------ 
def print_lines(rows, cols, epochs, kinds, trainDict, validDict, pre_title='TRAIN & VALID'):
    fig, axes = plt.subplots(rows, cols, figsize=(20, 4))
    for ax, kind in zip(axes.flatten(), kinds):
        ax.plot(range(epochs), trainDict[kind], 'r-', label='TRAIN')
        ax.plot(range(epochs), validDict[kind], 'g-', label='VALID')
        ax.legend()
        ax.set_xlabel('EPOCHS')
        ax.set_ylabel(f'{kind}  VALUE')
        ax.set_title(f'[ {pre_title} - {kind} ]')
    plt.show()      
    
### ------------------------------------------------------------------  
### CSV Dataset의 클래스 정의
### 클래스이름:  CSVDataset
### ------------------------------------------------------------------ 
class CSVDataset(Dataset):
    
    ## 데이터셋 초기화 및 전처리 진행
    def __init__(self, fDF, lDF):
        super().__init__()
        self.x_data = fDF 
        self.y_data = lDF
        self.nums = fDF.shape[0]
        
    ## 데이터셋의 갯수 반환 함수
    def __len__(self):
        return self.nums 
    
    ## 특정 인덱스 데이터와 타겟 반환 함수
    def __getitem__(self, index):
        ## DF ==> Numpy - ndarray ==> FloatTensor
        xTS=torch.FloatTensor(self.x_data.iloc[index].values)
        yTS=torch.FloatTensor(self.y_data.iloc[index].values)
        return xTS, yTS  
    
## ========================================================
## 함수이름 : plot_history
## 반환결과 :  - 
## ========================================================
def plot_history(history, title="Training Curves"):
    epochs = list(range(1, len(history["train_loss"]) + 1))

    plt.figure(figsize=(12, 4))

    plt.subplot(1, 2, 1)
    plt.plot(epochs, history["train_loss"], label="train_loss")
    plt.plot(epochs, history["val_loss"],   label="val_loss")
    plt.xlabel("Epoch"); plt.ylabel("Loss")
    plt.title(f"{title} - Loss")
    plt.legend(); plt.grid(True)

    plt.subplot(1, 2, 2)
    plt.plot(epochs, [a * 100 for a in history["train_acc"]], label="train_acc (%)")
    plt.plot(epochs, [a * 100 for a in history["val_acc"]],   label="val_acc (%)")
    plt.xlabel("Epoch"); plt.ylabel("Accuracy (%)")
    plt.title(f"{title} - Accuracy")
    plt.legend(); plt.grid(True)

    plt.tight_layout()
    plt.show()

    import matplotlib.pyplot as plt

import torch
import matplotlib.pyplot as plt

## ========================================================
## 함수이름 : train_one_epoch
## 반환결과 : 손실, 정확도
## ========================================================
def train_one_epoch(model, loader, loss_fn, optim, device):
    ## 모델 동작 모드 설정 : 반드시 학습 전에 설정 
    model.train()

    ## 1에포크 후 학습 결과 저장용
    total_loss, correct, total = 0.0, 0, 0

    ## 배치크기만큼 학습 진행 
    for x, y in loader:
        ## 학습 진행 위치 설정 
        x, y = x, y = x.to(device), y.to(device)
        ## 순전파
        logits = model(x)
        loss = loss_fn(logits, y)
        ## 역전파
        optim.zero_grad()
        loss.backward()
        optim.step()
        ## 학습 결과 계산 및 저장
        total_loss += loss.item() * x.size(0)
        pred = logits.argmax(dim=1) ## 확률값 젤 큰게 예측값이다.
        correct += (pred == y).sum().item() ## 비교연산자 쓰면 true/false 니깐 sum해서 집계하면 트루 1 펄스 0이니 합이될거다.
        total += x.size(0) ## shape 과 같다 행 수를 가져온다.

    return total_loss / total, correct / total


## ========================================================
## 함수이름 : evaluate
## 함수기능 : 검증/테스트 시 사용
##           역전파 진행 하지 않음!!!
## 반환결과 : 손실, 정확도
## ========================================================
@torch.no_grad() ## 데코레이터
def evaluate(model, loader, loss_fn, device):
    ## 모델 동작 모드 => 학습에 필수적인 기능들 비활성화
    model.eval()

    ## 검증 시 결과 저장 변수들 
    total_loss, correct, total = 0.0, 0, 0

    ## 검증/테스트용 배치크기만큼 로딩 후 예측 진행
    for x, y in loader:
        ## 피쳐, 타겟 추출 후 위치진행
        x, y = x, y = x.to(device), y.to(device)

        logits = model(x)
        loss = loss_fn(logits, y)

        total_loss += loss.item() * x.size(0)
        pred = logits.argmax(dim=1)
        correct += (pred == y).sum().item()
        total += x.size(0)

    return total_loss / total, correct / total


## ========================================================
## 함수이름 : show_predictions
## 반환결과 :  - 
## ========================================================
@torch.no_grad()
def show_predictions(model, loader, class_names, device, n=8):
    model.eval()

    x, y = next(iter(loader))
    x = x.to(device)

    logits = model(x)
    pred = logits.argmax(dim=1).cpu() ## 다시 cpu로 데리고 온다. 예측값이랑
    y = y.cpu()## 정답 값이랑 

    n = min(n, x.size(0))
    print("Sample predictions:")
    for i in range(n):
        gt   = class_names[y[i].item()]
        pd   = class_names[pred[i].item()]
        mark = "[O]" if gt == pd else "[X]"
        print(f"- GT: {gt:<5} | Pred: {pd:<5} {mark}")

## ========================================================
## 함수이름 : plot_history
## 반환결과 :  - 
## ========================================================
def plot_history(history, title="Training Curves"):
    epochs = list(range(1, len(history["train_loss"]) + 1))

    plt.figure(figsize=(12, 4))

    plt.subplot(1, 2, 1)
    plt.plot(epochs, history["train_loss"], label="train_loss")
    plt.plot(epochs, history["val_loss"],   label="val_loss")
    plt.xlabel("Epoch"); plt.ylabel("Loss")
    plt.title(f"{title} - Loss")
    plt.legend(); plt.grid(True)

    plt.subplot(1, 2, 2)
    plt.plot(epochs, [a * 100 for a in history["train_acc"]], label="train_acc (%)")
    plt.plot(epochs, [a * 100 for a in history["val_acc"]],   label="val_acc (%)")
    plt.xlabel("Epoch"); plt.ylabel("Accuracy (%)")
    plt.title(f"{title} - Accuracy")
    plt.legend(); plt.grid(True)

    plt.tight_layout()
    plt.show()
