## =============================================
## ML_CV 가상환경에 설치된 패키지 버전체크 
## =============================================
## 모듈 로딩 
import cv2
import pandas
import sklearn
import numpy
import matplotlib 

## 패키지별 버전 정보 출력 
print(f'opencv {cv2.__version__}')
print(numpy.__version__)
print(pandas.__version__)
print(sklearn.__version__)
print(matplotlib.__version__)