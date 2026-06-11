// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Perception/AIPerceptionTypes.h"
#include "TacticalPerceptionHandlerComponent.generated.h"

/**
 * Perception 자극을 전술 데이터로 해석한다.
 * 실제 감지 설정은 Controller의 UAIPerceptionComponent가 담당하고, 이 컴포넌트는 결과 처리만 담당한다.
 */
UCLASS(ClassGroup = (Tactical), meta = (BlueprintSpawnableComponent))
class GUNNERMGR_API UTacticalPerceptionHandlerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTacticalPerceptionHandlerComponent();

	/** Sight/Hearing 감지 결과를 Target, Focus, Knowledge로 변환한다. */
	UFUNCTION(BlueprintCallable, Category = "Tactical|Perception")
	void HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

private:
	class ATacticalAIController* GetOwnerTacticalController() const;
};
