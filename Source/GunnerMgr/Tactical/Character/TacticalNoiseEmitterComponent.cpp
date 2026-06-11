// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalNoiseEmitterComponent.h"

#include "TacticalAIDebugLibrary.h"
#include "Perception/AISense_Hearing.h"
#include "GameFramework/Actor.h"

DEFINE_LOG_CATEGORY_STATIC(LogTacticalNoiseEmitter, Log, All);

UTacticalNoiseEmitterComponent::UTacticalNoiseEmitterComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	FootstepNoise.Loudness = 0.45f;
	FootstepNoise.MaxRange = 650.0f;
	FootstepNoise.NoiseTag = TEXT("Noise.Footstep");

	GunshotNoise.Loudness = 1.0f;
	GunshotNoise.MaxRange = 3500.0f;
	GunshotNoise.NoiseTag = TEXT("Noise.Gunshot");
}

void UTacticalNoiseEmitterComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* OwnerActor = GetOwner();
	UWorld* World = GetWorld();
	if (!bEmitFootstepNoise || !OwnerActor || !World)
	{
		return;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if (CurrentTime - LastFootstepNoiseTime < FootstepInterval)
	{
		return;
	}

	// 평면 속도만 비교해서 낙하/점프보다 실제 이동 발걸음에 가깝게 판단한다.
	const float Speed2D = OwnerActor->GetVelocity().Size2D();
	if (Speed2D < FootstepMinSpeed)
	{
		return;
	}

	LastFootstepNoiseTime = CurrentTime;
	EmitFootstepNoise();
}

void UTacticalNoiseEmitterComponent::EmitNoise(ETacticalNoiseType NoiseType)
{
	EmitNoiseWithSettings(GetSettingsForNoiseType(NoiseType), NoiseType);
}

void UTacticalNoiseEmitterComponent::EmitGunshotNoise()
{
	EmitNoise(ETacticalNoiseType::Gunshot);
}

void UTacticalNoiseEmitterComponent::EmitFootstepNoise()
{
	EmitNoise(ETacticalNoiseType::Footstep);
}

void UTacticalNoiseEmitterComponent::EmitNoiseWithSettings(const FTacticalNoiseSettings& Settings, ETacticalNoiseType NoiseType)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor)
	{
		return;
	}

	UAISense_Hearing::ReportNoiseEvent(
		this,
		OwnerActor->GetActorLocation(),
		Settings.Loudness,
		OwnerActor,
		Settings.MaxRange,
		Settings.NoiseTag);

	// Hearing 이벤트와 같은 위치/범위를 전역 Tactical 디버그 시스템에 전달한다.
	UTacticalAIDebugLibrary::DrawNoiseEvent(this, OwnerActor->GetActorLocation(), Settings, NoiseType, OwnerActor);

	UE_LOG(LogTacticalNoiseEmitter, Verbose, TEXT("[TacticalAI][Noise] %s emitted %s Loudness=%.2f Range=%.1f Tag=%s"),
		*GetNameSafe(OwnerActor),
		*StaticEnum<ETacticalNoiseType>()->GetNameStringByValue(static_cast<int64>(NoiseType)),
		Settings.Loudness,
		Settings.MaxRange,
		*Settings.NoiseTag.ToString());
}

const FTacticalNoiseSettings& UTacticalNoiseEmitterComponent::GetSettingsForNoiseType(ETacticalNoiseType NoiseType) const
{
	switch (NoiseType)
	{
	case ETacticalNoiseType::Footstep:
		return FootstepNoise;
	case ETacticalNoiseType::Gunshot:
		return GunshotNoise;
	default:
		return FootstepNoise;
	}
}
