// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

/** Main log category used across the project */
DECLARE_LOG_CATEGORY_EXTERN(LogArmerFight, Log, All);

// 判定游戏胜负的枚举
UENUM(BlueprintType)
enum class EGameOverStatus : uint8
{
	Active,		// 游戏运行
	Victory,	// 胜利
	GameOver	// 失败
};