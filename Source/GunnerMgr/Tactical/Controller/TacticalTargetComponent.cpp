// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalTargetComponent.h"

#include "AIController.h"
#include "GameFramework/Pawn.h"

UTacticalTargetComponent::UTacticalTargetComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTacticalTargetComponent::SetTargetActor(AActor* NewTargetActor)
{
	TargetActor = NewTargetActor;
}

void UTacticalTargetComponent::ClearTargetActor()
{
	TargetActor = nullptr;
}

AActor* UTacticalTargetComponent::GetTargetActor() const
{
	return TargetActor;
}

bool UTacticalTargetComponent::HasTargetActor() const
{
	return IsValid(TargetActor);
}

float UTacticalTargetComponent::GetDistanceToTarget() const
{
	const AAIController* OwnerController = GetOwnerAIController();
	const APawn* ControlledPawn = OwnerController ? OwnerController->GetPawn() : nullptr;
	if (!ControlledPawn || !IsValid(TargetActor))
	{
		// 거리 조건이 실수로 통과하지 않도록 Target이 없으면 충분히 큰 값을 반환한다.
		return TNumericLimits<float>::Max();
	}

	return FVector::Distance(ControlledPawn->GetActorLocation(), TargetActor->GetActorLocation());
}

FVector UTacticalTargetComponent::GetTargetActorLocation() const
{
	// MoveTo Destination 바인딩용 위치 함수. Target이 없으면 ZeroVector를 반환한다.
	return IsValid(TargetActor) ? TargetActor->GetActorLocation() : FVector::ZeroVector;
}

AAIController* UTacticalTargetComponent::GetOwnerAIController() const
{
	return Cast<AAIController>(GetOwner());
}
