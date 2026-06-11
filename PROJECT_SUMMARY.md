# GunnerMgr 프로젝트 요약

## 프로젝트 개요

- Unreal Engine 5.7 기반 C++ 프로젝트.
- 현재 연습 목표는 StateTree, EQS, AI Perception, Gameplay Tags를 활용한 전술 AI 구현이다.
- 기존 샘플 코드는 참고만 하고, 새 전술 AI 코드는 `Source/GunnerMgr/Tactical` 아래에 작성한다.
- 컴파일과 에디터 테스트는 사용자가 직접 진행한다.

## Tactical AI 목표 구조

```text
Perception Layer
= 시각/청각 정보 수집

Knowledge Layer
= Target, 소리, 위험 위치 같은 전술 정보 저장

Decision Layer
= StateTree가 현재 행동 상태 결정

Query Layer
= EQS가 이동 후보 위치 평가

Action Layer
= MoveTo, Attack, Health 같은 실제 실행
```

## 소스 구조

```text
Source/GunnerMgr/Tactical/
├─ AIKnowledge/
├─ Character/
├─ Controller/
├─ Debug/
├─ EQS/
├─ StateTree/
└─ Types/
```

## 핵심 설계 원칙

- StateTree Parameter에 실시간 데이터를 억지로 넣지 않는다.
- TargetActor, 팀 정보, 감지 정보 같은 런타임 데이터는 Controller 또는 Component에 둔다.
- StateTree Condition/Task는 Context를 통해 Controller/Component 데이터를 읽는다.
- EQS는 정보를 저장하지 않고 위치 후보를 평가하는 용도로만 사용한다.
- Gameplay Tags는 정보 종류, 위험 타입, 상태 분류가 필요해질 때 적극적으로 사용한다.

## 현재 구현된 주요 요소

### Controller

- `ATacticalAIController`
- `UStateTreeAIComponent` 보유
- `UAIPerceptionComponent` 보유
- Sight/Hearing 기본 감지 설정
- `UTacticalPerceptionHandlerComponent`를 통해 Sight/Hearing 결과 처리 위임
- `UTacticalTargetComponent`를 통해 TargetActor 저장/해제 위임 관리
- TargetActor와 TacticalAimLocation 기반 Focus 갱신 처리
- 현재 전술 상태 요약값으로 `TacticalMode`, `MovementIntent` 보유
- 팀 ID 기반 적/아군 필터링
- Possess 시 Pawn의 TeamId를 Controller로 동기화
- Possess 시 Pawn의 `UTacticalKnowledgeComponent` 캐싱
- Sight/Hearing 감지 결과를 Knowledge에 저장
- `UTacticalObjectiveComponent`를 통해 이동 목표/Objective/Patrol 정보를 위임 관리

### Perception

- `UTacticalPerceptionHandlerComponent`
- `UAIPerceptionComponent`에서 전달된 Sight/Hearing 자극을 전술 데이터로 해석
- Sight 성공 시 TargetActor, AimLocation, FocusIntent, Knowledge Target 정보를 갱신
- Hearing 성공 시 TargetActor는 건드리지 않고 AimLocation, FocusIntent, Knowledge Noise 정보를 갱신
- 시야에서 현재 Target을 놓친 경우에만 TargetActor를 해제

### Target

- `UTacticalTargetComponent`
- 시야로 확정한 현재 `TargetActor`를 관리
- Target 거리 계산과 Target 위치 조회를 담당
- 소리/위험 위치처럼 Actor가 아닌 정보는 Target에 넣지 않고 Knowledge/Focus에서 별도 처리
- Controller는 StateTree/Blueprint 기존 바인딩 유지를 위해 Target 관련 facade 함수 유지

### Objective

- `UTacticalObjectiveComponent`
- Reposition/EQS/Objective MoveTo에 사용할 `TacticalMoveLocation` 관리
- 적이 없을 때 향할 `TacticalObjectiveLocation` 저장 및 MoveTo용 위치로 반영
- 순찰 지점 목록과 현재 순찰 인덱스 관리
- Controller는 기존 StateTree 바인딩 유지를 위해 Objective 관련 facade 함수 유지

### Focus

- `UTacticalFocusComponent`
- `TacticalAimLocation`, `FocusIntent`, Focus 회전 속도를 관리
- `MoveDirection` 상태에서는 이동 방향 회전을 사용하고, `Target`/`AimLocation` 상태에서는 Focus 방향 회전을 사용
- 실제 `SetFocus`, `SetFocalPoint`, `CharacterMovement` 회전 정책 변경은 Focus 컴포넌트에서 처리
- Controller는 StateTree/Blueprint 기존 바인딩 유지를 위해 Focus 관련 facade 함수만 유지
- Target/Perception/StateTree에서는 Focus facade를 통해 갱신하고 직접 Focus 호출은 최소화

### Character

- `ATacticalCharacter`
- 기본 AIControllerClass를 `ATacticalAIController`로 설정
- `AutoPossessAI = PlacedInWorldOrSpawned`
- BP/레벨에서 설정 가능한 `TacticalTeamId` 보유
- `IGenericTeamAgentInterface` 구현
- 발걸음/총소리 Noise 발생용 `UTacticalNoiseEmitterComponent` 기본 보유
- 감지한 전술 정보를 저장하는 `UTacticalKnowledgeComponent` 기본 보유
- 체력/사망 처리를 담당하는 `UTacticalHealthComponent` 기본 보유
- HealthComponent Delegate를 받아 `BP_OnDamaged`, `BP_OnDeath` Blueprint 이벤트로 전달
- 레벨/BP에서 설정 가능한 초기 Objective 위치와 Patrol 지점 목록 보유

### Debug

- `UTacticalAIDebugSubsystem`
- `UTacticalAIDebugLibrary`
- 전술 AI 디버그 도형과 로그 출력을 월드 단위로 담당
- 호출부는 static Library를 통해 Subsystem을 간접 호출
- Debug Library에서 Noise 디버그 화면 표시 모드와 Output Log 전역 토글 가능
- Noise 화면 표시 모드는 `None`, `TextOnly`, `ShapeOnly`, `ShapeAndText` 중 선택
- Noise 발생 지점은 작은 구체로, Hearing 감지 반경은 와이어 구체로 표시
- Text 모드에서는 Noise 타입, 감지 반경, Loudness를 월드 텍스트로 표시
- Footstep, Gunshot, 기타 Noise 타입별 색상과 표시 지속 시간 설정 가능
- `UTacticalNoiseEmitterComponent`가 Noise를 발생시킬 때 Debug Library에 같은 위치/범위를 전달

### Knowledge

- `UTacticalKnowledgeComponent`
- `FTacticalInfo` 배열 관리
- `FTacticalDangerInfo` 배열 관리
- Target, 소리, 위험 정보 저장/조회용 최소 구조 작성 완료
- Controller Perception의 Sight/Hearing 결과 저장 연결 완료

### StateTree

- Target 보유 여부 조건
- Target 거리 비교 조건
- 주변 위험 여부 조건
- 기본 목표 보유 여부 조건
- 기본 목표 도착 여부 조건
- 테스트용 Attack Task
- 한 발 쏘고 완료되는 `Attack Once Tactical Target` Task
- 우측/좌측 랜덤 회피 위치를 고르는 `Select Simple Reposition Location` Task
- 시야/조준 방향을 병렬로 갱신하는 `Update Tactical Focus` Global Task
- State별 Focus 회전 속도를 바꾸는 `Set Tactical Focus Rotation Speed` Task
- State별 전술 모드/이동 의도/시야 의도를 갱신하는 Task 보유
- 순찰 지점을 다음 지점으로 넘기는 `Advance Tactical Patrol Location` Task
- Attack 진입 시 TargetActor의 Health Component에 데미지 적용
- Attack Task 종료 후에도 기본적으로 Target Focus를 유지
- Target 사망 시 TargetActor를 해제하고 전투 루프 종료

### Types

- `FTacticalInfo`
- `FTacticalDangerInfo`
- `ETacticalInfoType`
- `ETacticalSenseType`
- `ETacticalDangerType`
- `ETacticalNoiseType`
- `FTacticalNoiseSettings`
- `ETacticalMode`
- `ETacticalMovementIntent`
- `ETacticalFocusIntent`

## 참고 코드

- `Variant_Combat`
  - StateTree, AIController, EQS 샘플 참고용.
- `Variant_SideScrolling`
  - 단순 StateTree 흐름 참고용.
- `ST_Test`
  - 개인 테스트용 StateTree/EQS 자산 참고용.

## 현재 테스트 방향

- BP_TacticalCharacter를 팀 1/팀 2로 나누어 배치한다.
- BP_TacticalCharacter에 Initial Objective 또는 Initial Patrol Locations를 설정한다.
- 서로 다른 팀만 TargetActor로 잡는지 확인한다.
- StateTree에서 Idle → MoveToTarget → Attack 흐름을 확인한다.
- 적이 없을 때 Idle → MoveToObjective 또는 Patrol 흐름을 확인한다.
- AttackOnce → Reposition → MoveToReposition → AttackOnce 흐름을 확인한다.
- Global Task에 `Update Tactical Focus`를 넣고 공격/이동/대기 상태에서도 상대를 바라보는지 확인한다.
- MoveToReposition에서 `Allow Strafe`를 켜고 이동 방향과 시야 방향이 분리되는지 확인한다.
- 각 State에 `Set Tactical Mode`, `Set Tactical Movement Intent`, `Set Tactical Focus Intent`를 배치해 현재 의미 상태가 갱신되는지 확인한다.
- Sight/Hearing 감지 결과가 Knowledge에 저장되는지 `[TacticalAI][Knowledge]` 로그로 확인한다.
- 공격으로 HP가 감소하고 0이 되면 `[TacticalAI][Health]` 사망 로그가 찍히는지 확인한다.
