# CLAUDE.md — DataMonitor-FJK (PoC-3)

@DEV_ENV.md
@GIT_CONVENTION.md

## 이 Repository의 목적

**PoC-3: 데이터 모니터링 Tool**

현재 저장된 데이터 상태를 콘솔에서 실시간 조회할 수 있는 **관리자 도구** PoC.
반도체 시료 생산주문관리 시스템의 모니터링 기능을 독립적으로 검증한다.

---

## 검증 목표

| 검증 항목 | 내용 |
|---|---|
| JSON 파일 읽기 | nlohmann/json으로 시료·주문 데이터를 파일에서 로드 |
| 상태별 집계 | 주문을 상태(RESERVED/CONFIRMED/PRODUCING/RELEASE)별로 카운트 |
| 재고 상태 판정 | 시료별 재고를 주문량 대비 여유/부족/고갈로 분류 |
| 콘솔 시각화 | 진행 바(bar), 상태 레이블 등을 ASCII로 표현 |

---

## 기술 스택

| 항목 | 내용 |
|---|---|
| 언어 | C++17 |
| IDE / 빌드 | Visual Studio Community 2026 / MSBuild (v145) |
| JSON | nlohmann/json (헤더 전용, `include/nlohmann/json.hpp`) |
| 테스트 | Google Test (gtest) |
| 데이터 저장소 | JSON 파일 (`data/samples.json`, `data/orders.json`) |

---

## 프로젝트 구조 (목표)

```
DataMonitor-FJK/
├── CLAUDE.md
├── PRD.md
├── DataMonitor.sln
├── DataMonitor/
│   ├── DataMonitor.vcxproj
│   ├── src/
│   │   ├── main.cpp
│   │   ├── model/
│   │   │   ├── Sample.h / Sample.cpp
│   │   │   └── Order.h  / Order.cpp
│   │   ├── repository/
│   │   │   ├── SampleRepository.h / SampleRepository.cpp
│   │   │   └── OrderRepository.h  / OrderRepository.cpp
│   │   └── monitor/
│   │       ├── MonitorView.h / MonitorView.cpp
│   │       └── MonitorController.h / MonitorController.cpp
│   └── include/
│       └── nlohmann/
│           └── json.hpp
├── DataMonitorTest/
│   ├── DataMonitorTest.vcxproj
│   └── test/
│       ├── SampleRepositoryTest.cpp
│       └── MonitorControllerTest.cpp
└── data/
    ├── samples.json
    └── orders.json
```

---

## 역할 분리 원칙

| 레이어 | 책임 |
|---|---|
| `model/` | 데이터 구조 정의(Sample, Order, OrderStatus enum) |
| `repository/` | JSON 파일 읽기/쓰기 (CRUD) |
| `monitor/` | 집계 로직(Controller) + 콘솔 출력(View) |
| `main.cpp` | 진입점, 메뉴 루프 |

---

## 코딩 규칙

- 클래스명: PascalCase, 멤버함수: camelCase, 멤버변수: `m_` 접두사
- 헤더에 구현 금지 (`.cpp` 분리)
- 예외처리: JSON 파일 없을 경우 명확한 오류 메시지 출력 후 빈 데이터로 동작
- 주석: WHY가 비자명한 경우에만 1줄

---

## 주의사항 (과제 규정)

- **모델: Claude Sonnet / Effort: Medium** 만 사용
- Opus 사용 이력이 있으면 부정행위로 간주
- 과제 종료 후 `/logout` 필수
