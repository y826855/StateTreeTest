#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "TacticalInfoTypes.generated.h"

class AActor;

UENUM(BlueprintType)
enum class ETacticalInfoType : uint8
{
	None,
	TargetSighting,
	LastKnownTarget,
	HeardNoise,
	Danger,
	AllyReport
};

UENUM(BlueprintType)
enum class ETacticalSenseType : uint8
{
	None,
	Sight,
	Hearing,
	Damage,
	Script,
	Team
};

USTRUCT(BlueprintType)
struct FTacticalInfo
{
	GENERATED_BODY()

	/** 정보의 큰 종류. StateTree 조건에서 먼저 분류할 때 사용한다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	ETacticalInfoType InfoType = ETacticalInfoType::None;

	/** 이 정보가 어떤 감각/출처에서 왔는지 나타낸다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	ETacticalSenseType SenseType = ETacticalSenseType::None;

	/** Actor가 없더라도 사용할 수 있는 위치 기반 정보 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	FVector Location = FVector::ZeroVector;

	/** 시야로 확정된 대상 Actor. 소리 정보에서는 비어 있을 수 있다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	TObjectPtr<AActor> TargetActor = nullptr;

	/** 이 정보를 만든 Actor 또는 이벤트 원인 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	TObjectPtr<AActor> SourceActor = nullptr;

	/** Knowledge에 저장된 시간 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	float CreatedTime = 0.0f;

	/** 0 이하이면 자동 만료되지 않는 정보로 취급한다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	float LifeTime = 5.0f;

	/** 정보 신뢰도. 팀 공유나 청각 정보는 낮게 줄 수 있다. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float Confidence = 1.0f;

	/** GameplayTag 기반 분류가 필요할 때 사용하는 확장 필드 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical")
	FGameplayTag InfoTag;

	bool IsExpired(const float CurrentTime) const
	{
		// LifeTime이 0 이하인 정보는 수동 제거 전까지 유지되는 정보로 본다.
		return LifeTime > 0.0f && CurrentTime - CreatedTime >= LifeTime;
	}

	float GetAge(const float CurrentTime) const
	{
		return FMath::Max(0.0f, CurrentTime - CreatedTime);
	}
};
