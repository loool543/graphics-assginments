
# A3

## 1. 설명문제

### 1. 카메라 오른쪽 이동과 Object 오른쪽 이동의 화면 결과를 비교하라.
카메라를 오른쪽으로 이동하면 물체는 왼쪽으로 이동한 것처럼 보이고, Object를 오른쪽으로 이동하면 해당 Object는 화면에서 오른쪽으로 이동한다.
카메라가 이동할 때는 View Matrix가 변경된다. View Matrix는 카메라 Pose의 역행렬이므로 카메라의 이동과 반대 방향으로 물체가 이동한 것처럼 보인다. 이때 Object의 실제 World 좌표는 변경되지 않는다.
반면 Object가 이동하면 Model Matrix가 변경되고, Object의 실제 World 위치가 변경된다.

### 2. Model, View, CameraToClipSpace, perspective divide, viewport 변환의 입력·출력 좌표계를 적어라. 이 과제에서 clip 좌표와 NDC의 x, y 값이 같은 이유도 설명하라.

| 변환 | 입력 좌표계 | 출력 좌표계 |
| --- | --- | --- |
| Model | Local Space | World Space |
| View | World Space | Camera Space |
| CameraToClipSpace | Camera Space | Clip Space |
| Perspective Divide | Clip Space | NDC |
| Viewport | NDC | Window Space |

2D 그래픽스에서 직교 투영을 사용하고 w를 1로 설정했다.
Perspective Divide는 Clip 좌표를 w로 나누는 과정이므로,
w가 1이어서 Clip 좌표와 NDC의 x, y 값이 동일하다.