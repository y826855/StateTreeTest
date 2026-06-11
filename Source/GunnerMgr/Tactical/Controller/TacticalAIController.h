// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GenericTeamAgentInterface.h"
#include "Perception/AIPerceptionTypes.h"
#include "TacticalStateTypes.h"
#include "TacticalAIController.generated.h"

class UAIPerceptionComponent;
class UStateTreeAIComponent;
class UTacticalKnowledgeComponent;
class UTacticalObjectiveComponent;
class UTacticalFocusComponent;
class UTacticalTargetComponent;
class UTacticalPerceptionHandlerComponent;

/**
 * AI controller for the Tactical practice flow.
 * Owns runtime target state and bridges perception into later tactical knowledge.
 */
UCLASS(Abstract, Blueprintable)
class GUNNERMGR_API ATacticalAIController : public AAIController
{
	GENERATED_BODY()

	/** Runs the assigned StateTree for this controller. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStateTreeAIComponent> StateTreeAI;

	/** Collects sight/hearing stimuli before they are written into tactical knowledge. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UAIPerceptionComponent> TacticalPerception;


	/** AI끼리 적/아군을 구분하기 위한 팀 번호 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Team", meta = (AllowPrivateAccess = "true", ClampMin = "0", ClampMax = "255"))
	uint8 TacticalTeamId = 0;

	/** 팀 정보를 찾을 수 없는 Actor를 적으로 볼지 여부 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactical|Team", meta = (AllowPrivateAccess = "true"))
	bool bTreatTeamlessActorsAsHostile = false;

	/** Possess한 Pawn에서 찾은 Knowledge Component. Perception 결과를 여기에 저장한다. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTacticalKnowledgeComponent> CachedKnowledge;

	/** Objective, Patrol, 현재 MoveTo 목적지를 관리한다. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTacticalObjectiveComponent> TacticalObjective;

	/** AimLocation, FocusIntent, Focus 회전 정책을 관리한다. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTacticalFocusComponent> TacticalFocus;

	/** 시야로 확정한 현재 TargetActor를 관리한다. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTacticalTargetComponent> TacticalTarget;

	/** Sight/Hearing 자극을 Target, Focus, Knowledge 갱신으로 해석한다. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTacticalPerceptionHandlerComponent> TacticalPerceptionHandler;

	/** 현재 AI의 상위 전술 상태 요약. StateTree Task가 갱신하고 디버그 판단에서 읽는다. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|State", meta = (AllowPrivateAccess = "true"))
	ETacticalMode CurrentTacticalMode = ETacticalMode::Idle;

	/** 현재 이동 레이어가 어떤 의도로 움직이는지 나타낸다. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tactical|State", meta = (AllowPrivateAccess = "true"))
	ETacticalMovementIntent CurrentMovementIntent = ETacticalMovementIntent::None;


public:
	ATacticalAIController();

	virtual FGenericTeamId GetGenericTeamId() const override;
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override;

#pragma region Target
	UFUNCTION(BlueprintCallable, Category = "Tactical|Target")
	void SetTargetActor(AActor* NewTargetActor);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Target")
	void ClearTargetActor();

	UFUNCTION(BlueprintPure, Category = "Tactical|Target")
	AActor* GetTargetActor() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Target")
	bool HasTargetActor() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Target")
	float GetDistanceToTarget() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Target")
	FVector GetTargetActorLocation() const;
#pragma endregion 
	
#pragma region ComponentGetter
	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UStateTreeAIComponent* GetStateTreeAIComponent() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UAIPerceptionComponent* GetTacticalPerceptionComponent() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UTacticalKnowledgeComponent* GetTacticalKnowledgeComponent() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UTacticalObjectiveComponent* GetTacticalObjectiveComponent() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UTacticalFocusComponent* GetTacticalFocusComponent() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UTacticalTargetComponent* GetTacticalTargetComponent() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Components")
	UTacticalPerceptionHandlerComponent* GetTacticalPerceptionHandlerComponent() const;

#pragma endregion ;

#pragma region Team
	UFUNCTION(BlueprintCallable, Category = "Tactical|Team")
	void SetTacticalTeamId(uint8 NewTeamId);

	UFUNCTION(BlueprintPure, Category = "Tactical|Team")
	uint8 GetTacticalTeamId() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Team")
	bool IsHostileActor(AActor* Actor) const;
#pragma endregion 

#pragma region Movement
	UFUNCTION(BlueprintCallable, Category = "Tactical|Movement")
	void SetTacticalMoveLocation(const FVector& NewMoveLocation);

	UFUNCTION(BlueprintCallable, Category = "Tactical|Movement")
	void ClearTacticalMoveLocation();

	UFUNCTION(BlueprintPure, Category = "Tactical|Movement")
	bool HasTacticalMoveLocation() const;

	UFUNCTION(BlueprintPure, Category = "Tactical|Movement")
	FVector GetTacticalMoveLocation() const;
#pragma endregion 

#pragma region Objective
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
#pragma endregion
	
#pragma region Patrol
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
#pragma endregion
	
#pragma region Focus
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
	void UpdateTacticalFocus();
#pragma endregion
	
#pragma region state
	UFUNCTION(BlueprintCallable, Category = "Tactical|State")
	void SetTacticalMode(ETacticalMode NewTacticalMode);

	UFUNCTION(BlueprintPure, Category = "Tactical|State")
	ETacticalMode GetTacticalMode() const;

	UFUNCTION(BlueprintCallable, Category = "Tactical|State")
	void SetTacticalMovementIntent(ETacticalMovementIntent NewMovementIntent);

	UFUNCTION(BlueprintPure, Category = "Tactical|State")
	ETacticalMovementIntent GetTacticalMovementIntent() const;

	UFUNCTION(BlueprintCallable, Category = "Tactical|State")
	void SetTacticalFocusIntent(ETacticalFocusIntent NewFocusIntent);

	UFUNCTION(BlueprintPure, Category = "Tactical|State")
	ETacticalFocusIntent GetTacticalFocusIntent() const;
#pragma endregion 

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

	UFUNCTION()
	void HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	bool TryGetTeamIdFromActor(const AActor* Actor, FGenericTeamId& OutTeamId) const;
};
