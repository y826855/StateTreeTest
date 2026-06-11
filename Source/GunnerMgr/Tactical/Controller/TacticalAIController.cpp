// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalAIController.h"

#include "Components/StateTreeAIComponent.h"
#include "TacticalCharacter.h"
#include "TacticalFocusComponent.h"
#include "TacticalHealthComponent.h"
#include "TacticalKnowledgeComponent.h"
#include "TacticalObjectiveComponent.h"
#include "TacticalPerceptionHandlerComponent.h"
#include "TacticalTargetComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISenseConfig_Sight.h"
#include "GameFramework/Pawn.h"
#include "GenericTeamAgentInterface.h"

DEFINE_LOG_CATEGORY_STATIC(LogTacticalPerception, Log, All);

ATacticalAIController::ATacticalAIController()
{
	// StateTree 실행과 Perception 수집은 컨트롤러가 AI의 두뇌 역할로 보유한다.
	StateTreeAI = CreateDefaultSubobject<UStateTreeAIComponent>(TEXT("StateTreeAI"));
	check(StateTreeAI);

	TacticalPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("TacticalPerception"));
	check(TacticalPerception);
	SetPerceptionComponent(*TacticalPerception);

	TacticalObjective = CreateDefaultSubobject<UTacticalObjectiveComponent>(TEXT("TacticalObjective"));
	check(TacticalObjective);

	TacticalFocus = CreateDefaultSubobject<UTacticalFocusComponent>(TEXT("TacticalFocus"));
	check(TacticalFocus);

	TacticalTarget = CreateDefaultSubobject<UTacticalTargetComponent>(TEXT("TacticalTarget"));
	check(TacticalTarget);

	TacticalPerceptionHandler = CreateDefaultSubobject<UTacticalPerceptionHandlerComponent>(TEXT("TacticalPerceptionHandler"));
	check(TacticalPerceptionHandler);

	UAISenseConfig_Sight* SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 1500.0f;
	SightConfig->LoseSightRadius = 1800.0f;
	SightConfig->PeripheralVisionAngleDegrees = 70.0f;
	SightConfig->SetMaxAge(5.0f);
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

	UAISenseConfig_Hearing* HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
	HearingConfig->HearingRange = 4000.0f;
	HearingConfig->SetMaxAge(4.0f);
	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = true;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;

	TacticalPerception->ConfigureSense(*SightConfig);
	TacticalPerception->ConfigureSense(*HearingConfig);
	// TargetActor 확정은 우선 Sight 기준으로 처리한다. Hearing은 이후 Knowledge에 위치 정보로 저장한다.
	TacticalPerception->SetDominantSense(UAISense_Sight::StaticClass());
	TacticalPerception->OnTargetPerceptionUpdated.AddDynamic(this, &ATacticalAIController::HandleTargetPerceptionUpdated);

	bStartAILogicOnPossess = true;
	bAttachToPawn = true;
}

FGenericTeamId ATacticalAIController::GetGenericTeamId() const
{
	return FGenericTeamId(TacticalTeamId);
}

void ATacticalAIController::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
	TacticalTeamId = NewTeamID.GetId();
	Super::SetGenericTeamId(NewTeamID);
}
#pragma region Target

void ATacticalAIController::SetTargetActor(AActor* NewTargetActor)
{
	if (TacticalTarget)
	{
		TacticalTarget->SetTargetActor(NewTargetActor);
	}

	if (IsValid(NewTargetActor))
	{
		// 시야로 확정한 Target은 조준 위치와 Focus Intent도 함께 갱신한다.
		SetTacticalAimLocation(NewTargetActor->GetActorLocation());
		SetTacticalFocusIntent(ETacticalFocusIntent::Target);
		return;
	}

	UpdateTacticalFocus();
}

void ATacticalAIController::ClearTargetActor()
{
	if (TacticalTarget)
	{
		TacticalTarget->ClearTargetActor();
	}

	if (GetTacticalFocusIntent() == ETacticalFocusIntent::Target)
	{
		// Actor Focus는 지우되, 마지막 AimLocation이 있으면 위치 기반 조준은 유지한다.
		SetTacticalFocusIntent(HasTacticalAimLocation() ? ETacticalFocusIntent::AimLocation : ETacticalFocusIntent::None);
		return;
	}
	UpdateTacticalFocus();
}

AActor* ATacticalAIController::GetTargetActor() const
{
	return TacticalTarget ? TacticalTarget->GetTargetActor() : nullptr;
}

bool ATacticalAIController::HasTargetActor() const
{
	return TacticalTarget && TacticalTarget->HasTargetActor();
}

float ATacticalAIController::GetDistanceToTarget() const
{
	return TacticalTarget ? TacticalTarget->GetDistanceToTarget() : TNumericLimits<float>::Max();
}

FVector ATacticalAIController::GetTargetActorLocation() const
{
	return TacticalTarget ? TacticalTarget->GetTargetActorLocation() : FVector::ZeroVector;
}
#pragma endregion 

#pragma region ComponentGetter
UStateTreeAIComponent* ATacticalAIController::GetStateTreeAIComponent() const
{
	return StateTreeAI;
}

UAIPerceptionComponent* ATacticalAIController::GetTacticalPerceptionComponent() const
{
	return TacticalPerception;
}

UTacticalKnowledgeComponent* ATacticalAIController::GetTacticalKnowledgeComponent() const
{
	return CachedKnowledge;
}

UTacticalObjectiveComponent* ATacticalAIController::GetTacticalObjectiveComponent() const
{
	return TacticalObjective;
}

UTacticalFocusComponent* ATacticalAIController::GetTacticalFocusComponent() const
{
	return TacticalFocus;
}

UTacticalTargetComponent* ATacticalAIController::GetTacticalTargetComponent() const
{
	return TacticalTarget;
}

UTacticalPerceptionHandlerComponent* ATacticalAIController::GetTacticalPerceptionHandlerComponent() const
{
	return TacticalPerceptionHandler;
}
#pragma endregion 


#pragma region Team

void ATacticalAIController::SetTacticalTeamId(uint8 NewTeamId)
{
	SetGenericTeamId(FGenericTeamId(NewTeamId));
}

uint8 ATacticalAIController::GetTacticalTeamId() const
{
	return TacticalTeamId;
}

bool ATacticalAIController::IsHostileActor(AActor* Actor) const
{
	if (!Actor || Actor == GetPawn())
	{
		return false;
	}

	if (const UTacticalHealthComponent* HealthComponent = Actor->FindComponentByClass<UTacticalHealthComponent>())
	{
		if (HealthComponent->IsDead())
		{
			// 이미 사망한 Actor는 더 이상 전술 Target으로 보지 않는다.
			return false;
		}
	}

	FGenericTeamId OtherTeamId;
	if (!TryGetTeamIdFromActor(Actor, OtherTeamId))
	{
		// 팀 정보가 없는 Actor는 설정에 따라 적으로 볼지 무시할지 결정한다.
		return bTreatTeamlessActorsAsHostile;
	}

	// 같은 팀이면 무시하고, 다른 팀이면 적으로 판단한다.
	return OtherTeamId != GetGenericTeamId();
}
#pragma endregion 

#pragma region Movement

void ATacticalAIController::SetTacticalMoveLocation(const FVector& NewMoveLocation)
{
	if (TacticalObjective)
	{
		TacticalObjective->SetTacticalMoveLocation(NewMoveLocation);
	}
}

void ATacticalAIController::ClearTacticalMoveLocation()
{
	if (TacticalObjective)
	{
		TacticalObjective->ClearTacticalMoveLocation();
	}
}

bool ATacticalAIController::HasTacticalMoveLocation() const
{
	return TacticalObjective && TacticalObjective->HasTacticalMoveLocation();
}

FVector ATacticalAIController::GetTacticalMoveLocation() const
{
	return TacticalObjective ? TacticalObjective->GetTacticalMoveLocation() : FVector::ZeroVector;
}
#pragma endregion 


#pragma region Objective
void ATacticalAIController::SetTacticalObjectiveLocation(const FVector& NewObjectiveLocation)
{
	if (TacticalObjective)
	{
		TacticalObjective->SetTacticalObjectiveLocation(NewObjectiveLocation);
	}
}

void ATacticalAIController::ClearTacticalObjectiveLocation()
{
	if (TacticalObjective)
	{
		TacticalObjective->ClearTacticalObjectiveLocation();
	}
}

bool ATacticalAIController::HasTacticalObjectiveLocation() const
{
	return TacticalObjective && TacticalObjective->HasTacticalObjectiveLocation();
}

FVector ATacticalAIController::GetTacticalObjectiveLocation() const
{
	return TacticalObjective ? TacticalObjective->GetTacticalObjectiveLocation() : FVector::ZeroVector;
}

float ATacticalAIController::GetDistanceToTacticalObjective() const
{
	return TacticalObjective ? TacticalObjective->GetDistanceToTacticalObjective() : TNumericLimits<float>::Max();
}

bool ATacticalAIController::IsAtTacticalObjective(float OverrideAcceptanceRadius) const
{
	return TacticalObjective && TacticalObjective->IsAtTacticalObjective(OverrideAcceptanceRadius);
}
#pragma endregion 

#pragma region Patrol
void ATacticalAIController::SetTacticalPatrolLocations(const TArray<FVector>& NewPatrolLocations)
{
	if (TacticalObjective)
	{
		TacticalObjective->SetTacticalPatrolLocations(NewPatrolLocations);
	}
}

void ATacticalAIController::ClearTacticalPatrolLocations()
{
	if (TacticalObjective)
	{
		TacticalObjective->ClearTacticalPatrolLocations();
	}
}

bool ATacticalAIController::AdvanceTacticalPatrolLocation()
{
	return TacticalObjective && TacticalObjective->AdvanceTacticalPatrolLocation();
}

bool ATacticalAIController::HasTacticalPatrolLocation() const
{
	return TacticalObjective && TacticalObjective->HasTacticalPatrolLocation();
}

FVector ATacticalAIController::GetCurrentTacticalPatrolLocation() const
{
	return TacticalObjective ? TacticalObjective->GetCurrentTacticalPatrolLocation() : FVector::ZeroVector;
}
#pragma endregion


#pragma region Focus

void ATacticalAIController::SetTacticalAimLocation(const FVector& NewAimLocation)
{
	if (TacticalFocus)
	{
		TacticalFocus->SetTacticalAimLocation(NewAimLocation);
	}
}

void ATacticalAIController::ClearTacticalAimLocation()
{
	if (TacticalFocus)
	{
		TacticalFocus->ClearTacticalAimLocation();
		UpdateTacticalFocus();
	}
}

bool ATacticalAIController::HasTacticalAimLocation() const
{
	return TacticalFocus && TacticalFocus->HasTacticalAimLocation();
}

FVector ATacticalAIController::GetTacticalAimLocation() const
{
	return TacticalFocus ? TacticalFocus->GetTacticalAimLocation() : FVector::ZeroVector;
}

void ATacticalAIController::SetTacticalFocusRotationSpeed(float NewRotationSpeed)
{
	if (TacticalFocus)
	{
		TacticalFocus->SetTacticalFocusRotationSpeed(NewRotationSpeed);
	}
}

float ATacticalAIController::GetTacticalFocusRotationSpeed() const
{
	return TacticalFocus ? TacticalFocus->GetTacticalFocusRotationSpeed() : 0.0f;
}

void ATacticalAIController::UpdateTacticalFocus()
{
	if (TacticalFocus)
	{
		// 실제 SetFocus/SetFocalPoint와 CharacterMovement 회전 정책은 Focus 컴포넌트가 처리한다.
		TacticalFocus->UpdateTacticalFocus(GetTargetActor());
	}
}
#pragma endregion

#pragma region state

void ATacticalAIController::SetTacticalMode(ETacticalMode NewTacticalMode)
{
	CurrentTacticalMode = NewTacticalMode;
}

ETacticalMode ATacticalAIController::GetTacticalMode() const
{
	return CurrentTacticalMode;
}

void ATacticalAIController::SetTacticalMovementIntent(ETacticalMovementIntent NewMovementIntent)
{
	CurrentMovementIntent = NewMovementIntent;
}

ETacticalMovementIntent ATacticalAIController::GetTacticalMovementIntent() const
{
	return CurrentMovementIntent;
}

void ATacticalAIController::SetTacticalFocusIntent(ETacticalFocusIntent NewFocusIntent)
{
	if (TacticalFocus)
	{
		TacticalFocus->SetTacticalFocusIntent(NewFocusIntent);
		UpdateTacticalFocus();
	}
}

ETacticalFocusIntent ATacticalAIController::GetTacticalFocusIntent() const
{
	return TacticalFocus ? TacticalFocus->GetTacticalFocusIntent() : ETacticalFocusIntent::None;
}
#pragma endregion 

void ATacticalAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (const IGenericTeamAgentInterface* PawnTeamAgent = Cast<const IGenericTeamAgentInterface>(InPawn))
	{
		// 배치된 Pawn/BP의 팀 설정을 Controller 팀 필터에 맞춘다.
		SetGenericTeamId(PawnTeamAgent->GetGenericTeamId());
	}

	CachedKnowledge = InPawn ? InPawn->FindComponentByClass<UTacticalKnowledgeComponent>() : nullptr;
	UE_LOG(LogTacticalPerception, Log, TEXT("[TacticalAI][Knowledge] %s cached Knowledge=%s"),
		*GetNameSafe(InPawn),
		*GetNameSafe(CachedKnowledge.Get()));

	if (const ATacticalCharacter* TacticalCharacter = Cast<ATacticalCharacter>(InPawn))
	{
		const TArray<FVector> InitialPatrolLocations = TacticalCharacter->GetInitialPatrolLocations();
		if (InitialPatrolLocations.Num() > 0)
		{
			// 배치된 Character에 순찰 지점이 있으면 첫 지점을 기본 Objective로 사용한다.
			SetTacticalPatrolLocations(InitialPatrolLocations);
		}
		else if (TacticalCharacter->HasInitialObjectiveLocation())
		{
			// 순찰 지점이 없을 때는 단일 목표 위치를 기본 Objective로 사용한다.
			SetTacticalObjectiveLocation(TacticalCharacter->GetInitialObjectiveLocation());
		}
	}

	if (HasTargetActor())
	{
		UpdateTacticalFocus();
	}
}

void ATacticalAIController::OnUnPossess()
{
	ClearTargetActor();
	ClearTacticalMoveLocation();
	ClearTacticalObjectiveLocation();
	ClearTacticalPatrolLocations();
	ClearTacticalAimLocation();
	CurrentTacticalMode = ETacticalMode::Idle;
	CurrentMovementIntent = ETacticalMovementIntent::None;
	SetTacticalFocusIntent(ETacticalFocusIntent::None);
	CachedKnowledge = nullptr;

	Super::OnUnPossess();
}

void ATacticalAIController::HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (TacticalPerceptionHandler)
	{
		// 엔진 Perception 델리게이트를 전술 해석 컴포넌트로 넘긴다.
		TacticalPerceptionHandler->HandleTargetPerceptionUpdated(Actor, Stimulus);
	}
}

bool ATacticalAIController::TryGetTeamIdFromActor(const AActor* Actor, FGenericTeamId& OutTeamId) const
{
	if (!Actor)
	{
		return false;
	}

	// Actor 자체가 팀 인터페이스를 제공하면 그 값을 우선 사용한다.
	if (const IGenericTeamAgentInterface* TeamAgent = Cast<const IGenericTeamAgentInterface>(Actor))
	{
		OutTeamId = TeamAgent->GetGenericTeamId();
		return OutTeamId != FGenericTeamId::NoTeam;
	}

	// Pawn은 보통 Controller가 팀 정보를 갖고 있으므로 Controller에서 한 번 더 찾는다.
	const APawn* ActorPawn = Cast<APawn>(Actor);
	if (ActorPawn)
	{
		if (const IGenericTeamAgentInterface* ControllerTeamAgent = Cast<const IGenericTeamAgentInterface>(ActorPawn->GetController()))
		{
			OutTeamId = ControllerTeamAgent->GetGenericTeamId();
			return OutTeamId != FGenericTeamId::NoTeam;
		}
	}

	return false;
}

