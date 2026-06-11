#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "TacticalDangerTypes.generated.h"

class AActor;

UENUM(BlueprintType)
enum class ETacticalDangerType : uint8
{
	None,
	Generic,
	Projectile,
	Explosion,
	Melee,
	Noise
};

USTRUCT(BlueprintType)
struct FTacticalDangerInfo
{
	GENERATED_BODY()

	/** 위험 중심 위치 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	FVector Location = FVector::ZeroVector;

	/** 위험 영향 반경 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical", meta = (ClampMin = "0.0", Units = "cm"))
	float Radius = 600.0f;

	/** 위험 강도. 위치 점수 계산의 기본값으로 사용한다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical", meta = (ClampMin = "0.0"))
	float DangerValue = 1.0f;

	/** Knowledge에 저장된 시간 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	float CreatedTime = 0.0f;

	/** 0 이하이면 자동 만료되지 않는 위험 정보로 취급한다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	float LifeTime = 5.0f;

	/** 위험을 만든 Actor 또는 이벤트 원인 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	TObjectPtr<AActor> SourceActor = nullptr;

	/** 위험 종류. 기본 분기나 디버그 표시용으로 사용한다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	ETacticalDangerType DangerType = ETacticalDangerType::None;

	/** GameplayTag 기반 세부 분류가 필요할 때 사용하는 확장 필드 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	FGameplayTag DangerTag;

	bool IsExpired(const float CurrentTime) const
	{
		return LifeTime > 0.0f && CurrentTime - CreatedTime >= LifeTime;
	}

	float GetRemainingLifeRatio(const float CurrentTime) const
	{
		if (LifeTime <= 0.0f)
		{
			// LifeTime이 0 이하인 위험 정보는 수동 제거 전까지 유지되는 정보로 본다.
			return 1.0f;
		}

		return 1.0f - FMath::Clamp((CurrentTime - CreatedTime) / LifeTime, 0.0f, 1.0f);
	}

	float GetDangerScoreAtLocation(const FVector& TestLocation, const float CurrentTime) const
	{
		if (Radius <= 0.0f || IsExpired(CurrentTime))
		{
			// 반경이 없거나 만료된 위험 정보는 점수에 영향을 주지 않는다.
			return 0.0f;
		}

		const float Distance = FVector::Distance(Location, TestLocation);
		// 위험 중심에 가까울수록 높은 점수를 주고, Radius 밖에서는 0이 된다.
		const float DistanceFalloff = 1.0f - FMath::Clamp(Distance / Radius, 0.0f, 1.0f);

		return DangerValue * DistanceFalloff * GetRemainingLifeRatio(CurrentTime);
	}
};
