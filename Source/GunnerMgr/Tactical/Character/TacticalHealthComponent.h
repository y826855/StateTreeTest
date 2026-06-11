// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TacticalHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTacticalHealthDamagedSignature, float, HealthPercent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTacticalHealthDeathSignature);

/**
 * 전술 AI 테스트용 체력 컴포넌트.
 * 체력 감소와 사망 상태만 담당하고, 사망 연출은 나중에 확장한다.
 */
UCLASS(ClassGroup = (Tactical), meta = (BlueprintSpawnableComponent))
class GUNNERMGR_API UTacticalHealthComponent : public UActorComponent
{
	GENERATED_BODY()

	/** 최대 체력 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Health", meta = (AllowPrivateAccess = "true", ClampMin = "1.0"))
	float MaxHealth = 100.0f;

	/** 현재 체력 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Health", meta = (AllowPrivateAccess = "true"))
	float CurrentHealth = 100.0f;

	/** 사망 처리 완료 여부 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Health", meta = (AllowPrivateAccess = "true"))
	bool bIsDead = false;

public:
	UTacticalHealthComponent();

	/** 체력이 감소했을 때 현재 체력 비율을 알린다. */
	UPROPERTY(BlueprintAssignable, Category = "Tactical|Health")
	FTacticalHealthDamagedSignature OnDamaged;

	/** 체력이 0이 되어 사망 상태가 되었을 때 한 번 알린다. */
	UPROPERTY(BlueprintAssignable, Category = "Tactical|Health")
	FTacticalHealthDeathSignature OnDeath;

	virtual void BeginPlay() override;

	/** 데미지를 적용하고, 체력이 0 이하가 되면 사망 처리한다. */
	UFUNCTION(BlueprintCallable, Category = "Tactical|Health")
	void ApplyDamage(float DamageAmount, AActor* DamageInstigator);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Health")
	void ResetHealth();

	UFUNCTION(BlueprintPure, Category = "Tactical|Health")
	bool IsDead() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Health")
	float GetCurrentHealth() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Health")
	float GetMaxHealth() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Health")
	float GetHealthPercent() const;

private:
	void HandleDeath(AActor* DamageInstigator);
};
