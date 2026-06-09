# 아키텍처 & 로드맵

## 배경 (왜)

Autodesk Inventor 같은 **데스크톱 네이티브 · 전문 기계설계급(파라메트릭 BREP)**
2D+3D 설계 툴을, **AI를 1급 기능으로** 갖춘 형태로 만든다. 첫 차별화 wedge는
**대화형 모델링 코파일럿**: 사용자가 자연어로 지시하면 AI가 실제 파라메트릭
피처를 생성/수정한다.

핵심 통찰: AI를 별도 기능으로 붙이지 말고, **모든 모델링 연산을 통과하는
커맨드/저널 계층**을 코어에 두고 GUI와 AI가 *동일한 커맨드 API*를 호출하게 한다.
이 한 설계가 (1) 편집 가능한 피처 트리, (2) undo/redo, (3) 재생 가능한 파라메트릭
히스토리, (4) Claude tool-use가 그대로 물릴 도구 표면을 동시에 준다.

확정 방향:
- 플랫폼: 데스크톱 네이티브
- 범위: 전문 기계설계(Inventor급 정밀도)
- AI 첫 wedge: 대화형 모델링 코파일럿
- 코어 스택: **C++ / Qt / OpenCASCADE(OCCT)** + 2D 구속 **planegcs**
- 규모: 솔로/소규모 기준 **MVP 먼저**

## 레이어

단방향 의존: `ui → command → model → sketch/kernel`

| 모듈 | 책임 | 기술 |
|---|---|---|
| `core/` (=model) | 문서 모델, 피처 트리, **커맨드/저널**, undo/redo | 순수 C++17 |
| `command/` | 내장 커맨드 (스케치/Extrude/Revolve/Fillet …) | 커맨드 패턴 |
| `kernel/` | BREP 지오메트리, boolean/fillet | OpenCASCADE |
| `sketch/` | 2D 엔티티 + 기하 구속 풀이 | planegcs |
| `ai/` | Claude tool-use 코파일럿 | Anthropic Messages API |
| `io/` | STEP/IGES, 네이티브 파일(=커맨드 저널) | OCCT STEP/IGESControl |
| `ui/` | 3D 뷰포트, 피처 트리, 스케치 에디터, 코파일럿 패널 | Qt6 + OCCT AIS/V3d |

### 커맨드/저널 계층 (가장 중요)
- 모든 동작 = `Command`(do/undo + 직렬화).
- `CommandRegistry` 가 이름·파라미터 스키마·팩토리를 보유 → GUI 버튼과 AI tool
  정의가 같은 레지스트리에서 파생 → 항상 동기.
- 실행된 커맨드 시퀀스 = 파라메트릭 히스토리 = 네이티브 파일(재생 가능).
- undo/redo = 저널 되감기.

## AI 코파일럿 설계 (Claude tool-use)

- 모델 `claude-opus-4-8`, `thinking:{type:"adaptive"}`, `output_config:{effort:"high"}`.
- **도구 = CAD 커맨드 API**: `CommandRegistry::toolSchemasJson()` 으로 tool 정의 자동 생성.
- **매뉴얼 에이전트 루프**: destructive 연산 게이트, 실행 전 프리뷰, 구속/지오메트리
  검증, 실패 시 `tool_result {is_error:true}` 피드백.
- **모델 상태 컨텍스트**: 피처 트리 + 선택을 compact 텍스트로 직렬화해 동봉.
- **prompt caching**: 안정적 system 프롬프트 + 도구 정의에 `cache_control: ephemeral`.
  (레지스트리는 `std::map` 기반이라 도구 순서가 결정적 → 캐시 prefix 안정)
- **스트리밍**: `messages.stream` 으로 채팅 패널에 점진 표시.
- 데스크톱 → Claude API 직접 호출. `ANTHROPIC_API_KEY` + HTTPS 아웃바운드 필요
  (원격 환경의 network policy 확인). HTTP는 libcurl 또는 cpp-httplib.
- 흐름: 자연어 → tool_use → `CommandRegistry::create()` + `Document::execute()` →
  재계산/뷰포트 갱신 → tool_result 회신 → `end_turn` 까지 반복.

## 로드맵 (MVP 우선)

- **Phase 0 — 기반**: CMake(OCCT+Qt), Qt 윈도우, OCCT 뷰포트에 박스 렌더.
- **Phase 1 — 코어**: 커맨드/레지스트리/저널 + 피처 트리 + undo/redo. ✅ *(본 커밋)*
- **Phase 2 — 파라메트릭 코어**: 2D 스케처 + planegcs + Extrude/Revolve.
- **Phase 3 — AI 코파일럿 MVP**: Claude tool-use가 스케치/Extrude 구동
  ("50×30 판, 두께 10mm" → 솔리드).
- **Phase 4 — 확장**: fillet/chamfer/pattern/boolean, STEP/IGES I/O,
  AI 2차 기능(러프 스케치 자동 구속, text-to-CAD, DFM 피드백).

## 현재 구현 상태

- ✅ `core/` + `command/` + `tests/`: 컴파일·테스트되는 커맨드/저널 코어.
  `core_tests` 가 GUI/AI 없이 핵심 불변식(공유 커맨드 경로, undo/redo, tool 스키마
  자동 생성)을 검증.
- 🔲 `kernel/` `ai/` `ui/`: 인터페이스만. Qt/OCCT/HTTP 툴체인이 필요해 이 환경에서는
  미빌드. 로컬에서 구현.

## 리스크 / 메모

- Inventor급 "전체"는 다년 과제. 본 전략은 *재생 가능한 파라메트릭 코어 + AI 코파일럿*
  을 먼저 세우고 피처를 점진 확장.
- OCCT는 2D 구속 솔버가 약함 → planegcs로 보완.
- 상용 정밀도가 필요해지면 `kernel/` 인터페이스 뒤에서 Parasolid/ACIS로 교체 가능.
