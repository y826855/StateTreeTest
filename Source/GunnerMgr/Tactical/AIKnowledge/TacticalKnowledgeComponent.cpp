// Copyright Epic Games, Inc. All Rights Reserved.

#include "TacticalKnowledgeComponent.h"

#include "Engine/World.h"

UTacticalKnowledgeComponent::UTacticalKnowledgeComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTacticalKnowledgeComponent::AddInfo(const FTacticalInfo& Info)
{
	FTacticalInfo NewInfo = Info;
	// 정보 생성 시간은 호출자가 아니라 저장소 기준 현재 시간으로 통일한다.
	NewInfo.CreatedTime = GetWorldTimeSeconds();

	TacticalInfos.Add(NewInfo);
	RemoveExpiredInfos();
}

void UTacticalKnowledgeComponent::AddTargetSighting(AActor* TargetActor, const FVector& Location, AActor* SourceActor, float LifeTime, float Confidence)
{
	// 시야로 확인한 Target 정보. StateTree의 HasKnownTarget 계열 조건에서 우선 사용한다.
	FTacticalInfo Info;
	Info.InfoType = ETacticalInfoType::TargetSighting;
	Info.SenseType = ETacticalSenseType::Sight;
	Info.Location = Location;
	Info.TargetActor = TargetActor;
	Info.SourceActor = SourceActor;
	Info.LifeTime = LifeTime;
	Info.Confidence = Confidence;

	AddInfo(Info);
}

void UTacticalKnowledgeComponent::AddHeardNoise(const FVector& Location, AActor* SourceActor, float LifeTime, float Confidence)
{
	// 소리는 Actor 추적이 아니라 위치 기반 조사 정보로 저장한다.
	FTacticalInfo Info;
	Info.InfoType = ETacticalInfoType::HeardNoise;
	Info.SenseType = ETacticalSenseType::Hearing;
	Info.Location = Location;
	Info.SourceActor = SourceActor;
	Info.LifeTime = LifeTime;
	Info.Confidence = Confidence;

	AddInfo(Info);
}

void UTacticalKnowledgeComponent::AddDanger(const FTacticalDangerInfo& DangerInfo)
{
	FTacticalDangerInfo NewDangerInfo = DangerInfo;
	// 위험 정보도 저장 시점 기준으로 만료 시간을 계산한다.
	NewDangerInfo.CreatedTime = GetWorldTimeSeconds();

	DangerInfos.Add(NewDangerInfo);
	RemoveExpiredInfos();
}

void UTacticalKnowledgeComponent::AddDangerAtLocation(const FVector& Location, float Radius, float DangerValue, float LifeTime, AActor* SourceActor, ETacticalDangerType DangerType)
{
	FTacticalDangerInfo DangerInfo;
	DangerInfo.Location = Location;
	DangerInfo.Radius = Radius;
	DangerInfo.DangerValue = DangerValue;
	DangerInfo.LifeTime = LifeTime;
	DangerInfo.SourceActor = SourceActor;
	DangerInfo.DangerType = DangerType;

	AddDanger(DangerInfo);
}

void UTacticalKnowledgeComponent::RemoveExpiredInfos()
{
	const float CurrentTime = GetWorldTimeSeconds();

	// 현재 시간을 기준으로 수명이 끝난 정보는 즉시 제거한다.
	TacticalInfos.RemoveAll(
		[CurrentTime](const FTacticalInfo& Info)
		{
			return Info.IsExpired(CurrentTime);
		}
	);

	DangerInfos.RemoveAll(
		[CurrentTime](const FTacticalDangerInfo& DangerInfo)
		{
			return DangerInfo.IsExpired(CurrentTime);
		}
	);
}

void UTacticalKnowledgeComponent::ClearKnowledge()
{
	TacticalInfos.Reset();
	DangerInfos.Reset();
}

TArray<FTacticalInfo> UTacticalKnowledgeComponent::GetTacticalInfos() const
{
	return TacticalInfos;
}

TArray<FTacticalDangerInfo> UTacticalKnowledgeComponent::GetDangerInfos() const
{
	return DangerInfos;
}

bool UTacticalKnowledgeComponent::HasKnownTarget() const
{
	FTacticalInfo UnusedInfo;
	return GetBestTargetInfo(UnusedInfo);
}

bool UTacticalKnowledgeComponent::GetBestTargetInfo(FTacticalInfo& OutInfo) const
{
	const float CurrentTime = GetWorldTimeSeconds();
	const FTacticalInfo* BestInfo = nullptr;

	for (const FTacticalInfo& Info : TacticalInfos)
	{
		if (Info.IsExpired(CurrentTime))
		{
			continue;
		}

		//TODO : 정보에도 중요한 정보인지 점수를 넣을 수 있게 하려함.
		//TODO : 정보끼리 비교하는 수식이 필요할듯.

		if (Info.InfoType != ETacticalInfoType::TargetSighting && Info.InfoType != ETacticalInfoType::LastKnownTarget)
		{
			// Target 판단에 사용할 수 있는 정보만 후보로 남긴다.
			continue;
		}

		if (!BestInfo || Info.CreatedTime > BestInfo->CreatedTime)
		{
			// 같은 종류의 정보가 여러 개면 가장 최근 정보를 사용한다.
			BestInfo = &Info;
		}
	}

	if (!BestInfo)
	{
		return false;
	}

	OutInfo = *BestInfo;
	return true;
}

bool UTacticalKnowledgeComponent::HasRecentNoise(float MaxAge) const
{
	FTacticalInfo NoiseInfo;
	if (!GetLastHeardNoiseInfo(NoiseInfo))
	{
		return false;
	}

	// 소리 정보가 있더라도 MaxAge보다 오래됐으면 조사 대상으로 보지 않는다.
	return NoiseInfo.GetAge(GetWorldTimeSeconds()) <= MaxAge;
}

bool UTacticalKnowledgeComponent::GetLastHeardNoiseInfo(FTacticalInfo& OutInfo) const
{
	const float CurrentTime = GetWorldTimeSeconds();
	const FTacticalInfo* BestInfo = nullptr;

	for (const FTacticalInfo& Info : TacticalInfos)
	{
		if (Info.IsExpired(CurrentTime) || Info.InfoType != ETacticalInfoType::HeardNoise)
		{
			// 만료됐거나 소리 정보가 아니면 청각 조사 후보에서 제외한다.
			continue;
		}

		//TODO 소리만으로 판단하고 있는데, 소리마다 중요도가 있을 수 있음
		//TODO 가중치를 통해 중요도 이하의 소리를 무시하는 경우도 있을거임
		if (!BestInfo || Info.CreatedTime > BestInfo->CreatedTime)
		{
			BestInfo = &Info;
		}
	}

	if (!BestInfo)
	{
		return false;
	}

	OutInfo = *BestInfo;
	return true;
}

bool UTacticalKnowledgeComponent::HasDangerNearby(const FVector& Location, float CheckRadius) const
{
	const float CurrentTime = GetWorldTimeSeconds();

	for (const FTacticalDangerInfo& DangerInfo : DangerInfos)
	{
		if (DangerInfo.IsExpired(CurrentTime))
		{
			continue;
		}

		const float EffectiveRadius = DangerInfo.Radius + FMath::Max(0.0f, CheckRadius);
		if (FVector::DistSquared(DangerInfo.Location, Location) <= FMath::Square(EffectiveRadius))
		{
			// 위험 반경과 추가 체크 반경을 합친 범위 안이면 위험 근처로 판단한다.
			return true;
		}
	}

	return false;
}

float UTacticalKnowledgeComponent::GetDangerScoreAtLocation(const FVector& Location) const
{
	const float CurrentTime = GetWorldTimeSeconds();
	float TotalDangerScore = 0.0f;

	// 여러 위험 구역이 겹칠 수 있으므로 위치별 위험 점수는 누적한다.
	for (const FTacticalDangerInfo& DangerInfo : DangerInfos)
	{
		TotalDangerScore += DangerInfo.GetDangerScoreAtLocation(Location, CurrentTime);
	}

	return TotalDangerScore;
}

float UTacticalKnowledgeComponent::GetWorldTimeSeconds() const
{
	const UWorld* World = GetWorld();
	return World ? World->GetTimeSeconds() : 0.0f;
}
