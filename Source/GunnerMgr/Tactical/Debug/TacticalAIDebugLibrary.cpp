// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalAIDebugLibrary.h"

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "TacticalAIDebugSubsystem.h"

static UTacticalAIDebugSubsystem* GetTacticalAIDebugSubsystem(const UObject* WorldContextObject)
{
	if (!GEngine)
	{
		return nullptr;
	}

	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
	if (!World)
	{
		return nullptr;
	}

	return World->GetSubsystem<UTacticalAIDebugSubsystem>();
}

void UTacticalAIDebugLibrary::SetNoiseDebugEnabled(const UObject* WorldContextObject, bool bEnableDraw, bool bEnableLog)
{
	if (UTacticalAIDebugSubsystem* DebugSubsystem = GetTacticalAIDebugSubsystem(WorldContextObject))
	{
		DebugSubsystem->SetNoiseDebugEnabled(bEnableDraw, bEnableLog);
	}
}

void UTacticalAIDebugLibrary::SetNoiseDebugDisplayMode(const UObject* WorldContextObject, ETacticalAIDebugDisplayMode NewDisplayMode)
{
	if (UTacticalAIDebugSubsystem* DebugSubsystem = GetTacticalAIDebugSubsystem(WorldContextObject))
	{
		DebugSubsystem->SetNoiseDebugDisplayMode(NewDisplayMode);
	}
}

void UTacticalAIDebugLibrary::SetNoiseDebugLogEnabled(const UObject* WorldContextObject, bool bEnableLog)
{
	if (UTacticalAIDebugSubsystem* DebugSubsystem = GetTacticalAIDebugSubsystem(WorldContextObject))
	{
		DebugSubsystem->SetNoiseDebugLogEnabled(bEnableLog);
	}
}

void UTacticalAIDebugLibrary::DrawNoiseEvent(const UObject* WorldContextObject, const FVector& Location, const FTacticalNoiseSettings& Settings, ETacticalNoiseType NoiseType, AActor* SourceActor)
{
	if (UTacticalAIDebugSubsystem* DebugSubsystem = GetTacticalAIDebugSubsystem(WorldContextObject))
	{
		// 실제 그리기/로그 정책은 Subsystem이 담당한다.
		DebugSubsystem->DrawNoiseEvent(Location, Settings, NoiseType, SourceActor);
	}
}
