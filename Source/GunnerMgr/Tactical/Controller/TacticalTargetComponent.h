// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TacticalTargetComponent.generated.h"

/**
 * 시야로 확정한 현재 전술 TargetActor를 관리한다.
 * 소리, 위험 위치처럼 Actor가 아닌 전술 정보는 Knowledge/Focus 쪽에서 따로 다룬다.
 */
UCLASS(ClassGroup = (Tactical), meta = (BlueprintSpawnableComponent))
class GUNNERMGR_API UTacticalTargetComponent : public UActorComponent
{
	GENERATED_BODY()

	/** 시야로 확정된 현재 공격/추적 대상 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Target", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AActor> TargetActor;

public:
	UTacticalTargetComponent();

	UFUNCTION(BlueprintCallable, Category = "Tactical|Target")
	void SetTargetActor(AActor* NewTargetActor);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Target")
	void ClearTargetActor();

	UFUNCTION(BlueprintPure, Category = "Tactical|Target")
	AActor* GetTargetActor() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Target")
	bool HasTargetActor() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Target")
	float GetDistanceToTarget() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Target")
	FVector GetTargetActorLocation() const;

private:
	class AAIController* GetOwnerAIController() const;
};
