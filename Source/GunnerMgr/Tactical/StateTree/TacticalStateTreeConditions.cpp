// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalStateTreeConditions.h"

#include "TacticalAIController.h"
#include "TacticalKnowledgeComponent.h"
#include "StateTreeExecutionContext.h"

bool FSTCondition_HasTacticalTarget::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);

	// 최소 테스트에서는 Controller의 확정 TargetActor만 Target으로 판단한다.
	return InstanceData.Controller && InstanceData.Controller->HasTargetActor();
}

#if WITH_EDITOR
FText FSTCondition_HasTacticalTarget::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Has Tactical Target</b>"));
}
#endif

bool FSTCondition_TacticalDistanceToTargetLess::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller || !InstanceData.Controller->HasTargetActor())
	{
		return false;
	}

	// 현재 TargetActor까지의 거리가 지정 거리보다 가까운지 확인한다.
	return InstanceData.Controller->GetDistanceToTarget() < InstanceData.Distance;
}

#if WITH_EDITOR
FText FSTCondition_TacticalDistanceToTargetLess::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Distance To Tactical Target Less</b>"));
}
#endif

bool FSTCondition_TacticalDistanceToTargetGreater::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller || !InstanceData.Controller->HasTargetActor())
	{
		return false;
	}

	// 현재 TargetActor까지의 거리가 지정 거리보다 먼지 확인한다.
	return InstanceData.Controller->GetDistanceToTarget() > InstanceData.Distance;
}

#if WITH_EDITOR
FText FSTCondition_TacticalDistanceToTargetGreater::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Distance To Tactical Target Greater</b>"));
}
#endif

bool FSTCondition_HasTacticalDangerNearby::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Knowledge || !InstanceData.QueryActor)
	{
		return false;
	}

	// QueryActor 위치를 기준으로 근처 위험 구역이 있는지 확인한다.
	return InstanceData.Knowledge->HasDangerNearby(InstanceData.QueryActor->GetActorLocation(), InstanceData.CheckRadius);
}

bool FSTCondition_HasTacticalObjective::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);

	// 기본 목표 또는 순찰 지점이 있으면 비전투 상태에서 이동할 목적이 있다고 판단한다.
	return InstanceData.Controller && InstanceData.Controller->HasTacticalObjectiveLocation();
}

bool FSTCondition_IsAtTacticalObjective::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller)
	{
		return false;
	}

	// MoveTo 완료 외에 별도 조건으로 목표 도착을 판단할 때 사용한다.
	return InstanceData.Controller->IsAtTacticalObjective(InstanceData.AcceptanceRadiusOverride);
}

#if WITH_EDITOR
FText FSTCondition_HasTacticalDangerNearby::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Has Tactical Danger Nearby</b>"));
}

FText FSTCondition_HasTacticalObjective::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Has Tactical Objective</b>"));
}

FText FSTCondition_IsAtTacticalObjective::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Is At Tactical Objective</b>"));
}
#endif
