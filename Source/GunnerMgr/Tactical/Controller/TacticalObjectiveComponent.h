// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TacticalObjectiveComponent.generated.h"

/**
 * AI의 이동 목표, 기본 Objective, 순찰 지점을 관리하는 컴포넌트.
 * Controller는 기존 StateTree 바인딩을 유지하기 위해 이 컴포넌트로 위임한다.
 */
UCLASS(ClassGroup = (Tactical), meta = (BlueprintSpawnableComponent))
class GUNNERMGR_API UTacticalObjectiveComponent : public UActorComponent
{
	GENERATED_BODY()

	/** Reposition/EQS/Objective MoveTo에서 사용할 현재 이동 목표 위치 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Movement", meta = (AllowPrivateAccess = "true"))
	FVector TacticalMoveLocation = FVector::ZeroVector;

	/** 현재 TacticalMoveLocation이 유효한지 여부 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Movement", meta = (AllowPrivateAccess = "true"))
	bool bHasTacticalMoveLocation = false;

	/** 적이 없을 때 기본적으로 향할 임무/목표 위치 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Objective", meta = (AllowPrivateAccess = "true"))
	FVector TacticalObjectiveLocation = FVector::ZeroVector;

	/** 현재 TacticalObjectiveLocation이 유효한지 여부 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Objective", meta = (AllowPrivateAccess = "true"))
	bool bHasTacticalObjectiveLocation = false;

	/** 목표 위치에 도착했다고 볼 기본 반경 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Objective", meta = (AllowPrivateAccess = "true", ClampMin = "0.0", Units = "cm"))
	float TacticalObjectiveAcceptanceRadius = 150.0f;

	/** 적이 없을 때 반복해서 이동할 순찰 지점 목록 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Patrol", meta = (AllowPrivateAccess = "true"))
	TArray<FVector> TacticalPatrolLocations;

	/** 현재 사용 중인 순찰 지점 인덱스 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Patrol", meta = (AllowPrivateAccess = "true"))
	int32 CurrentPatrolLocationIndex = 0;

public:
	UTacticalObjectiveComponent();

	UFUNCTION(BlueprintCallable, Category = "Tactical|Movement")
	void SetTacticalMoveLocation(const FVector& NewMoveLocation);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Movement")
	void ClearTacticalMoveLocation();

	UFUNCTION(BlueprintPure, Category = "Tactical|Movement")
	bool HasTacticalMoveLocation() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Movement")
	FVector GetTacticalMoveLocation() const;

	UFUNCTION(BlueprintCallable, Category = "Tactical|Objective")
	void SetTacticalObjectiveLocation(const FVector& NewObjectiveLocation);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Objective")
	void ClearTacticalObjectiveLocation();

	UFUNCTION(BlueprintPure, Category = "Tactical|Objective")
	bool HasTacticalObjectiveLocation() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Objective")
	FVector GetTacticalObjectiveLocation() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Objective")
	float GetDistanceToTacticalObjective() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Objective")
	bool IsAtTacticalObjective(float OverrideAcceptanceRadius = -1.0f) const;

	UFUNCTION(BlueprintCallable, Category = "Tactical|Patrol")
	void SetTacticalPatrolLocations(const TArray<FVector>& NewPatrolLocations);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Patrol")
	void ClearTacticalPatrolLocations();

	UFUNCTION(BlueprintCallable, Category = "Tactical|Patrol")
	bool AdvanceTacticalPatrolLocation();

	UFUNCTION(BlueprintPure, Category = "Tactical|Patrol")
	bool HasTacticalPatrolLocation() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Patrol")
	FVector GetCurrentTacticalPatrolLocation() const;

private:
	APawn* GetControlledPawn() const;
};
