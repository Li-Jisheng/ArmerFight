// Copyright Epic Games, Inc. All Rights Reserved.
#include "Variant_Shooter/ShooterGameMode.h"
#include "ShooterUI.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "ArmerFightGameState.h"

void AShooterGameMode::BeginPlay()
{
	Super::BeginPlay();
}

void AShooterGameMode::IncrementTeamScore(uint8 TeamByte)
{
    // 获取 GameState 并命令其加分
    AArmerFightGameState* AF_GameState = GetGameState<AArmerFightGameState>();
    if (AF_GameState)
    {
        uint8 WinnerTeam = (TeamByte == 1) ? 0 : 1;
        AF_GameState->AddScore(WinnerTeam);
    }
}