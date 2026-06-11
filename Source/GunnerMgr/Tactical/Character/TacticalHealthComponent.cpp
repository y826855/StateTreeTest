// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalHealthComponent.h"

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
	const float HealthPercent = GetHealthPercent();

	UE_LOG(LogTacticalHealth, Log, TEXT("[TacticalAI][Health] %s took %.1f damage from %s. HP %.1f / %.1f"),
		*GetNameSafe(GetOwner()),
		DamageAmount,
		*GetNameSafe(DamageInstigator),
		CurrentHealth,
		MaxHealth);

	// HealthComponent는 체력 변화만 알리고, 연출은 소유자가 델리게이트를 받아 처리한다.
	OnDamaged.Broadcast(HealthPercent);

	if (CurrentHealth <= 0.0f)
	{
		HandleDeath(DamageInstigator);
	}
}

void UTacticalHealthComponent::ResetHealth()
{
	CurrentHealth = MaxHealth;
	bIsDead = false;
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

	// 사망 연출과 실제 후처리는 소유자가 델리게이트를 받아 결정한다.
	OnDeath.Broadcast();

	UE_LOG(LogTacticalHealth, Log, TEXT("[TacticalAI][Health] %s died. Instigator=%s"),
		*GetNameSafe(GetOwner()),
		*GetNameSafe(DamageInstigator));
}
