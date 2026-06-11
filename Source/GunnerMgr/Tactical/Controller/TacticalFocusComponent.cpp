// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalFocusComponent.h"

#include "AIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UTacticalFocusComponent::UTacticalFocusComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTacticalFocusComponent::SetTacticalAimLocation(const FVector& NewAimLocation)
{
	TacticalAimLocation = NewAimLocation;
	bHasTacticalAimLocation = true;
}

void UTacticalFocusComponent::ClearTacticalAimLocation()
{
	TacticalAimLocation = FVector::ZeroVector;
	bHasTacticalAimLocation = false;
}

bool UTacticalFocusComponent::HasTacticalAimLocation() const
{
	return bHasTacticalAimLocation;
}

FVector UTacticalFocusComponent::GetTacticalAimLocation() const
{
	return TacticalAimLocation;
}

void UTacticalFocusComponent::SetTacticalFocusRotationSpeed(float NewRotationSpeed)
{
	TacticalFocusRotationSpeed = FMath::Max(0.0f, NewRotationSpeed);
}

float UTacticalFocusComponent::GetTacticalFocusRotationSpeed() const
{
	return TacticalFocusRotationSpeed;
}

void UTacticalFocusComponent::SetTacticalFocusIntent(ETacticalFocusIntent NewFocusIntent)
{
	CurrentFocusIntent = NewFocusIntent;
}

ETacticalFocusIntent UTacticalFocusComponent::GetTacticalFocusIntent() const
{
	return CurrentFocusIntent;
}

void UTacticalFocusComponent::UpdateTacticalFocus(AActor* TargetActor)
{
	AAIController* OwnerController = GetOwnerAIController();
	if (!OwnerController)
	{
		return;
	}

	UCharacterMovementComponent* MovementComponent = nullptr;
	if (ACharacter* ControlledCharacter = Cast<ACharacter>(OwnerController->GetPawn()))
	{
		MovementComponent = ControlledCharacter->GetCharacterMovement();
	}

	if (CurrentFocusIntent == ETacticalFocusIntent::MoveDirection)
	{
		if (MovementComponent)
		{
			// 이동 방향을 보는 상태에서는 Focus를 비우고 CharacterMovement 회전에 맡긴다.
			MovementComponent->bOrientRotationToMovement = true;
			MovementComponent->bUseControllerDesiredRotation = false;
			MovementComponent->RotationRate.Yaw = TacticalFocusRotationSpeed;
		}

		OwnerController->ClearFocus(EAIFocusPriority::Gameplay);
		return;
	}

	if (MovementComponent)
	{
		// Target/AimLocation을 보는 상태에서는 MoveTo의 이동 방향보다 Focus 방향 회전을 우선한다.
		MovementComponent->bOrientRotationToMovement = false;
		MovementComponent->bUseControllerDesiredRotation = true;
		MovementComponent->RotationRate.Yaw = TacticalFocusRotationSpeed;
	}

	switch (CurrentFocusIntent)
	{
	case ETacticalFocusIntent::Target:
		if (IsValid(TargetActor))
		{
			OwnerController->SetFocus(TargetActor);
			return;
		}
		break;

	case ETacticalFocusIntent::AimLocation:
	case ETacticalFocusIntent::Scan:
		if (bHasTacticalAimLocation)
		{
			// 소리/마지막 목격 위치처럼 Actor가 없는 전술 정보는 FocalPoint로 바라본다.
			OwnerController->SetFocalPoint(TacticalAimLocation, EAIFocusPriority::Gameplay);
			return;
		}
		break;

	case ETacticalFocusIntent::None:
	case ETacticalFocusIntent::Ally:
	default:
		break;
	}

	OwnerController->ClearFocus(EAIFocusPriority::Gameplay);
}

AAIController* UTacticalFocusComponent::GetOwnerAIController() const
{
	return Cast<AAIController>(GetOwner());
}
