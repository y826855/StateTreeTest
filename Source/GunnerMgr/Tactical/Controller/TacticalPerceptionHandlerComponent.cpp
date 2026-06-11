// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalPerceptionHandlerComponent.h"

#include "TacticalAIController.h"
#include "TacticalKnowledgeComponent.h"
#include "Perception/AISense.h"
#include "Perception/AISense_Hearing.h"
#include "Perception/AISense_Sight.h"

DEFINE_LOG_CATEGORY_STATIC(LogTacticalPerceptionHandler, Log, All);

UTacticalPerceptionHandlerComponent::UTacticalPerceptionHandlerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTacticalPerceptionHandlerComponent::HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	ATacticalAIController* Controller = GetOwnerTacticalController();
	if (!Controller || !Actor)
	{
		return;
	}

	UTacticalKnowledgeComponent* Knowledge = Controller->GetTacticalKnowledgeComponent();

	if (Stimulus.WasSuccessfullySensed())
	{
		// Sight는 확정 TargetActor로 쓰고, Hearing은 Actor 추적이 아니라 위치 기반 정보로만 사용한다.
		if (Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
		{
			if (!Controller->IsHostileActor(Actor))
			{
				if (Actor == Controller->GetTargetActor())
				{
					Controller->ClearTargetActor();
				}

				return;
			}

			Controller->SetTargetActor(Actor);

			if (Knowledge)
			{
				// 시야로 확정한 Target은 Knowledge에도 Actor와 위치를 함께 저장한다.
				Knowledge->AddTargetSighting(Actor, Actor->GetActorLocation(), Controller->GetPawn(), 5.0f, Stimulus.Strength);
				UE_LOG(LogTacticalPerceptionHandler, Log, TEXT("[TacticalAI][Knowledge] %s stored sight target %s at %s"),
					*GetNameSafe(Controller->GetPawn()),
					*GetNameSafe(Actor),
					*Actor->GetActorLocation().ToString());
			}
		}

		if (Stimulus.Type == UAISense::GetSenseID<UAISense_Hearing>())
		{
			if (!Controller->IsHostileActor(Actor))
			{
				return;
			}

			Controller->SetTacticalAimLocation(Stimulus.StimulusLocation);
			if (!Controller->HasTargetActor())
			{
				Controller->SetTacticalFocusIntent(ETacticalFocusIntent::AimLocation);
			}
			else
			{
				Controller->UpdateTacticalFocus();
			}

			UE_LOG(LogTacticalPerceptionHandler, Log, TEXT("[TacticalAI][Hearing] %s heard %s at %s Tag=%s Strength=%.2f"),
				*GetNameSafe(Controller->GetPawn()),
				*GetNameSafe(Actor),
				*Stimulus.StimulusLocation.ToString(),
				*Stimulus.Tag.ToString(),
				Stimulus.Strength);

			if (Knowledge)
			{
				// 소리는 Actor 확정 추적이 아니라 조사할 위치 정보로 저장한다.
				Knowledge->AddHeardNoise(Stimulus.StimulusLocation, Actor, 4.0f, Stimulus.Strength);
				UE_LOG(LogTacticalPerceptionHandler, Log, TEXT("[TacticalAI][Knowledge] %s stored heard noise from %s at %s Tag=%s"),
					*GetNameSafe(Controller->GetPawn()),
					*GetNameSafe(Actor),
					*Stimulus.StimulusLocation.ToString(),
					*Stimulus.Tag.ToString());
			}
		}

		return;
	}

	if (Actor == Controller->GetTargetActor() && Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
	{
		// 현재 Target을 시야에서 놓친 경우에만 TargetActor를 정리한다.
		Controller->ClearTargetActor();
	}
}

ATacticalAIController* UTacticalPerceptionHandlerComponent::GetOwnerTacticalController() const
{
	return Cast<ATacticalAIController>(GetOwner());
}
