// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalStateTreeTasks.h"

#include "TacticalAIController.h"
#include "TacticalHealthComponent.h"
#include "TacticalNoiseEmitterComponent.h"
#include "NavigationSystem.h"
#include "StateTreeExecutionContext.h"

DEFINE_LOG_CATEGORY_STATIC(LogTacticalAttackTask, Log, All);
DEFINE_LOG_CATEGORY_STATIC(LogTacticalRepositionTask, Log, All);

namespace
{
	bool ExecuteTacticalAttack(ATacticalAIController* Controller, float DamageAmount)
	{
		if (!Controller || !Controller->HasTargetActor())
		{
			return false;
		}

		AActor* TargetActor = Controller->GetTargetActor();
		Controller->SetTacticalFocusIntent(ETacticalFocusIntent::Target);

		UE_LOG(LogTacticalAttackTask, Log, TEXT("[TacticalAI][Attack] %s attacks %s"),
			*GetNameSafe(Controller->GetPawn()),
			*GetNameSafe(TargetActor));

		if (APawn* AttackerPawn = Controller->GetPawn())
		{
			if (UTacticalNoiseEmitterComponent* NoiseEmitter = AttackerPawn->FindComponentByClass<UTacticalNoiseEmitterComponent>())
			{
				// 공격이 발생했음을 Hearing Sense로 알리기 위해 총소리 Noise를 발생시킨다.
				NoiseEmitter->EmitGunshotNoise();
			}
		}

		UTacticalHealthComponent* HealthComponent = TargetActor->FindComponentByClass<UTacticalHealthComponent>();
		if (!HealthComponent)
		{
			UE_LOG(LogTacticalAttackTask, Warning, TEXT("[TacticalAI][Attack] %s has no TacticalHealthComponent"),
				*GetNameSafe(TargetActor));
			return true;
		}

		HealthComponent->ApplyDamage(DamageAmount, Controller->GetPawn());
		if (HealthComponent->IsDead())
		{
			UE_LOG(LogTacticalAttackTask, Log, TEXT("[TacticalAI][Attack] %s killed %s"),
				*GetNameSafe(Controller->GetPawn()),
				*GetNameSafe(TargetActor));
			Controller->ClearTargetActor();
		}

		return true;
	}
}

EStateTreeRunStatus FSTTask_UpdateTacticalFocus::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller)
	{
		return EStateTreeRunStatus::Failed;
	}

	// Global Task 시작 시 기본 회전 속도를 한 번 적용하고, 이후 Tick에서 Focus를 계속 갱신한다.
	InstanceData.Controller->SetTacticalFocusRotationSpeed(InstanceData.DefaultFocusRotationSpeed);
	InstanceData.Controller->UpdateTacticalFocus();
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSTTask_UpdateTacticalFocus::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller)
	{
		return EStateTreeRunStatus::Failed;
	}

	// 이동 State와 별개로 매 Tick 현재 TargetActor/AimLocation을 바라보도록 유지한다.
	InstanceData.Controller->UpdateTacticalFocus();
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSTTask_SetTacticalFocusRotationSpeed::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller)
	{
		return EStateTreeRunStatus::Failed;
	}

	// 상태 성격에 따라 몸을 돌리는 속도만 바꾸고, 실제 Focus 대상은 Global Task가 유지한다.
	InstanceData.Controller->SetTacticalFocusRotationSpeed(InstanceData.FocusRotationSpeed);
	InstanceData.Controller->UpdateTacticalFocus();
	return EStateTreeRunStatus::Succeeded;
}

EStateTreeRunStatus FSTTask_AdvanceTacticalPatrolLocation::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller)
	{
		return EStateTreeRunStatus::Failed;
	}

	// 순찰 인덱스를 다음 지점으로 넘기면 Controller가 Objective/MoveLocation도 같이 갱신한다.
	return InstanceData.Controller->AdvanceTacticalPatrolLocation()
		? EStateTreeRunStatus::Succeeded
		: EStateTreeRunStatus::Failed;
}

EStateTreeRunStatus FSTTask_SetTacticalMode::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller)
	{
		return EStateTreeRunStatus::Failed;
	}

	// StateTree의 실제 상태 진입을 Controller가 읽기 쉬운 전술 모드로 요약한다.
	InstanceData.Controller->SetTacticalMode(InstanceData.TacticalMode);
	return EStateTreeRunStatus::Succeeded;
}

EStateTreeRunStatus FSTTask_SetTacticalMovementIntent::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller)
	{
		return EStateTreeRunStatus::Failed;
	}

	// 이동 목적을 별도 값으로 저장해서 디버그/후속 판단에서 StateTree 상태명에 의존하지 않게 한다.
	InstanceData.Controller->SetTacticalMovementIntent(InstanceData.MovementIntent);
	return EStateTreeRunStatus::Succeeded;
}

EStateTreeRunStatus FSTTask_SetTacticalFocusIntent::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller)
	{
		return EStateTreeRunStatus::Failed;
	}

	// 실제 Focus 회전 처리는 Global Task가 계속 갱신하고, 여기서는 어떤 대상을 볼지만 지정한다.
	InstanceData.Controller->SetTacticalFocusIntent(InstanceData.FocusIntent);
	return EStateTreeRunStatus::Succeeded;
}

EStateTreeRunStatus FSTTask_AttackTacticalTarget::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!ExecuteTacticalAttack(InstanceData.Controller, InstanceData.DamageAmount))
	{
		return EStateTreeRunStatus::Failed;
	}

	return InstanceData.bKeepRunningWhileTargetIsValid ? EStateTreeRunStatus::Running : EStateTreeRunStatus::Succeeded;
}

EStateTreeRunStatus FSTTask_AttackTacticalTarget::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.bKeepRunningWhileTargetIsValid)
	{
		return EStateTreeRunStatus::Succeeded;
	}

	if (!InstanceData.Controller || !InstanceData.Controller->HasTargetActor())
	{
		return EStateTreeRunStatus::Failed;
	}

	if (const UTacticalHealthComponent* HealthComponent = InstanceData.Controller->GetTargetActor()->FindComponentByClass<UTacticalHealthComponent>())
	{
		if (HealthComponent->IsDead())
		{
			InstanceData.Controller->ClearTargetActor();
			return EStateTreeRunStatus::Succeeded;
		}
	}

	return EStateTreeRunStatus::Running;
}

void FSTTask_AttackTacticalTarget::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (InstanceData.bClearFocusOnExit && InstanceData.Controller)
	{
		// 다음 상태에 공격 Focus가 남지 않도록 Focus Intent를 비운다.
		InstanceData.Controller->SetTacticalFocusIntent(ETacticalFocusIntent::None);
	}
}

EStateTreeRunStatus FSTTask_AttackOnceTacticalTarget::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);

	// 한 발 공격만 처리하고 바로 완료한다. 이후 이동/회피는 다음 State가 담당한다.
	return ExecuteTacticalAttack(InstanceData.Controller, InstanceData.DamageAmount)
		? EStateTreeRunStatus::Succeeded
		: EStateTreeRunStatus::Failed;
}

void FSTTask_AttackOnceTacticalTarget::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (InstanceData.bClearFocusOnExit && InstanceData.Controller)
	{
		InstanceData.Controller->SetTacticalFocusIntent(ETacticalFocusIntent::None);
	}
}

EStateTreeRunStatus FSTTask_SelectSimpleRepositionLocation::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.Controller || !InstanceData.Controller->HasTargetActor())
	{
		return EStateTreeRunStatus::Failed;
	}

	// 회피 위치는 현재 Pawn 위치와 현재 Target 위치를 기준으로 계산한다.
	APawn* ControlledPawn = InstanceData.Controller->GetPawn();
	AActor* TargetActor = InstanceData.Controller->GetTargetActor();
	if (!ControlledPawn || !TargetActor)
	{
		return EStateTreeRunStatus::Failed;
	}

	const FVector PawnLocation = ControlledPawn->GetActorLocation();
	const FVector TargetLocation = TargetActor->GetActorLocation();
	const FVector ToTarget = (TargetLocation - PawnLocation).GetSafeNormal2D();
	if (ToTarget.IsNearlyZero())
	{
		return EStateTreeRunStatus::Failed;
	}

	// Target을 바라보는 방향 기준의 좌/우 벡터와, Target에서 멀어지는 방향을 함께 사용한다.
	// 지금은 단순 회피지만, 나중에 이 부분을 EQS 위치 선택으로 교체할 수 있다.
	const FVector AwayFromTarget = -ToTarget;
	const FVector RightFromTargetLine = FVector::CrossProduct(FVector::UpVector, ToTarget).GetSafeNormal();
	const float MinDistance = FMath::Min(InstanceData.MinDistance, InstanceData.MaxDistance);
	const float MaxDistance = FMath::Max(InstanceData.MinDistance, InstanceData.MaxDistance);
	const int32 Attempts = FMath::Max(1, InstanceData.MaxProjectionAttempts);

	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(ControlledPawn->GetWorld());
	FVector SelectedLocation = PawnLocation;
	bool bProjected = false;

	for (int32 AttemptIndex = 0; AttemptIndex < Attempts; ++AttemptIndex)
	{
		// 매 시도마다 좌/우 방향, 거리, 약간의 회전값을 랜덤으로 섞어 같은 위치만 반복하지 않게 한다.
		const float SideSign = FMath::RandBool() ? 1.0f : -1.0f;
		const float Distance = FMath::FRandRange(MinDistance, MaxDistance);
		const float RandomYaw = FMath::FRandRange(-25.0f, 25.0f);

		FVector RepositionDirection = (RightFromTargetLine * SideSign) + (AwayFromTarget * InstanceData.AwayFromTargetWeight);
		RepositionDirection = RepositionDirection.GetSafeNormal2D().RotateAngleAxis(RandomYaw, FVector::UpVector);

		const FVector CandidateLocation = PawnLocation + (RepositionDirection * Distance);
		if (NavSystem)
		{
			// MoveTo가 실패하지 않도록 후보 위치를 NavMesh 위의 실제 이동 가능 지점으로 보정한다.
			FNavLocation ProjectedLocation;
			if (NavSystem->ProjectPointToNavigation(CandidateLocation, ProjectedLocation, InstanceData.ProjectionExtent))
			{
				SelectedLocation = ProjectedLocation.Location;
				bProjected = true;
				break;
			}
		}
		else
		{
			SelectedLocation = CandidateLocation;
			break;
		}
	}

	if (!bProjected && NavSystem)
	{
		UE_LOG(LogTacticalRepositionTask, Warning, TEXT("[TacticalAI][Reposition] %s failed to project reposition location"),
			*GetNameSafe(ControlledPawn));
		return EStateTreeRunStatus::Failed;
	}

	// 이 Task는 이동하지 않고 위치만 저장한다. 실제 이동은 다음 State의 MoveTo가 이 값을 사용한다.
	InstanceData.Controller->SetTacticalMoveLocation(SelectedLocation);
	UE_LOG(LogTacticalRepositionTask, Log, TEXT("[TacticalAI][Reposition] %s selected %s"),
		*GetNameSafe(ControlledPawn),
		*SelectedLocation.ToString());

	return EStateTreeRunStatus::Succeeded;
}

#if WITH_EDITOR
FText FSTTask_UpdateTacticalFocus::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Update Tactical Focus</b>"));
}

FText FSTTask_SetTacticalFocusRotationSpeed::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Set Tactical Focus Rotation Speed</b>"));
}

FText FSTTask_AdvanceTacticalPatrolLocation::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Advance Tactical Patrol Location</b>"));
}

FText FSTTask_SetTacticalMode::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Set Tactical Mode</b>"));
}

FText FSTTask_SetTacticalMovementIntent::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Set Tactical Movement Intent</b>"));
}

FText FSTTask_SetTacticalFocusIntent::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Set Tactical Focus Intent</b>"));
}

FText FSTTask_AttackTacticalTarget::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Attack Tactical Target</b>"));
}

FText FSTTask_AttackOnceTacticalTarget::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Attack Once Tactical Target</b>"));
}

FText FSTTask_SelectSimpleRepositionLocation::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	return FText::FromString(TEXT("<b>Select Simple Reposition Location</b>"));
}
#endif
