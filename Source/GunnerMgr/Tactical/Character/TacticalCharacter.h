// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "GameFramework/Character.h"
#include "TacticalCharacter.generated.h"

class UTacticalHealthComponent;
class UTacticalKnowledgeComponent;
class UTacticalNoiseEmitterComponent;

/**
 * 전술 AI 시뮬레이션용 기본 캐릭터.
 * 판단은 Controller/StateTree가 담당하고, Character는 팀/컴포넌트/이동 기본값을 가진다.
 */
UCLASS(Blueprintable)
class GUNNERMGR_API ATacticalCharacter : public ACharacter, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

	/** 레벨/BP에서 AI 팀을 바로 지정하기 위한 값. Controller가 Possess 시 이 값을 따라간다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Team", meta = (AllowPrivateAccess = "true", ClampMin = "0", ClampMax = "255"))
	uint8 TacticalTeamId = 0;

	/** 발걸음/총소리 같은 Hearing Noise 발생을 담당한다. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTacticalNoiseEmitterComponent> TacticalNoiseEmitter;

	/** 감지한 Target, 소리, 위험 정보를 저장하는 전술 지식 컴포넌트 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTacticalKnowledgeComponent> TacticalKnowledge;

	/** 체력과 사망 상태를 관리하는 컴포넌트 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTacticalHealthComponent> TacticalHealth;

	/** 레벨/BP에서 지정하는 초기 목표 위치. Controller가 Possess할 때 가져간다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Objective", meta = (AllowPrivateAccess = "true"))
	FVector InitialObjectiveLocation = FVector::ZeroVector;

	/** InitialObjectiveLocation을 실제 목표로 사용할지 여부 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Objective", meta = (AllowPrivateAccess = "true"))
	bool bUseInitialObjectiveLocation = false;

	/** 레벨/BP에서 지정하는 초기 순찰 지점 목록. 있으면 Objective보다 우선해서 사용한다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Patrol", meta = (AllowPrivateAccess = "true"))
	TArray<FVector> InitialPatrolLocations;

public:
	ATacticalCharacter();

	virtual void BeginPlay() override;

	virtual FGenericTeamId GetGenericTeamId() const override;
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override;

	UFUNCTION(BlueprintCallable, Category = "Tactical|Team")
	void SetTacticalTeamId(uint8 NewTeamId);

	UFUNCTION(BlueprintPure, Category = "Tactical|Team")
	uint8 GetTacticalTeamId() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UTacticalNoiseEmitterComponent* GetTacticalNoiseEmitterComponent() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UTacticalKnowledgeComponent* GetTacticalKnowledgeComponent() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UTacticalHealthComponent* GetTacticalHealthComponent() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Objective")
	bool HasInitialObjectiveLocation() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Objective")
	FVector GetInitialObjectiveLocation() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Patrol")
	TArray<FVector> GetInitialPatrolLocations() const;

protected:
	/** HealthComponent의 피격 이벤트를 Character BP로 전달한다. */
	UFUNCTION()
	void HandleDamaged(float HealthPercent);

	/** HealthComponent의 사망 이벤트를 Character BP로 전달한다. */
	UFUNCTION()
	void HandleDeath();

	UFUNCTION(BlueprintImplementableEvent, Category = "Tactical|Health")
	void EventOnDamaged(float HealthPercent);

	UFUNCTION(BlueprintImplementableEvent, Category = "Tactical|Health")
	void EventOnDeath();
};
