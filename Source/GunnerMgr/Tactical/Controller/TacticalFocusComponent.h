// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TacticalStateTypes.h"
#include "TacticalFocusComponent.generated.h"

/**
 * AI의 AimLocation, FocusIntent, 회전 정책을 관리하는 컴포넌트.
 * 실제 SetFocus/SetFocalPoint는 Owner AIController를 통해 수행한다.
 */
UCLASS(ClassGroup = (Tactical), meta = (BlueprintSpawnableComponent))
class GUNNERMGR_API UTacticalFocusComponent : public UActorComponent
{
	GENERATED_BODY()

	/** TargetActor가 없을 때 바라볼 전술 조준 위치 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Focus", meta = (AllowPrivateAccess = "true"))
	FVector TacticalAimLocation = FVector::ZeroVector;

	/** 현재 TacticalAimLocation이 유효한지 여부 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Focus", meta = (AllowPrivateAccess = "true"))
	bool bHasTacticalAimLocation = false;

	/** Focus 방향으로 몸을 돌릴 때 사용할 회전 속도 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Focus", meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
	float TacticalFocusRotationSpeed = 540.0f;

	/** 현재 시야/조준 레이어가 어디를 바라봐야 하는지 나타낸다. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Focus", meta = (AllowPrivateAccess = "true"))
	ETacticalFocusIntent CurrentFocusIntent = ETacticalFocusIntent::None;

public:
	UTacticalFocusComponent();

	UFUNCTION(BlueprintCallable, Category = "Tactical|Focus")
	void SetTacticalAimLocation(const FVector& NewAimLocation);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Focus")
	void ClearTacticalAimLocation();

	UFUNCTION(BlueprintPure, Category = "Tactical|Focus")
	bool HasTacticalAimLocation() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Focus")
	FVector GetTacticalAimLocation() const;

	UFUNCTION(BlueprintCallable, Category = "Tactical|Focus")
	void SetTacticalFocusRotationSpeed(float NewRotationSpeed);

	UFUNCTION(BlueprintPure, Category = "Tactical|Focus")
	float GetTacticalFocusRotationSpeed() const;

	UFUNCTION(BlueprintCallable, Category = "Tactical|Focus")
	void SetTacticalFocusIntent(ETacticalFocusIntent NewFocusIntent);

	UFUNCTION(BlueprintPure, Category = "Tactical|Focus")
	ETacticalFocusIntent GetTacticalFocusIntent() const;

	UFUNCTION(BlueprintCallable, Category = "Tactical|Focus")
	void UpdateTacticalFocus(AActor* TargetActor);

private:
	class AAIController* GetOwnerAIController() const;
};
