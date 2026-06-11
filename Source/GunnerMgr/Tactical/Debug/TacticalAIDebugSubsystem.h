// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TacticalNoiseTypes.h"
#include "TacticalAIDebugSubsystem.generated.h"

UENUM(BlueprintType)
enum class ETacticalAIDebugDisplayMode : uint8
{
	None,
	TextOnly,
	ShapeOnly,
	ShapeAndText
};

/**
 * Tactical AI 디버그 출력을 월드 단위로 관리하는 Subsystem.
 * Noise, Knowledge, EQS 같은 전술 이벤트를 한 곳에서 시각화하기 위한 허브다.
 */
UCLASS()
class GUNNERMGR_API UTacticalAIDebugSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

	/** Noise 이벤트를 화면에 어떤 방식으로 표시할지 결정한다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Debug|Noise", meta = (AllowPrivateAccess = "true"))
	ETacticalAIDebugDisplayMode NoiseDisplayMode = ETacticalAIDebugDisplayMode::ShapeAndText;

	/** Noise 발생 Output Log를 남길지 여부. 화면 표시 모드와는 별도다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Debug|Noise", meta = (AllowPrivateAccess = "true"))
	bool bLogNoiseEvents = true;

	/** 발소리 디버그 색상 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Debug|Noise", meta = (AllowPrivateAccess = "true"))
	FColor FootstepColor = FColor::Cyan;

	/** 총소리 디버그 색상 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Debug|Noise", meta = (AllowPrivateAccess = "true"))
	FColor GunshotColor = FColor::Red;

	/** 기타 Noise 디버그 색상 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Debug|Noise", meta = (AllowPrivateAccess = "true"))
	FColor DefaultNoiseColor = FColor::Yellow;

	/** 디버그 도형 유지 시간 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Debug|Noise", meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
	float NoiseDrawDuration = 1.0f;

	/** 범위 구체 선 두께 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Debug|Noise", meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
	float NoiseRangeThickness = 1.5f;

	/** 월드 디버그 텍스트 높이 보정값 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Debug|Noise", meta = (AllowPrivateAccess = "true"))
	float NoiseTextHeightOffset = 80.0f;

public:
	UFUNCTION(BlueprintCallable, Category = "Tactical|Debug|Noise")
	void SetNoiseDebugEnabled(bool bEnableDraw, bool bEnableLog);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Debug|Noise")
	void SetNoiseDebugDisplayMode(ETacticalAIDebugDisplayMode NewDisplayMode);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Debug|Noise")
	void SetNoiseDebugLogEnabled(bool bEnableLog);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Debug|Noise")
	void DrawNoiseEvent(const FVector& Location, const FTacticalNoiseSettings& Settings, ETacticalNoiseType NoiseType, AActor* SourceActor);

private:
	FColor GetColorForNoiseType(ETacticalNoiseType NoiseType) const;
	bool ShouldDrawNoiseShape() const;
	bool ShouldDrawNoiseText() const;
};
