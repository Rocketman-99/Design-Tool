# Design-Tool

AI를 1급 기능으로 갖춘 **데스크톱 네이티브 2D+3D 파라메트릭 설계 툴**(Autodesk
Inventor류). 첫 차별화 기능은 **대화형 모델링 코파일럿** — 자연어 지시를 실제
파라메트릭 피처 생성/수정으로 변환한다.

> 상세 방향과 로드맵은 [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) 참고.

## 핵심 설계

모든 모델링 연산은 **커맨드(Command)** 다. GUI와 AI 코파일럿은 *동일한 커맨드 API*
(`CommandRegistry` → `Document::execute`)를 통과한다. 이 한 가지 설계가 다음을
한 번에 준다:

- 편집 가능한 **피처 트리** / 재생 가능한 파라메트릭 히스토리 (= 네이티브 파일 포맷)
- **undo/redo** (저널 되감기)
- Claude **tool-use** 가 그대로 물릴 도구 표면 (`toolSchemasJson()` 으로 자동 생성)

| 레이어 | 책임 | 상태 |
|---|---|---|
| `src/core/` | Command · CommandRegistry · Document(저널/undo) | ✅ 구현·테스트됨 |
| `src/command/` | 내장 커맨드 (스케치/Extrude 등) | ✅ 최소 구현 |
| `src/kernel/` | BREP 지오메트리 (OpenCASCADE) | 🔲 인터페이스만 |
| `src/ai/` | Claude 코파일럿 (tool-use 루프) | 🔲 인터페이스만 |
| `src/ui/` | Qt6 + OCCT 뷰포트, 코파일럿 패널 | 🔲 인터페이스만 |

> `kernel`/`ai`/`ui` 는 Qt·OCCT·HTTP 툴체인이 필요해 이 환경에서는 빌드하지 않으며
> 인터페이스로 스텁 처리되어 있다. 로컬 개발 머신에서 채워넣는다.

## 빌드 & 테스트 (코어, 의존성 없음)

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

`core_tests` 는 GUI·AI 없이 "GUI와 AI가 같은 커맨드 경로를 쓴다 → 피처 트리,
undo/redo, AI 도구 스키마 자동 생성"을 검증한다.

## 스택

C++17 / Qt6 / **OpenCASCADE (BREP 커널)** / **planegcs (2D 구속)** /
Claude API `claude-opus-4-8` (tool-use 코파일럿).
