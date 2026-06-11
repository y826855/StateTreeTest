// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "StateTreeTaskBase.h"
#include "TacticalStateTypes.h"
#include "TacticalStateTreeTasks.generated.h"

class ATacticalAIController;

USTRUCT()
struct FTacticalAttackTargetTaskInstanceData
{
	GENERATED_BODY()

	/** 공격 대상 Focus와 Target 정보를 제공하는 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** true면 Target이 유지되는 동안 Task를 Running으로 유지한다. */
	UPROPERTY(EditAnywhere, Category = "Parameter")
	bool bKeepRunningWhileTargetIsValid = true;

	/** ExitState에서 Gameplay Focus를 정리할지 여부. 기본은 Target을 계속 바라보게 두기 위해 false다. */
	UPROPERTY(EditAnywhere, Category = "Parameter")
	bool bClearFocusOnExit = false;

	/** Attack 진입 시 Target에게 적용할 테스트 데미지 */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0"))
	float DamageAmount = 25.0f;
};

USTRUCT()
struct FTacticalAttackOnceTaskInstanceData
{
	GENERATED_BODY()

	/** 공격 대상 Focus와 Target 정보를 제공하는 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** ExitState에서 Gameplay Focus를 정리할지 여부. 기본은 Target을 계속 바라보게 두기 위해 false다. */
	UPROPERTY(EditAnywhere, Category = "Parameter")
	bool bClearFocusOnExit = false;

	/** 한 발 공격으로 Target에게 적용할 테스트 데미지 */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0"))
	float DamageAmount = 25.0f;
};

USTRUCT()
struct FTacticalSelectRepositionLocationTaskInstanceData
{
	GENERATED_BODY()

	/** 회피 위치를 계산하고 저장할 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** 회피 이동 최소 거리 */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0"))
	float MinDistance = 300.0f;

	/** 회피 이동 최대 거리 */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0"))
	float MaxDistance = 600.0f;

	/** Target 반대 방향을 얼마나 섞을지. 값이 클수록 뒤로 빠지는 느낌이 강해진다. */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0"))
	float AwayFromTargetWeight = 0.35f;

	/** NavMesh 투영 시 사용할 검색 범위 */
	UPROPERTY(EditAnywhere, Category = "Parameter")
	FVector ProjectionExtent = FVector(250.0f, 250.0f, 300.0f);

	/** NavMesh 위치 찾기 재시도 횟수 */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "1"))
	int32 MaxProjectionAttempts = 6;
};

USTRUCT()
struct FTacticalUpdateFocusTaskInstanceData
{
	GENERATED_BODY()

	/** Focus를 갱신할 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** Global Task 진입 시 적용할 기본 회전 속도 */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0"))
	float DefaultFocusRotationSpeed = 540.0f;
};

USTRUCT()
struct FTacticalSetFocusRotationSpeedTaskInstanceData
{
	GENERATED_BODY()

	/** 회전 속도를 저장할 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** 현재 State에서 사용할 Focus 회전 속도 */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0"))
	float FocusRotationSpeed = 540.0f;
};

USTRUCT()
struct FTacticalAdvancePatrolTaskInstanceData
{
	GENERATED_BODY()

	/** 순찰 지점 인덱스를 관리하는 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;
};

USTRUCT()
struct FTacticalSetModeTaskInstanceData
{
	GENERATED_BODY()

	/** TacticalMode를 저장할 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** 현재 State가 의미하는 상위 전술 상태 */
	UPROPERTY(EditAnywhere, Category = "Parameter")
	ETacticalMode TacticalMode = ETacticalMode::Idle;
};

USTRUCT()
struct FTacticalSetMovementIntentTaskInstanceData
{
	GENERATED_BODY()

	/** MovementIntent를 저장할 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** 현재 State의 이동 의도 */
	UPROPERTY(EditAnywhere, Category = "Parameter")
	ETacticalMovementIntent MovementIntent = ETacticalMovementIntent::None;
};

USTRUCT()
struct FTacticalSetFocusIntentTaskInstanceData
{
	GENERATED_BODY()

	/** FocusIntent를 저장할 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** 현재 State의 시야/조준 의도 */
	UPROPERTY(EditAnywhere, Category = "Parameter")
	ETacticalFocusIntent FocusIntent = ETacticalFocusIntent::None;
};

/**
 * StateTree Global Task로 사용하며, TargetActor/AimLocation을 기준으로 시야 Focus를 계속 갱신한다.
 * 이동 State와 별개로 바라볼 대상을 유지하기 위한 Task다.
 */
USTRUCT(meta = (DisplayName = "Update Tactical Focus", Category = "Tactical"))
struct FSTTask_UpdateTacticalFocus : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalUpdateFocusTaskInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

/**
 * State별로 Focus 회전 속도를 바꾸기 위한 즉시 완료 Task.
 * 예: 공격 상태는 빠르게, 조사/순찰 상태는 느리게 돌도록 조절한다.
 */
USTRUCT(meta = (DisplayName = "Set Tactical Focus Rotation Speed", Category = "Tactical"))
struct FSTTask_SetTacticalFocusRotationSpeed : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalSetFocusRotationSpeedTaskInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

/**
 * 현재 순찰 지점을 다음 지점으로 넘기고, 새 지점을 Objective/MoveLocation으로 설정한다.
 * Patrol MoveTo 완료 후 다음 순찰 목표를 잡을 때 사용한다.
 */
USTRUCT(meta = (DisplayName = "Advance Tactical Patrol Location", Category = "Tactical"))
struct FSTTask_AdvanceTacticalPatrolLocation : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalAdvancePatrolTaskInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

/** StateTree State 진입 시 Controller의 전술 모드 요약값을 갱신한다. */
USTRUCT(meta = (DisplayName = "Set Tactical Mode", Category = "Tactical"))
struct FSTTask_SetTacticalMode : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalSetModeTaskInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

/** StateTree State 진입 시 Controller의 이동 의도를 갱신한다. */
USTRUCT(meta = (DisplayName = "Set Tactical Movement Intent", Category = "Tactical"))
struct FSTTask_SetTacticalMovementIntent : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalSetMovementIntentTaskInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

/** StateTree State 진입 시 Controller의 시야/조준 의도를 갱신한다. */
USTRUCT(meta = (DisplayName = "Set Tactical Focus Intent", Category = "Tactical"))
struct FSTTask_SetTacticalFocusIntent : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalSetFocusIntentTaskInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

/**
 * 확정 Target에게 공격 처리를 수행하는 StateTree Task.
 * 현재는 Focus, 총소리 Noise, Health 데미지를 담당한다.
 */
USTRUCT(meta = (DisplayName = "Attack Tactical Target", Category = "Tactical"))
struct FSTTask_AttackTacticalTarget : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalAttackTargetTaskInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

/**
 * Target에게 한 발 공격하고 즉시 Succeeded를 반환하는 Task.
 * AttackOnce -> Reposition 흐름에 사용한다.
 */
USTRUCT(meta = (DisplayName = "Attack Once Tactical Target", Category = "Tactical"))
struct FSTTask_AttackOnceTacticalTarget : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalAttackOnceTaskInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

/**
 * Target 기준 좌/우 측면으로 단순 회피 이동 위치를 계산한다.
 * 계산된 위치는 Controller.TacticalMoveLocation에 저장한다.
 */
USTRUCT(meta = (DisplayName = "Select Simple Reposition Location", Category = "Tactical"))
struct FSTTask_SelectSimpleRepositionLocation : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalSelectRepositionLocationTaskInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};
