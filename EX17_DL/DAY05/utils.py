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

## ========================================================
## 함수이름 : train_one_epoch_reg (회귀용)
## 함수기능 : 학습 진행
## 반환결과 : avg_loss, r2_value, mae_value
## ========================================================
def train_one_epoch_reg(model, loader, loss_fn, optim, device):
    ## 모델 동작 모드 설정 : 반드시 학습 전에 설정
    model.train()
    ## 1 에포크 후 학습 결과 저장용
    total_loss = 0.0
    total_samples = 0
    r2_metric = R2Score().to(device)
    mae_metric = MeanAbsoluteError().to(device)
    # 배치크기만큼 학습 진행
    for x, y in loader:
        ## 학습 진행 위치 설정 ( cpu or gpu )
        x, y = x.to(device), y.to(device)

        ## 순전파
        pred = model(x)
        loss = loss_fn(pred, y)

        ## 역전파 
        optim.zero_grad()
        loss.backward()
        optim.step()

    ## 손실값 가중 누적 저장
    bs = x.size(0)
    total_loss += loss.item() * bs
    total_samples += bs

    ## R2, MAE 계산
    r2_metric.update(pred, y)
    mae_metric.update(pred, y)  
    r2_value = r2_metric.compute().item()
    mae_value = mae_metric.compute().item() 
    return total_loss / total_samples, r2_value, mae_value