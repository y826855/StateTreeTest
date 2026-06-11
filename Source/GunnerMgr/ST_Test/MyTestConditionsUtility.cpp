#include "MyTestConditionsUtility.h"

#include "StateTreeExecutionContext.h"

bool FTestHasTargetCondition::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FTestHasTargetConditionInstanceData& InstanceData = Context.GetInstanceData(*this);

	const bool bHasTarget = IsValid(InstanceData.TargetActor);

	UE_LOG(LogTemp, Warning, TEXT("[StateTree] HasTarget = %s / TargetActor = %s"),
		bHasTarget ? TEXT("True") : TEXT("False"),
		*GetNameSafe(InstanceData.TargetActor));

	return bHasTarget;
}
bool FDistanceLessCondition::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData =
		Context.GetInstanceData(*this);

	if (!IsValid(InstanceData.SourceActor))
	{
		return false;
	}

	if (!IsValid(InstanceData.TargetActor))
	{
		return false;
	}

	const float CurrentDistance = FVector::Dist(
		InstanceData.SourceActor->GetActorLocation(),
		InstanceData.TargetActor->GetActorLocation());

	return CurrentDistance <= InstanceData.Distance;
}

bool FDistanceGreaterCondition::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData =
	Context.GetInstanceData(*this);

	if (!IsValid(InstanceData.SourceActor))
	{
		return false;
	}

	if (!IsValid(InstanceData.TargetActor))
	{
		return false;
	}

	const float CurrentDistance = FVector::Dist(
		InstanceData.SourceActor->GetActorLocation(),
		InstanceData.TargetActor->GetActorLocation());

	return CurrentDistance > InstanceData.Distance;
}
