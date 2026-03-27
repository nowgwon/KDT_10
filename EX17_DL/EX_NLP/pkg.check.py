## 개발환경 버전 체크 => 가상환경 이름 : NLP, PYTHON 버전 : 3.11
##                    GPU CUDA 버전 :12.4 
import torch
import pandas as pd
import matplotlib as mp
import sklearn as sk
import numpy as np

print(f"파이토치 버전: {torch.__version__}")
print(f"CUDA 사용 가능 여부: {torch.cuda.is_available()}")
print(f"사용 중인 CUDA 버전: {torch.version.cuda}")
print(f"GPU 이름: {torch.cuda.get_device_name(0) if torch.cuda.is_available() else 'None'}")