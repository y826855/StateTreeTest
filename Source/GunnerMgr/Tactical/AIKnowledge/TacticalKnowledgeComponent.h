// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TacticalAITypes.h"
#include "TacticalKnowledgeComponent.generated.h"

/**
 * Stores lightweight tactical information gathered by perception and gameplay events.
 */
UCLASS(ClassGroup = (Tactical), BlueprintType, Blueprintable, meta = (BlueprintSpawnableComponent))
class GUNNERMGR_API UTacticalKnowledgeComponent : public UActorComponent
{
	GENERATED_BODY()

	/** 시야/청각/팀 공유 등 일반 전술 정보 목록 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Knowledge", meta = (AllowPrivateAccess = "true"))
	TArray<FTacticalInfo> TacticalInfos;

	/** 위치 기반 위험 구역 정보 목록 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Knowledge", meta = (AllowPrivateAccess = "true"))
	TArray<FTacticalDangerInfo> DangerInfos;

public:
	UTacticalKnowledgeComponent();

	UFUNCTION(BlueprintCallable, Category = "Tactical|Knowledge")
	void AddInfo(const FTacticalInfo& Info);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Knowledge")
	void AddTargetSighting(AActor* TargetActor, const FVector& Location, AActor* SourceActor, float LifeTime = 5.0f, float Confidence = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Knowledge")
	void AddHeardNoise(const FVector& Location, AActor* SourceActor, float LifeTime = 4.0f, float Confidence = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Knowledge")
	void AddDanger(const FTacticalDangerInfo& DangerInfo);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Knowledge")
	void AddDangerAtLocation(const FVector& Location, float Radius = 600.0f, float DangerValue = 1.0f, float LifeTime = 5.0f, AActor* SourceActor = nullptr, ETacticalDangerType DangerType = ETacticalDangerType::Generic);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Knowledge")
	void RemoveExpiredInfos();

	UFUNCTION(BlueprintCallable, Category = "Tactical|Knowledge")
	void ClearKnowledge();

	UFUNCTION(BlueprintPure, Category = "Tactical|Knowledge")
	TArray<FTacticalInfo> GetTacticalInfos() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Knowledge")
	TArray<FTacticalDangerInfo> GetDangerInfos() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Knowledge")
	bool HasKnownTarget() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Knowledge")
	bool GetBestTargetInfo(FTacticalInfo& OutInfo) const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Knowledge")
	bool HasRecentNoise(float MaxAge) const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Knowledge")
	bool GetLastHeardNoiseInfo(FTacticalInfo& OutInfo) const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Knowledge")
	bool HasDangerNearby(const FVector& Location, float CheckRadius = 0.0f) const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Knowledge")
	float GetDangerScoreAtLocation(const FVector& Location) const;

protected:
	float GetWorldTimeSeconds() const;
};
