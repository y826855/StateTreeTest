// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalHealthComponent.h"

#include "AIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

DEFINE_LOG_CATEGORY_STATIC(LogTacticalHealth, Log, All);

UTacticalHealthComponent::UTacticalHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTacticalHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;
	bIsDead = false;
}

void UTacticalHealthComponent::ApplyDamage(float DamageAmount, AActor* DamageInstigator)
{
	if (bIsDead || DamageAmount <= 0.0f)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaxHealth);

	UE_LOG(LogTacticalHealth, Log, TEXT("[TacticalAI][Health] %s took %.1f damage from %s. HP %.1f / %.1f"),
		*GetNameSafe(GetOwner()),
		DamageAmount,
		*GetNameSafe(DamageInstigator),
		CurrentHealth,
		MaxHealth);

	if (CurrentHealth <= 0.0f)
	{
		HandleDeath(DamageInstigator);
	}
}

void UTacticalHealthComponent::ResetHealth()
{
	CurrentHealth = MaxHealth;
	bIsDead = false;

	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		if (UCharacterMovementComponent* MovementComponent = OwnerCharacter->GetCharacterMovement())
		{
			MovementComponent->SetMovementMode(MOVE_Walking);
		}
	}
}

bool UTacticalHealthComponent::IsDead() const
{
	return bIsDead;
}

float UTacticalHealthComponent::GetCurrentHealth() const
{
	return CurrentHealth;
}

float UTacticalHealthComponent::GetMaxHealth() const
{
	return MaxHealth;
}

float UTacticalHealthComponent::GetHealthPercent() const
{
	return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f;
}

void UTacticalHealthComponent::HandleDeath(AActor* DamageInstigator)
{
	if (bIsDead)
	{
		return;
	}

	bIsDead = true;
	CurrentHealth = 0.0f;

	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	if (OwnerCharacter)
	{
		if (UCharacterMovementComponent* MovementComponent = OwnerCharacter->GetCharacterMovement())
		{
			// 사망한 AI는 더 이상 전술 이동에 참여하지 않도록 즉시 멈춘다.
			MovementComponent->StopMovementImmediately();
			MovementComponent->DisableMovement();
		}

		if (AAIController* AIController = Cast<AAIController>(OwnerCharacter->GetController()))
		{
			AIController->StopMovement();
			AIController->ClearFocus(EAIFocusPriority::Gameplay);
		}
	}

	UE_LOG(LogTacticalHealth, Log, TEXT("[TacticalAI][Health] %s died. Instigator=%s"),
		*GetNameSafe(GetOwner()),
		*GetNameSafe(DamageInstigator));
}
