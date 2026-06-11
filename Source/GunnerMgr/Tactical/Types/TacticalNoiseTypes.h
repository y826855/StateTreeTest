// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "TacticalNoiseTypes.generated.h"

UENUM(BlueprintType)
enum class ETacticalNoiseType : uint8
{
	None,
	Footstep,
	Gunshot,
	Impact,
	Custom
};

USTRUCT(BlueprintType)
struct FTacticalNoiseSettings
{
	GENERATED_BODY()

	/** Hearing 감지에 전달할 소리 크기. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Noise", meta = (ClampMin = "0.0"))
	float Loudness = 1.0f;

	/** 이 소리를 들을 수 있는 최대 거리. 0이면 Hearing 기본 계산에 맡긴다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Noise", meta = (ClampMin = "0.0"))
	float MaxRange = 1000.0f;

	/** Hearing Stimulus.Tag에 들어갈 이름. 이후 Knowledge에서 소리 타입 구분에 사용한다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Noise")
	FName NoiseTag = NAME_None;
};
