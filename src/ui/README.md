# GUI 레이어 (Qt6 + OpenCASCADE)

이 디렉터리는 데스크톱 GUI를 담습니다. **이 환경에서는 빌드하지 않습니다**
(Qt6/OCCT 툴체인과 디스플레이가 없음). 로컬 개발 머신에서 구현·실행하세요.

## 구성 요소 (예정)
- `MainWindow` — 메뉴/툴바, 도킹 패널 레이아웃
- `OcctViewport` — OpenCASCADE `V3d_View` + `AIS_InteractiveContext` 기반 3D 뷰
- `FeatureTreePanel` — `Document::features()` 를 트리로 표시/편집
- `SketchEditor` — 2D 스케치 + planegcs 구속 풀이
- `CopilotPanel` — 자연어 입력 → `CopilotAgent::handleUserMessage()`

## 의존성 설치 (예시, Ubuntu)
```bash
sudo apt-get install qt6-base-dev libopencascade-dev
# planegcs: FreeCAD 소스의 src/Mod/Sketcher/App/planegcs 를 서브모듈로 가져오기
```

## 빌드
```bash
cmake -S . -B build -DDT_BUILD_GUI=ON
cmake --build build
```

> 핵심 원칙: GUI는 모델을 직접 만지지 않는다. 모든 동작은
> `CommandRegistry::create()` + `Document::execute()` 를 통과한다 — AI 코파일럿과
> 완전히 동일한 경로. 이렇게 해야 피처 트리·undo/redo·히스토리 재생이 일관된다.
