# A1 - 설명문제

### 1. VBO, EBO, VAO의 역할을 각각 한 문장으로 설명하라.
- **VBO**: 렌더링에 사용되는 정점의 위치, 색상 등 정점 데이터를 GPU에 저장하는 버퍼 객체이다. 
- **EBO**: Index Rendering에서 정점을 참조하고 재사용하기 위한 인덱스 데이터를 저장하는 버퍼 객체이다
- **VAO**: 정점 속성의 읽기 형식과 활성화 상태, VBO 및 EBO의 연결 정보를 저장하는 객체이다.

### 2. attribute location 1과 buffer binding index 0은 어떻게 다른가?
Attribute location 1은 Vertex Shader에서 색상 데이터를 입력받는 속성의 번호이고, 
buffer binding index 0은 VAO에서 정점 데이터를 가져올 VBO를 연결하는 슬롯의 번호이다.
현재 과제에서는 위치와 색상 데이터가 하나의 VBO에 저장되어 있으므로 attribute location 0과 1 모두 buffer binding index 0을 사용한다.
### 3. 정점 개수와 `glDrawElements`의 count가 다른 이유는?
정점 개수는 VBO에 저장된 정점의 수를 의미하지만, 'glDrawElements'의 Count는 EBO에 저장된 인덱스의 수를 의미한다.
하나의 정점을 여러 삼각형이 재사용 할 수 있으므로, 정점 개수와 count는 서로 다를 수 있다.

---

## 실행 결과
![A1 실행 결과](./images/A1_result.png)