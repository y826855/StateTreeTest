// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalObjectiveComponent.h"

#include "AIController.h"
#include "GameFramework/Pawn.h"

UTacticalObjectiveComponent::UTacticalObjectiveComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTacticalObjectiveComponent::SetTacticalMoveLocation(const FVector& NewMoveLocation)
{
	TacticalMoveLocation = NewMoveLocation;
	bHasTacticalMoveLocation = true;
}

void UTacticalObjectiveComponent::ClearTacticalMoveLocation()
{
	TacticalMoveLocation = FVector::ZeroVector;
	bHasTacticalMoveLocation = false;
}

bool UTacticalObjectiveComponent::HasTacticalMoveLocation() const
{
	return bHasTacticalMoveLocation;
}

FVector UTacticalObjectiveComponent::GetTacticalMoveLocation() const
{
	return TacticalMoveLocation;
}

void UTacticalObjectiveComponent::SetTacticalObjectiveLocation(const FVector& NewObjectiveLocation)
{
	TacticalObjectiveLocation = NewObjectiveLocation;
	bHasTacticalObjectiveLocation = true;

	// Objective는 기본 이동 목표이므로 StateTree MoveTo에서 바로 쓸 수 있게 이동 위치에도 반영한다.
	SetTacticalMoveLocation(NewObjectiveLocation);
}

void UTacticalObjectiveComponent::ClearTacticalObjectiveLocation()
{
	TacticalObjectiveLocation = FVector::ZeroVector;
	bHasTacticalObjectiveLocation = false;
}

bool UTacticalObjectiveComponent::HasTacticalObjectiveLocation() const
{
	return bHasTacticalObjectiveLocation;
}

FVector UTacticalObjectiveComponent::GetTacticalObjectiveLocation() const
{
	return TacticalObjectiveLocation;
}

float UTacticalObjectiveComponent::GetDistanceToTacticalObjective() const
{
	const APawn* ControlledPawn = GetControlledPawn();
	if (!ControlledPawn || !bHasTacticalObjectiveLocation)
	{
		return TNumericLimits<float>::Max();
	}

	return FVector::Distance(ControlledPawn->GetActorLocation(), TacticalObjectiveLocation);
}

bool UTacticalObjectiveComponent::IsAtTacticalObjective(float OverrideAcceptanceRadius) const
{
	if (!bHasTacticalObjectiveLocation)
	{
		return false;
	}

	const float AcceptanceRadius = OverrideAcceptanceRadius >= 0.0f
		? OverrideAcceptanceRadius
		: TacticalObjectiveAcceptanceRadius;
	return GetDistanceToTacticalObjective() <= AcceptanceRadius;
}

void UTacticalObjectiveComponent::SetTacticalPatrolLocations(const TArray<FVector>& NewPatrolLocations)
{
	TacticalPatrolLocations = NewPatrolLocations;
	CurrentPatrolLocationIndex = 0;

	if (HasTacticalPatrolLocation())
	{
		// 순찰 시작 지점을 기본 Objective로 지정해서 기존 MoveToObjective 흐름을 재사용한다.
		SetTacticalObjectiveLocation(GetCurrentTacticalPatrolLocation());
	}
}

void UTacticalObjectiveComponent::ClearTacticalPatrolLocations()
{
	TacticalPatrolLocations.Reset();
	CurrentPatrolLocationIndex = 0;
}

bool UTacticalObjectiveComponent::AdvanceTacticalPatrolLocation()
{
	if (!HasTacticalPatrolLocation())
	{
		return false;
	}

	CurrentPatrolLocationIndex = (CurrentPatrolLocationIndex + 1) % TacticalPatrolLocations.Num();
	SetTacticalObjectiveLocation(GetCurrentTacticalPatrolLocation());
	return true;
}

bool UTacticalObjectiveComponent::HasTacticalPatrolLocation() const
{
	return TacticalPatrolLocations.Num() > 0 && TacticalPatrolLocations.IsValidIndex(CurrentPatrolLocationIndex);
}

FVector UTacticalObjectiveComponent::GetCurrentTacticalPatrolLocation() const
{
	return HasTacticalPatrolLocation()
		? TacticalPatrolLocations[CurrentPatrolLocationIndex]
		: FVector::ZeroVector;
}

APawn* UTacticalObjectiveComponent::GetControlledPawn() const
{
	const AAIController* OwnerController = Cast<AAIController>(GetOwner());
	return OwnerController ? OwnerController->GetPawn() : nullptr;
}
