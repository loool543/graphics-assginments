
# A4

## 1. 설명문제

### 1. 정점에 지정한 UV로부터 삼각형 내부 fragment의 UV는 어떻게 정해지는가?
Rasterization 과정에서 삼각형 내부의 Fragment가 생성되고, 각 정점의 UV 좌표를 Fragment의 위치에 따라 보간하여 내부의 UV 좌표를 구한다.
Fragment Shader에서는 이렇게 계산된 UV 좌표를 사용하여 Texture의 색상을 가져온다.

### 2. NEAREST와 LINEAR의 차이를 본인의 확대 화면을 이용해 설명하라.

### NEAREST
![NEAREST](images/A4_nearest.png)

### LINEAR
![LINEAR](images/A4_linear.png)

NEAREST는 가장 가까운 Texel의 색상을 사용하기 때문에
확대 화면에서 체크무늬의 경계가 뚜렷하게 보인다.

반면 LINEAR는 주변 Texel의 색상을 보간하기 때문에
체크무늬의 경계가 부드럽게 보인다.

### 3. UV 범위를 0~3으로 지정했을 때 REPEAT와 CLAMP_TO_EDGE의 결과가 다른 이유는 무엇인가?
REPEAT는 UV가 0 에서 1 범위를 벗어나면 Texture를 반복해서 사용하므로 가로와 세로 방향으로 각각 3번 반복된다.
반면 CLAMP_TO_EDGE는 UV가 0-1 범위를 벗어나면 Texture의 가장자리 색상을 사용하기 때문에 이미지가 반복되지 않고 가장자리 색상이 이어진다.