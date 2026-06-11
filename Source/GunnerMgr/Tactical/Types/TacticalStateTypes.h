#pragma once

#include "CoreMinimal.h"
#include "TacticalStateTypes.generated.h"

/** AI가 지금 어떤 전술 맥락으로 행동 중인지 나타내는 요약 상태 */
UENUM(BlueprintType)
enum class ETacticalMode : uint8
{
	Idle,
	Objective,
	Patrol,
	Alert,
	Investigate,
	Engage,
	Reposition,
	FollowAlly,
	Retreat,
	Dead
};

/** 이동 레이어가 어떤 의도로 움직이는지 나타내는 상태 */
UENUM(BlueprintType)
enum class ETacticalMovementIntent : uint8
{
	None,
	MoveToObjective,
	Patrol,
	ChaseTarget,
	Reposition,
	MoveToCover,
	FollowAlly,
	HoldPosition
};

/** 시야/조준 레이어가 어디를 바라봐야 하는지 나타내는 상태 */
UENUM(BlueprintType)
enum class ETacticalFocusIntent : uint8
{
	None,
	MoveDirection,
	Target,
	AimLocation,
	Scan,
	Ally
};
