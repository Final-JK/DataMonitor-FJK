# PRD — DataMonitor PoC (PoC-3)

## 1. 개요

### 목적
반도체 시료 생산주문관리 시스템의 **모니터링** 기능을 독립 PoC로 검증한다.
JSON 파일에 저장된 시료·주문 데이터를 읽어 콘솔에서 현황을 한눈에 파악할 수 있는 관리자 도구를 구현한다.

### 범위
이 PoC는 **읽기 전용 모니터링**에 집중한다. 데이터 생성·수정·삭제는 범위 밖이다.

---

## 2. 데이터 모델

### 2.1 시료 (Sample)

| 필드 | 타입 | 설명 |
|---|---|---|
| `id` | string | 시료 ID (예: `S-001`) |
| `name` | string | 시료명 (예: `실리콘 웨이퍼-8인치`) |
| `avgProductionTime` | double | 평균 생산시간 (min/ea) |
| `yield` | double | 수율 (0.0 ~ 1.0) |
| `stock` | int | 현재 재고 수량 (ea) |

**샘플 JSON (`data/samples.json`)**
```json
[
  { "id": "S-001", "name": "실리콘 웨이퍼-8인치", "avgProductionTime": 0.5, "yield": 0.92, "stock": 480 },
  { "id": "S-002", "name": "GaN 에피택셜-4인치", "avgProductionTime": 0.3, "yield": 0.78, "stock": 220 },
  { "id": "S-003", "name": "SiC 파워기판-6인치", "avgProductionTime": 0.8, "yield": 0.92, "stock": 30  },
  { "id": "S-004", "name": "포토레지스트-PR7",   "avgProductionTime": 0.2, "yield": 0.95, "stock": 910 },
  { "id": "S-005", "name": "산화막 웨이퍼-SiO2", "avgProductionTime": 0.6, "yield": 0.88, "stock": 0   }
]
```

### 2.2 주문 (Order)

| 필드 | 타입 | 설명 |
|---|---|---|
| `orderId` | string | 주문번호 (예: `ORD-20260416-0041`) |
| `sampleId` | string | 시료 ID (FK → Sample) |
| `customerName` | string | 고객명 |
| `quantity` | int | 주문 수량 (ea) |
| `status` | string | 주문 상태 (아래 참조) |

**주문 상태 값**

| 상태 | 의미 |
|---|---|
| `RESERVED` | 주문 접수 |
| `REJECTED` | 주문 거절 (모니터링 제외) |
| `PRODUCING` | 생산 중 (재고 부족으로 생산 라인 투입) |
| `CONFIRMED` | 출고 대기 중 |
| `RELEASE` | 출고 완료 |

**샘플 JSON (`data/orders.json`)**
```json
[
  { "orderId": "ORD-20260416-0041", "sampleId": "S-005", "customerName": "LG이노텍",       "quantity": 300, "status": "RESERVED"  },
  { "orderId": "ORD-20260416-0042", "sampleId": "S-001", "customerName": "SK하이닉스",     "quantity": 150, "status": "CONFIRMED" },
  { "orderId": "ORD-20260416-0038", "sampleId": "S-003", "customerName": "삼성전자 파운드리", "quantity": 200, "status": "PRODUCING" },
  { "orderId": "ORD-20260416-0035", "sampleId": "S-004", "customerName": "DB하이텍",       "quantity": 400, "status": "CONFIRMED" },
  { "orderId": "ORD-20260416-0030", "sampleId": "S-001", "customerName": "인텔코리아",      "quantity": 100, "status": "RELEASE"  },
  { "orderId": "ORD-20260416-0025", "sampleId": "S-002", "customerName": "퀄컴코리아",      "quantity": 80,  "status": "REJECTED" }
]
```

---

## 3. 기능 명세

### 3.1 메인 메뉴

```
[4] 모니터링   YYYY-MM-DD HH:MM:SS

[1] 주문량 확인    [2] 재고량 확인    [0] 뒤로
선택 > _
```

메인 메뉴에서 `4` 선택 시 진입. 하위 메뉴 2개를 제공한다.

---

### 3.2 주문량 확인 (`[1]`)

**요구사항**
- RESERVED / CONFIRMED / PRODUCING / RELEASE 상태별 주문 건수를 출력
- REJECTED 는 집계에서 제외
- 각 상태별 건수를 시각적으로 구분하여 표시

**출력 예시**
```
상태별 주문 현황
  RESERVED    3건
  CONFIRMED   8건
  PRODUCING   3건  ← 생산라인 대기
  RELEASE    18건
────────────────────
  합계        32건  (REJECTED 제외)
```

---

### 3.3 재고량 확인 (`[2]`)

**요구사항**
- 등록된 모든 시료의 현재 재고 수량을 표시
- 주문 대비 재고 상태를 세 단계로 분류:

| 상태 | 조건 | 표기 |
|---|---|---|
| 여유 | `stock > 0` AND `stock >= 유효주문량` | `[여유]` |
| 부족 | `stock > 0` AND `stock < 유효주문량` | `[부족]` |
| 고갈 | `stock == 0` | `[고갈]` |

> **유효주문량** = 해당 시료에 대해 RESERVED + CONFIRMED + PRODUCING 상태 주문의 수량 합계  
> (RELEASE, REJECTED 제외)

- 재고 잔여율을 ASCII 진행 바로 시각화 (선택): `잔여율 = stock / (stock + 유효주문량)`

**출력 예시**
```
재고 현황
시료명                  재고       상태    잔여율
실리콘 웨이퍼-8인치      480 ea    [여유]  ████████░░  80%
GaN 에피택셜-4인치       220 ea    [여유]  █████░░░░░  44%
SiC 파워기판-6인치        30 ea    [부족]  █░░░░░░░░░   6%
포토레지스트-PR7         910 ea    [여유]  ██████████  69%
산화막 웨이퍼-SiO2         0 ea    [고갈]  ░░░░░░░░░░   0%
```

---

## 4. 비기능 요구사항

| 항목 | 요구사항 |
|---|---|
| 데이터 파일 없음 | 빈 목록으로 동작, 오류 메시지 출력 |
| JSON 파싱 오류 | 해당 파일 스킵, 오류 메시지 출력 |
| 빌드 | Visual Studio Community 2026 (PlatformToolset v145), C++17, x64 Debug/Release |
| 테스트 | Google Test: Repository 로드 테스트, 집계 로직 단위 테스트 |

---

## 5. 핵심 설계 결정

### 5.1 잔여율 계산 방식
```
유효주문량 = Σ quantity  (status ∈ {RESERVED, CONFIRMED, PRODUCING})
잔여율(%) = stock == 0 ? 0 : stock * 100 / (stock + 유효주문량)
```

재고가 0이면 항상 고갈. 재고 > 0이고 유효주문량이 0이면 100%.

### 5.2 ASCII 진행 바 (10칸)
```cpp
int filled = barWidth * percent / 100;
// filled개의 '█' + (barWidth-filled)개의 '░'
```

### 5.3 데이터 파일 경로
- 실행 파일 기준 상대 경로: `../../data/` (Visual Studio 작업 디렉터리 설정 필요)
- 또는 환경 변수 / 설정 파일로 오버라이드 가능

---

## 6. 테스트 계획

| 테스트 케이스 | 확인 항목 |
|---|---|
| `SampleRepository` 로드 | 샘플 JSON → Sample 객체 벡터 변환 정확성 |
| `OrderRepository` 로드 | 주문 JSON → Order 객체 벡터 변환, 상태 enum 변환 |
| 상태별 집계 | REJECTED 제외 확인, 각 상태 카운트 정확성 |
| 유효주문량 계산 | 특정 시료의 RESERVED+CONFIRMED+PRODUCING 합산 |
| 재고 상태 판정 | 여유/부족/고갈 경계 케이스 |
| 빈 데이터 파일 | 예외 없이 빈 결과 반환 |

---

## 7. 구현 순서 (체크리스트)

- [x] 프로젝트 구조 생성 (솔루션, vcxproj)
- [x] nlohmann/json 헤더 추가 (v3.11.3)
- [x] `data/samples.json`, `data/orders.json` 샘플 데이터 작성
- [x] `model/Sample.h`, `model/Order.h` (OrderStatus enum 포함)
- [x] `repository/SampleRepository` (JSON → vector<Sample>)
- [x] `repository/OrderRepository` (JSON → vector<Order>)
- [x] `monitor/MonitorController` (집계 로직)
- [x] `monitor/MonitorView` (콘솔 출력, ASCII 바, 한글 정렬 보정)
- [x] `main.cpp` (메뉴 루프, UTF-8 콘솔 설정)
- [x] Google Test 프로젝트 + 단위 테스트 작성 (6/6 통과)
- [x] 빌드 & 실행 확인 (VS2026 v145, x64 Debug/Release)
- [x] 구현 완료 커밋 이력 확인
