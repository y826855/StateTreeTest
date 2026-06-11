#pragma once


#include "StateTreeConditionBase.h"
#include "MyTestConditionsUtility.generated.h"

USTRUCT()
struct FTestHasTargetConditionInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> TargetActor = nullptr;
};
//이 Struct를 StateTree가 저장하고 관리할 수 있게 등록
STATETREE_POD_INSTANCEDATA(FTestHasTargetConditionInstanceData);

USTRUCT(meta = (DisplayName = "HasTarget", Category = "Test"))
struct FTestHasTargetCondition : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FTestHasTargetConditionInstanceData;

	//내가 사용할 데이터 박스가 뭔지 알려줌
	virtual const UStruct* GetInstanceDataType() const override
	{ return FInstanceDataType::StaticStruct(); }

	virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;
};


USTRUCT()
struct FDistanceToActorConditionInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> SourceActor = nullptr;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> TargetActor = nullptr;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float Distance = 300.f;
};

STATETREE_POD_INSTANCEDATA(FDistanceToActorConditionInstanceData);

/**
 * SourceActor와 TargetActor 사이의 거리를 체크
 */

USTRUCT(meta = (DisplayName = "Distance To Actor Less", Category = "Test"))
struct FDistanceLessCondition : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FDistanceToActorConditionInstanceData;

	virtual const UStruct* GetInstanceDataType() const override
	{
		return FInstanceDataType::StaticStruct();
	}

	virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;
};

USTRUCT(meta = (DisplayName = "Distance To Actor Greater", Category = "Test"))
struct FDistanceGreaterCondition : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FDistanceToActorConditionInstanceData;

	virtual const UStruct* GetInstanceDataType() const override
	{
		return FInstanceDataType::StaticStruct();
	}

	virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;
};