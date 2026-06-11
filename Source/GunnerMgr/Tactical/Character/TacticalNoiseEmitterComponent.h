// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TacticalNoiseTypes.h"
#include "TacticalNoiseEmitterComponent.generated.h"

/**
 * AI가 발걸음, 총소리 같은 Hearing Noise를 발생시키는 컴포넌트.
 * 소리를 기억하는 역할은 Knowledge Component가 담당하고, 이 컴포넌트는 발생만 담당한다.
 */
UCLASS(ClassGroup = (Tactical), meta = (BlueprintSpawnableComponent))
class GUNNERMGR_API UTacticalNoiseEmitterComponent : public UActorComponent
{
	GENERATED_BODY()

	/** 이동 중 발걸음 Noise를 자동 발생시킬지 여부 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Noise|Footstep", meta = (AllowPrivateAccess = "true"))
	bool bEmitFootstepNoise = true;

	/** 이 속도 이상으로 움직일 때만 발걸음 Noise를 발생시킨다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Noise|Footstep", meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
	float FootstepMinSpeed = 80.0f;

	/** 발걸음 Noise 발생 간격 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Noise|Footstep", meta = (AllowPrivateAccess = "true", ClampMin = "0.05"))
	float FootstepInterval = 0.45f;

	/** 가까운 거리에서만 들리도록 낮게 잡은 발걸음 Noise 설정 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Noise|Footstep", meta = (AllowPrivateAccess = "true"))
	FTacticalNoiseSettings FootstepNoise;

	/** 먼 거리에서도 들리도록 크게 잡은 총소리 Noise 설정 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Noise|Gunshot", meta = (AllowPrivateAccess = "true"))
	FTacticalNoiseSettings GunshotNoise;

	float LastFootstepNoiseTime = -FLT_MAX;

public:
	UTacticalNoiseEmitterComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** 지정한 타입의 Hearing Noise를 즉시 발생시킨다. */
	UFUNCTION(BlueprintCallable, Category = "Tactical|Noise")
	void EmitNoise(ETacticalNoiseType NoiseType);

	/** 공격/사격용 총소리 Noise를 즉시 발생시킨다. */
	UFUNCTION(BlueprintCallable, Category = "Tactical|Noise")
	void EmitGunshotNoise();

	/** 이동 발걸음 Noise를 즉시 발생시킨다. */
	UFUNCTION(BlueprintCallable, Category = "Tactical|Noise")
	void EmitFootstepNoise();

private:
	void EmitNoiseWithSettings(const FTacticalNoiseSettings& Settings, ETacticalNoiseType NoiseType);
	const FTacticalNoiseSettings& GetSettingsForNoiseType(ETacticalNoiseType NoiseType) const;
};
