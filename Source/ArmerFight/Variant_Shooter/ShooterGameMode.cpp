// Copyright Epic Games, Inc. All Rights Reserved.
#include "Variant_Shooter/ShooterGameMode.h"
#include "Variant_Shooter/UI/ShooterUI.h"
#include "Variant_Shooter/AI/ShooterNPC.h"
#include "Variant_Shooter/ShooterCharacter.h"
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

void AShooterGameMode::CheckWinLossConditions()
{
    // 1. 检查 NPC 数量 (敌人)
    TArray<AActor*> AllNPCs;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AShooterNPC::StaticClass(), AllNPCs);

    int32 AliveNPCs = 0;
    for (AActor* Actor : AllNPCs)
    {
        if (AShooterNPC* NPC = Cast<AShooterNPC>(Actor))
        {
            // 假设你在 AArmerFightCharacter 中有 IsDead() 接口
            if (!NPC->IsDead()) AliveNPCs++;
        }
    }

    if (AliveNPCs <= 0)
    {
        EndGame(EGameOverStatus::Victory);
        return;
    }

    // 2. 检查玩家数量
    TArray<AActor*> AllPlayers;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AShooterCharacter::StaticClass(), AllPlayers);

    int32 AlivePlayers = 0;
    for (AActor* Actor : AllPlayers)
    {
        if (AShooterCharacter* Player = Cast<AShooterCharacter>(Actor))
        {
            if (!Player->IsDead()) AlivePlayers++;
        }
    }

    if (AlivePlayers <= 0)
    {
        EndGame(EGameOverStatus::GameOver);
    }
}

void AShooterGameMode::EndGame(EGameOverStatus Status)
{
    if (AArmerFightGameState* AF_GameState = GetGameState<AArmerFightGameState>())
    {
        AF_GameState->SetGameOverStatus(Status);
    }
}
