// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ArmerFight.h"
#include "ShooterGameMode.generated.h"

class UShooterUI;

/**
 *  Simple GameMode for a first person shooter game
 *  Manages game UI
 *  Keeps track of team scores
 */
UCLASS(abstract)
class ARMERFIGHT_API AShooterGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
protected:

	/** Type of UI widget to spawn */
	UPROPERTY(EditAnywhere, Category="Shooter")
	TSubclassOf<UShooterUI> ShooterUIClass;

protected:

	/** Gameplay initialization */
	virtual void BeginPlay() override;

public:

	/** Increases the score for the given team */
	void IncrementTeamScore(uint8 TeamByte);

	/** 检查游戏胜负的逻辑 */
	void CheckWinLossConditions();

	/** 游戏结束时设置胜负状态 */
	void EndGame(EGameOverStatus Status);

	/** 用于 PlayerController 获取 UI 类型 */
	TSubclassOf<UShooterUI> GetShooterUIClass() const { return ShooterUIClass; }
};
