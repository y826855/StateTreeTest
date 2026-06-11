// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalCharacter.h"

#include "TacticalAIController.h"
#include "TacticalHealthComponent.h"
#include "TacticalKnowledgeComponent.h"
#include "TacticalNoiseEmitterComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ATacticalCharacter::ATacticalCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	TacticalNoiseEmitter = CreateDefaultSubobject<UTacticalNoiseEmitterComponent>(TEXT("TacticalNoiseEmitter"));
	TacticalKnowledge = CreateDefaultSubobject<UTacticalKnowledgeComponent>(TEXT("TacticalKnowledge"));
	TacticalHealth = CreateDefaultSubobject<UTacticalHealthComponent>(TEXT("TacticalHealth"));

	// 배치/스폰된 TacticalCharacter는 기본적으로 TacticalAIController에게 빙의된다.
	AIControllerClass = ATacticalAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	// 추적 테스트에서 회전은 Controller Focus를 따라가도록 기본 이동 회전을 맞춘다.
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = true;
	GetCharacterMovement()->MaxWalkSpeed = 350.0f;
}

void ATacticalCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (TacticalHealth)
	{
		// HealthComponent는 이벤트만 발행하고, Character가 BP 이벤트로 연출 계층에 전달한다.
		TacticalHealth->OnDamaged.AddDynamic(this, &ATacticalCharacter::HandleDamaged);
		TacticalHealth->OnDeath.AddDynamic(this, &ATacticalCharacter::HandleDeath);
	}
}

FGenericTeamId ATacticalCharacter::GetGenericTeamId() const
{
	return FGenericTeamId(TacticalTeamId);
}

void ATacticalCharacter::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
	TacticalTeamId = NewTeamID.GetId();
}

void ATacticalCharacter::SetTacticalTeamId(uint8 NewTeamId)
{
	SetGenericTeamId(FGenericTeamId(NewTeamId));
}

uint8 ATacticalCharacter::GetTacticalTeamId() const
{
	return TacticalTeamId;
}

UTacticalNoiseEmitterComponent* ATacticalCharacter::GetTacticalNoiseEmitterComponent() const
{
	return TacticalNoiseEmitter;
}

UTacticalKnowledgeComponent* ATacticalCharacter::GetTacticalKnowledgeComponent() const
{
	return TacticalKnowledge;
}

UTacticalHealthComponent* ATacticalCharacter::GetTacticalHealthComponent() const
{
	return TacticalHealth;
}

bool ATacticalCharacter::HasInitialObjectiveLocation() const
{
	return bUseInitialObjectiveLocation;
}

FVector ATacticalCharacter::GetInitialObjectiveLocation() const
{
	return InitialObjectiveLocation;
}

TArray<FVector> ATacticalCharacter::GetInitialPatrolLocations() const
{
	return InitialPatrolLocations;
}

void ATacticalCharacter::HandleDamaged(float HealthPercent)
{
	EventOnDamaged(HealthPercent);
}

void ATacticalCharacter::HandleDeath()
{
	EventOnDeath();
}
