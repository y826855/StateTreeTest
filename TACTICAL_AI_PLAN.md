# Tactical AI 작업 보드

## 사용 규칙

- 기능 설명은 `PROJECT_SUMMARY.md`에 정리한다.
- 이 문서는 작업 상태만 관리한다.
- 작업 카드는 짧게 적는다.
- 끝난 작업은 `완료`와 `최근 완료`에 반영한다.
- 테스트가 필요한 작업은 `확인 필요`에 둔다.
- 아이디어는 바로 구현하지 않을 경우 `보류`에 둔다.

## 진행 중

- 없음

## 확인 필요

- BP_TacticalCharacter에서 `BP_OnDamaged`, `BP_OnDeath` 구현 확인
- `UTacticalPerceptionHandlerComponent` 컴파일 확인
- `UTacticalTargetComponent` 컴파일 확인
- `UTacticalFocusComponent` 컴파일 확인
- `ATacticalAIController` 컴파일 확인
- `UTacticalObjectiveComponent` 컴파일 확인
- `ATacticalCharacter` 컴파일 확인
- `UTacticalKnowledgeComponent` 컴파일 확인
- Tactical StateTree Conditions 컴파일 확인
- Tactical StateTree Tasks 컴파일 확인
- BP_TacticalCharacter에서 TeamId 노출 확인
- BP_TacticalCharacter에서 TacticalNoiseEmitter 컴포넌트 노출 확인
- BP_TacticalCharacter에서 TacticalKnowledge 컴포넌트 노출 확인
- BP_TacticalCharacter에서 TacticalHealth 컴포넌트 노출 확인
- `UTacticalAIDebugSubsystem` 컴파일 확인
- `UTacticalAIDebugLibrary` 컴파일 확인
- BP_TacticalCharacter에서 Initial Objective/Patrol 설정 노출 확인
- 팀 1/팀 2 AI가 서로만 TargetActor로 잡는지 확인
- 적이 없을 때 Objective 또는 Patrol 지점으로 이동하는지 확인
- Patrol MoveTo 완료 후 `Advance Tactical Patrol Location`으로 다음 지점으로 넘어가는지 확인
- Attack 상태 진입 시 대상 AI의 HP가 감소하는지 확인
- HP가 0이 되면 대상 AI가 사망 상태로 멈추는지 확인
- AttackOnce 이후 SelectReposition에서 이동 위치가 선택되는지 확인
- MoveToReposition Destination을 `AIController.TacticalMoveLocation`에 바인딩해 이동 확인
- StateTree Global Task에 `Update Tactical Focus`를 넣고 Focus 갱신 확인
- MoveToReposition에서 `Allow Strafe`를 켜고 이동 중 Target을 바라보는지 확인
- 상태별 `Set Tactical Focus Rotation Speed` 값 차이가 체감되는지 확인
- 상태별 `Set Tactical Mode / Movement Intent / Focus Intent` 적용 확인
- Output Log에서 `[TacticalAI][Attack]` 로그 확인
- Output Log에서 `[TacticalAI][Reposition]` 로그 확인
- Output Log에서 `[TacticalAI][Health]` 데미지/사망 로그 확인
- 이동 중 `[TacticalAI][Hearing]` 발걸음 감지 확인
- 공격 시 `[TacticalAI][Hearing]` 총소리 감지 확인
- 이동/공격 시 Noise 위치와 감지 반경 디버그 구체 표시 확인
- Output Log에서 `[TacticalAI][Debug][Noise]` 로그 확인
- Output Log에서 `[TacticalAI][Knowledge]` 캐싱/저장 로그 확인

## 대기

- LastKnownTargetLocation / LastHeardLocation 세분화
- 위치 기반 StateTree Condition 추가
- StateTree가 Knowledge Target을 읽도록 Condition 추가
- StateTree가 Knowledge Noise를 읽도록 Investigate 흐름 추가
- EQS 없이 안전 위치 임시 선택 테스트
- Reposition 위치 선택을 EQS 기반으로 교체
- EQS FindSafePosition Asset 구성
- EQS Context 작성
- `UEnvQueryTest_TacticalDangerScore` 작성
- Tactical Gameplay Tags 목록 작성
- 팀 단위 정보 공유 구조 작성
- 사망 후 시체/Collision/시각 연출 정리

## 완료

- `UTacticalHealthComponent` 피격/사망 Dynamic Multicast Delegate 추가
- `ATacticalCharacter`에서 Health Delegate를 BlueprintImplementableEvent로 전달
- `UTacticalAIDebugSubsystem` 추가
- `UTacticalAIDebugLibrary` 추가
- `UTacticalNoiseEmitterComponent`와 Debug Library 연결
- Noise 디버그 Draw/Log 전역 토글 함수 추가
- Noise 디버그 표시 모드를 `None/TextOnly/ShapeOnly/ShapeAndText`로 선택 가능하게 변경
- Noise 발생 위치/감지 반경 DrawDebug 표시와 로그 출력 추가
- 리팩토링 후 남은 Focus/Target 중복 갱신 호출 정리
- `UTacticalPerceptionHandlerComponent`로 Sight/Hearing 결과 처리 분리
- `ATacticalAIController` Perception 콜백은 Handler로 위임하는 facade로 변경
- `UTacticalTargetComponent`로 TargetActor 저장/거리 계산 분리
- `ATacticalAIController` Target 관련 함수는 StateTree 바인딩 유지를 위한 facade로 변경
- `UTacticalFocusComponent`로 AimLocation/FocusIntent/회전 정책 분리
- `ATacticalAIController` Focus 관련 함수는 StateTree 바인딩 유지를 위한 facade로 변경
- Tactical 폴더 구조 결정
- `Memory` 대신 `Knowledge` 계열 네이밍 사용 결정
- `Core` 대신 `Controller`, `Character`, `Types` 등으로 분리
- `GameplayTags` 모듈 추가
- `ATacticalAIController` 기본 파일 생성
- 중복 `TacticalAI` 폴더 제거
- Build.cs include path 정리
- `TacticalInfoTypes` 최소 구조 작성
- `TacticalDangerTypes` 최소 구조 작성
- `TaticalDangerTypes` 오타 파일명 정리
- `UTacticalKnowledgeComponent` 최소 구조 작성
- 주요 코드에 한글 주석 추가
- `FSTCondition_HasTacticalTarget` 작성
- `FSTCondition_TacticalDistanceToTargetLess` 작성
- `FSTCondition_TacticalDistanceToTargetGreater` 작성
- `FSTCondition_HasTacticalDangerNearby` 작성
- `FSTTask_AttackTacticalTarget` 최소 구조 작성
- `HasTacticalTarget`을 Controller TargetActor 기준으로 단순화
- MoveTo Destination 바인딩용 `GetTargetActorLocation()` 추가
- `ATacticalAIController` 팀 필터 추가
- `ATacticalAIController` Pawn 지역변수명 충돌 수정
- `ATacticalCharacter` 기본 AIBase 구성
- `ATacticalCharacter` TeamId 노출
- `ATacticalAIController`가 Possess 시 Pawn TeamId를 복사하도록 연결
- `ETacticalNoiseType`, `FTacticalNoiseSettings` 추가
- `UTacticalNoiseEmitterComponent` 추가
- `ATacticalCharacter`에 TacticalNoiseEmitter 기본 컴포넌트 추가
- Attack Task에서 총소리 Noise 발생 연결
- HearingRange를 총소리 테스트용으로 4000으로 조정
- Hearing 감지 로그 추가
- `ATacticalCharacter`에 TacticalKnowledge 기본 컴포넌트 추가
- `ATacticalAIController`에 CachedKnowledge 추가
- Possess 시 Pawn의 KnowledgeComponent 캐싱
- Sight 성공 정보를 Knowledge에 저장
- Hearing 성공 정보를 Knowledge에 저장
- Knowledge 저장 로그 추가
- `UTacticalHealthComponent` 추가
- `ATacticalCharacter`에 TacticalHealth 기본 컴포넌트 추가
- Attack Task에서 Target Health에 데미지 적용
- 사망한 TargetActor 해제
- Controller가 사망한 Actor를 Target으로 잡지 않도록 필터 추가
- Health 데미지/사망 로그 추가
- `UTacticalReactionComponent` 제거
- Attack Task에서 Reaction 호출 제거
- `TacticalMoveLocation` Controller 저장 API 추가
- `Attack Once Tactical Target` Task 추가
- `Select Simple Reposition Location` Task 추가
- 단순 좌/우 랜덤 회피 위치를 NavMesh에 투영
- `NavigationSystem` 모듈 추가
- `SetTargetActor()`에서 Target Focus를 같이 설정하도록 변경
- Attack Task 종료 시 Focus를 기본으로 지우지 않도록 변경
- `TacticalAimLocation` 저장/조회 API 추가
- `TacticalFocusRotationSpeed` 저장/조회 API 추가
- `UpdateTacticalFocus()`에서 TargetActor/AimLocation 우선순위로 Focus 갱신
- `Update Tactical Focus` Global Task 추가
- `Set Tactical Focus Rotation Speed` Task 추가
- `ETacticalMode`, `ETacticalMovementIntent`, `ETacticalFocusIntent` 추가
- Controller에 현재 Mode/MovementIntent/FocusIntent 저장 API 추가
- `UpdateTacticalFocus()`가 `FocusIntent`를 기준으로 회전 정책을 선택하도록 변경
- `Set Tactical Mode` Task 추가
- `Set Tactical Movement Intent` Task 추가
- `Set Tactical Focus Intent` Task 추가
- `TacticalObjectiveLocation` 저장/조회 API 추가
- `TacticalPatrolLocations` 저장/진행 API 추가
- `UTacticalObjectiveComponent`로 Objective/Patrol/MoveLocation 로직 1차 분리
- `ATacticalAIController` Objective 관련 함수는 StateTree 바인딩 유지를 위한 facade로 변경
- `ATacticalCharacter`에 초기 Objective/Patrol 설정 추가
- `Has Tactical Objective` Condition 추가
- `Is At Tactical Objective` Condition 추가
- `Advance Tactical Patrol Location` Task 추가

## 보류

- Controller의 위치 기반 전술 데이터 확장
- TacticalMemory 스타일의 장기 기억 구조
- 위험도 시간 감소 및 만료 처리 고도화
- AI 성향/능력치에 따른 위험도 가중치
- 공격 애니메이션/무기/데미지 처리
- 엄폐 후보 위치 수집
- 팀 단위 정보 공유 매니저

## 최근 완료

### Tactical AI Debug Subsystem 전환

- `UTacticalAIDebugSubsystem`을 WorldSubsystem으로 구성
- `UTacticalAIDebugLibrary`를 추가해 static 함수로 Subsystem 호출을 감쌈
- `SetNoiseDebugDisplayMode`로 Noise 디버그 표시 모드 전환 가능
- `SetNoiseDebugLogEnabled`로 Output Log 출력 전역 토글 가능
- `ATacticalCharacter`의 TacticalDebug 컴포넌트 의존성 제거
- `UTacticalNoiseEmitterComponent`가 Noise 발생 시 Debug Library에 위치/범위 전달
- 발걸음/총소리 Noise 위치와 감지 반경을 DrawDebug 구체로 표시
- `[TacticalAI][Debug][Noise]` 로그 추가

### Health Delegate 및 BP 이벤트 연결

- `UTacticalHealthComponent`에 `OnDamaged(float HealthPercent)`, `OnDeath()` Delegate 추가
- `ApplyDamage()`에서 체력 감소 후 피격 Delegate를 발행하고, 0 이하가 되면 사망 Delegate 발행
- `ATacticalCharacter::BeginPlay()`에서 Health Delegate를 바인딩
- `HandleDamaged`, `HandleDeath`가 `BP_OnDamaged`, `BP_OnDeath` BlueprintImplementableEvent를 호출
- HealthComponent는 Character/BP를 직접 호출하지 않는 독립 컴포넌트로 유지

### 리팩토링 후속 정리

- `SetTargetActor()`와 `ClearTargetActor()`에서 Focus 갱신 중복 호출 제거
- Perception Handler에서 Sight 성공 시 Target 설정 후 Aim/Focus를 중복 갱신하던 코드 제거
- Hearing 처리에서 Target 보유 여부에 따라 Focus 갱신이 한 번만 일어나도록 정리
- Attack Task의 Focus 종료 처리를 직접 `ClearFocus()` 대신 `SetTacticalFocusIntent(None)` 흐름으로 정리

### Perception Handler Component 리팩토링

- `UTacticalPerceptionHandlerComponent` 추가 및 Controller 기본 컴포넌트로 연결
- Sight/Hearing 성공/실패 처리 로직을 Controller에서 Handler 컴포넌트로 이동
- Sight는 Target/AimLocation/Knowledge Target 정보로, Hearing은 AimLocation/Knowledge Noise 정보로 해석
- Controller의 `HandleTargetPerceptionUpdated()`는 엔진 델리게이트를 Handler로 넘기는 역할만 담당
- Perception 설정 생성과 StateTree/Blueprint 기존 바인딩은 유지

### Target Component 리팩토링

- `UTacticalTargetComponent` 추가 및 Controller 기본 컴포넌트로 연결
- TargetActor 저장, 해제, 거리 계산, 위치 조회를 Controller에서 Target 컴포넌트로 이동
- Controller의 Target 관련 함수명은 유지하고 내부만 컴포넌트 위임으로 변경
- Focus 갱신 흐름은 기존과 동일하게 유지
- StateTree 기존 Condition/Task/Blueprint 바인딩은 유지되는 형태로 정리

### Focus Component 리팩토링

- `UTacticalFocusComponent` 추가 및 Controller 기본 컴포넌트로 연결
- AimLocation, FocusIntent, Focus 회전 속도를 Controller에서 Focus 컴포넌트로 이동
- Controller의 Focus 관련 함수명은 유지하고 내부만 컴포넌트 위임으로 변경
- `UpdateTacticalFocus()`는 TargetActor를 Focus 컴포넌트에 전달하는 facade로 축소
- StateTree 기존 Task/Blueprint 바인딩은 유지되는 형태로 정리

### Objective Component 리팩토링

- `UTacticalObjectiveComponent` 추가
- `TacticalMoveLocation`, `TacticalObjectiveLocation`, Patrol 목록/인덱스를 Controller에서 컴포넌트로 이동
- Controller의 기존 Objective/Patrol/MoveLocation 함수명은 유지하고 내부만 컴포넌트에 위임
- StateTree 기존 바인딩을 최대한 유지하는 방식으로 1차 분리

### Tactical Mode / Intent 분리

- `TacticalStateTypes.h`에 `ETacticalMode`, `ETacticalMovementIntent`, `ETacticalFocusIntent` 추가
- Controller가 현재 전술 모드, 이동 의도, 시야 의도를 보관하도록 확장
- `FocusIntent = MoveDirection`이면 이동 방향 회전, `Target/AimLocation`이면 Focus 방향 회전으로 분기
- StateTree용 `Set Tactical Mode`, `Set Tactical Movement Intent`, `Set Tactical Focus Intent` Task 추가
- Sight 성공 시 FocusIntent를 Target으로, Hearing 성공 시 Target이 없으면 AimLocation으로 설정

### Objective 및 Patrol 기본 목표

- Controller에 `TacticalObjectiveLocation`과 Objective 도착 반경 추가
- Controller에 `TacticalPatrolLocations`와 현재 순찰 인덱스 추가
- Objective 설정 시 `TacticalMoveLocation`도 함께 갱신해서 MoveTo 바인딩을 재사용하도록 처리
- Character에 레벨/BP용 `InitialObjectiveLocation`, `InitialPatrolLocations` 추가
- Controller Possess 시 Character의 초기 Objective/Patrol 설정을 가져오도록 연결
- StateTree용 `Has Tactical Objective`, `Is At Tactical Objective` Condition 추가
- Patrol MoveTo 완료 후 다음 지점으로 넘기는 `Advance Tactical Patrol Location` Task 추가

### Tactical Focus Global Task

- Controller에 `TacticalAimLocation`과 `TacticalFocusRotationSpeed` 추가
- Sight 성공 시 TargetActor와 AimLocation을 함께 갱신
- Hearing 성공 시 TargetActor는 건드리지 않고 AimLocation만 갱신
- Global Task용 `Update Tactical Focus` 추가
- 상태별 회전 속도 조절용 `Set Tactical Focus Rotation Speed` 추가
- `UpdateTacticalFocus()`에서 CharacterMovement 회전 정책을 Focus 기준으로 맞추도록 처리

### Target Focus 유지

- `ATacticalAIController::SetTargetActor()`가 TargetActor 저장과 AimLocation/FocusIntent 갱신을 함께 처리
- TargetActor가 사라질 때만 Gameplay Focus를 정리하도록 흐름 정리
- Attack/AttackOnce Task의 `bClearFocusOnExit` 기본값을 false로 변경
- 공격 후 이동/대기 상태에서도 인지한 상대를 바라보는 흐름을 테스트할 수 있게 정리

### AttackOnce 및 Reposition 구성

- 한 발 쏘고 즉시 완료되는 `Attack Once Tactical Target` Task 추가
- 공격 후 이동할 위치만 계산하는 `Select Simple Reposition Location` Task 추가
- Controller에 `TacticalMoveLocation` 저장/조회 API 추가
- 선택 위치는 Target 기준 좌/우 측면과 약간의 후퇴 방향을 섞어 계산
- NavMesh 투영으로 MoveTo 실패 가능성을 줄임
- 실제 이동은 별도 `MoveToReposition` State에서 `AIController.TacticalMoveLocation`을 Destination으로 사용

### TacticalReactionComponent 제거

- 테스트용 Reaction 컴포넌트 파일 삭제
- `ATacticalCharacter` 기본 컴포넌트에서 Reaction 제거
- Attack Task의 Reaction 파라미터와 호출 제거
- 공격 결과는 Health/Death 로그로 확인하도록 정리

### TacticalHealthComponent 추가

- 체력/사망 상태 관리 컴포넌트 추가
- `ATacticalCharacter`에 기본 컴포넌트로 연결
- Attack Task에서 Target에게 테스트 데미지 적용
- HP가 0이 되면 이동 정지 및 사망 로그 출력
- 사망한 Actor는 Hostile Target으로 잡지 않도록 필터링

### TacticalKnowledgeComponent 연결

- `ATacticalCharacter`에 기본 Knowledge 컴포넌트 추가
- `ATacticalAIController`가 Possess 시 Knowledge 컴포넌트 캐싱
- Sight 성공 시 TargetActor/위치를 Knowledge에 저장
- Hearing 성공 시 소리 위치를 Knowledge에 저장
- Output Log에서 Knowledge 캐싱/저장 로그 확인 가능

### TacticalNoiseEmitterComponent 추가

- 발걸음/총소리 Hearing Noise 발생 컴포넌트 추가
- 발걸음은 이동 중 일정 간격으로 발생
- 총소리는 Attack Task 진입 시 발생
- 소리 타입별 Loudness/MaxRange/Tag 설정 가능
- Hearing 감지 로그 추가
