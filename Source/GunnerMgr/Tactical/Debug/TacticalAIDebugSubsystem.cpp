// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalAIDebugSubsystem.h"

#include "DrawDebugHelpers.h"
#include "GameFramework/Actor.h"

DEFINE_LOG_CATEGORY_STATIC(LogTacticalAIDebug, Log, All);

void UTacticalAIDebugSubsystem::SetNoiseDebugEnabled(bool bEnableDraw, bool bEnableLog)
{
	NoiseDisplayMode = bEnableDraw ? ETacticalAIDebugDisplayMode::ShapeAndText : ETacticalAIDebugDisplayMode::None;
	bLogNoiseEvents = bEnableLog;
}

void UTacticalAIDebugSubsystem::SetNoiseDebugDisplayMode(ETacticalAIDebugDisplayMode NewDisplayMode)
{
	NoiseDisplayMode = NewDisplayMode;
}

void UTacticalAIDebugSubsystem::SetNoiseDebugLogEnabled(bool bEnableLog)
{
	bLogNoiseEvents = bEnableLog;
}

void UTacticalAIDebugSubsystem::DrawNoiseEvent(const FVector& Location, const FTacticalNoiseSettings& Settings, ETacticalNoiseType NoiseType, AActor* SourceActor)
{
	const FColor NoiseColor = GetColorForNoiseType(NoiseType);

	if (UWorld* World = GetWorld())
	{
		if (ShouldDrawNoiseShape())
		{
			const float Range = FMath::Max(0.0f, Settings.MaxRange);

			// 발생 지점은 작은 점으로, 들리는 범위는 와이어 구체로 표시한다.
			DrawDebugSphere(World, Location, 24.0f, 12, NoiseColor, false, NoiseDrawDuration, 0, 2.0f);
			if (Range > 0.0f)
			{
				DrawDebugSphere(World, Location, Range, 32, NoiseColor, false, NoiseDrawDuration, 0, NoiseRangeThickness);
			}
		}

		if (ShouldDrawNoiseText())
		{
			const FVector TextLocation = Location + FVector(0.0f, 0.0f, NoiseTextHeightOffset);
			const FString DebugText = FString::Printf(TEXT("%s\nRange %.0f / Loudness %.2f"),
				*StaticEnum<ETacticalNoiseType>()->GetNameStringByValue(static_cast<int64>(NoiseType)),
				Settings.MaxRange,
				Settings.Loudness);

			// 도형 없이도 이벤트 종류와 수치를 바로 확인할 수 있게 월드 텍스트를 띄운다.
			DrawDebugString(World, TextLocation, DebugText, SourceActor, NoiseColor, NoiseDrawDuration, true, 1.1f);
		}
	}

	if (bLogNoiseEvents)
	{
		UE_LOG(LogTacticalAIDebug, Log, TEXT("[TacticalAI][Debug][Noise] %s %s Location=%s Loudness=%.2f Range=%.1f Tag=%s"),
			*GetNameSafe(SourceActor),
			*StaticEnum<ETacticalNoiseType>()->GetNameStringByValue(static_cast<int64>(NoiseType)),
			*Location.ToString(),
			Settings.Loudness,
			Settings.MaxRange,
			*Settings.NoiseTag.ToString());
	}
}

FColor UTacticalAIDebugSubsystem::GetColorForNoiseType(ETacticalNoiseType NoiseType) const
{
	switch (NoiseType)
	{
	case ETacticalNoiseType::Footstep:
		return FootstepColor;
	case ETacticalNoiseType::Gunshot:
		return GunshotColor;
	default:
		return DefaultNoiseColor;
	}
}

bool UTacticalAIDebugSubsystem::ShouldDrawNoiseShape() const
{
	return NoiseDisplayMode == ETacticalAIDebugDisplayMode::ShapeOnly
		|| NoiseDisplayMode == ETacticalAIDebugDisplayMode::ShapeAndText;
}

bool UTacticalAIDebugSubsystem::ShouldDrawNoiseText() const
{
	return NoiseDisplayMode == ETacticalAIDebugDisplayMode::TextOnly
		|| NoiseDisplayMode == ETacticalAIDebugDisplayMode::ShapeAndText;
}
