// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "StateTreeConditionBase.h"
#include "TacticalStateTreeConditions.generated.h"

class AActor;
class ATacticalAIController;
class UTacticalKnowledgeComponent;

USTRUCT()
struct FTacticalTargetConditionInstanceData
{
	GENERATED_BODY()

	/** TargetActor를 직접 확인할 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** Controller에 확정 Target이 없을 때 보조로 확인할 전술 정보 저장소 */
	//UPROPERTY(EditAnywhere, Category = "Context")
	//TObjectPtr<UTacticalKnowledgeComponent> Knowledge;
};

USTRUCT(meta = (DisplayName = "Has Tactical Target", Category = "Tactical"))
struct FSTCondition_HasTacticalTarget : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalTargetConditionInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

USTRUCT()
struct FTacticalDistanceToTargetConditionInstanceData
{
	GENERATED_BODY()

	/** 거리 계산에 사용할 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** TargetActor와 비교할 기준 거리 */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0", Units = "cm"))
	float Distance = 500.0f;
};

USTRUCT(meta = (DisplayName = "Distance To Tactical Target Less", Category = "Tactical"))
struct FSTCondition_TacticalDistanceToTargetLess : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalDistanceToTargetConditionInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

USTRUCT(meta = (DisplayName = "Distance To Tactical Target Greater", Category = "Tactical"))
struct FSTCondition_TacticalDistanceToTargetGreater : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalDistanceToTargetConditionInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

USTRUCT()
struct FTacticalDangerNearbyConditionInstanceData
{
	GENERATED_BODY()

	/** 위험 정보를 조회할 전술 정보 저장소 */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<UTacticalKnowledgeComponent> Knowledge;

	/** 이 Actor의 위치를 기준으로 주변 위험을 확인한다 */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<AActor> QueryActor;

	/** 위험 반경에 추가로 더해 볼 검사 반경 */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0", Units = "cm"))
	float CheckRadius = 0.0f;
};

USTRUCT()
struct FTacticalObjectiveConditionInstanceData
{
	GENERATED_BODY()

	/** Objective/Patrol 정보를 보유한 Tactical AI Controller */
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ATacticalAIController> Controller;

	/** 목표 도착 여부를 확인할 때 사용할 반경. 음수면 Controller 기본값을 사용한다. */
	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (Units = "cm"))
	float AcceptanceRadiusOverride = -1.0f;
};

USTRUCT(meta = (DisplayName = "Has Tactical Objective", Category = "Tactical"))
struct FSTCondition_HasTacticalObjective : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalObjectiveConditionInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

USTRUCT(meta = (DisplayName = "Is At Tactical Objective", Category = "Tactical"))
struct FSTCondition_IsAtTacticalObjective : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalObjectiveConditionInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};

USTRUCT(meta = (DisplayName = "Has Tactical Danger Nearby", Category = "Tactical"))
struct FSTCondition_HasTacticalDangerNearby : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTacticalDangerNearbyConditionInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;

#if WITH_EDITOR
	virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif
};
