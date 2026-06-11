// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "TacticalAIDebugSubsystem.h"
#include "TacticalNoiseTypes.h"
#include "TacticalAIDebugLibrary.generated.h"

/**
 * Tactical AI 디버그 Subsystem을 쉽게 호출하기 위한 static 함수 모음.
 * 호출부가 Subsystem 조회 코드를 직접 알 필요 없게 감싼다.
 */
UCLASS()
class GUNNERMGR_API UTacticalAIDebugLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Tactical|Debug|Noise", meta = (WorldContext = "WorldContextObject"))
	static void SetNoiseDebugEnabled(const UObject* WorldContextObject, bool bEnableDraw, bool bEnableLog);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Debug|Noise", meta = (WorldContext = "WorldContextObject"))
	static void SetNoiseDebugDisplayMode(const UObject* WorldContextObject, ETacticalAIDebugDisplayMode NewDisplayMode);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Debug|Noise", meta = (WorldContext = "WorldContextObject"))
	static void SetNoiseDebugLogEnabled(const UObject* WorldContextObject, bool bEnableLog);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Debug|Noise", meta = (WorldContext = "WorldContextObject"))
	static void DrawNoiseEvent(const UObject* WorldContextObject, const FVector& Location, const FTacticalNoiseSettings& Settings, ETacticalNoiseType NoiseType, AActor* SourceActor);
};
