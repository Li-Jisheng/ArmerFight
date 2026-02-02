// Fill out your copyright notice in the Description page of Project Settings.


#include "ArmerFightGameState.h"
#include "Variant_Shooter/ShooterGameMode.h"
#include "ShooterUI.h"
#include "Kismet/GameplayStatics.h"
#include "Variant_Shooter/ShooterPlayerController.h"
#include "ArmerFightUIManager.h"
#include "Net/UnrealNetwork.h"

AArmerFightGameState::AArmerFightGameState()
{
	bReplicates = true;

	// 初始化数组
	TeamScores.Init(0, 2);
}

// 定义哪些属性需要联网同步
void AArmerFightGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// 将同步变量从服务器复制到所有客户端
	DOREPLIFETIME(AArmerFightGameState, TeamScores);
	DOREPLIFETIME(AArmerFightGameState, GameOverStatus);
}

void AArmerFightGameState::AddScore(uint8 TeamIndex)
{
	// 服务器修改分数
	if (HasAuthority() && TeamScores.IsValidIndex(TeamIndex))
	{
		TeamScores[TeamIndex]++;
	}
}

void AArmerFightGameState::OnRep_TeamScores()
{
	// 这里通过获取本地 PlayerController 找到 UI 引用
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	AShooterPlayerController* ShooterPC = Cast<AShooterPlayerController>(PlayerController);

	if (ShooterPC && ShooterPC->IsLocalController())
	{
		// 通过 PC 的 UIManager 更新分数
		UArmerFightUIManager* UIComp = ShooterPC->GetUIManager();
		if (UIComp)
		{
			for (int32 i = 0; i < TeamScores.Num(); ++i)
			{
				UIComp->UpdateTeamScore(i, TeamScores[i]);
			}
		}
	}
}

void AArmerFightGameState::OnRep_GameOverStatus()
{
	// 获取本地玩家控制器
	APlayerController* Client_PlayerController = GetWorld()->GetFirstPlayerController();

	// 检查是否是本地控制
	if (Client_PlayerController && Client_PlayerController->IsLocalController())
	{
		// 获取 UI 管理器
		AShooterPlayerController* ShooterPlayerController = Cast<AShooterPlayerController>(Client_PlayerController);
		if (ShooterPlayerController && ShooterPlayerController->GetUIManager())
		{
			// 调用UI管理器
			if (GameOverStatus == EGameOverStatus::Victory)
			{
				UE_LOG(LogTemp, Log, TEXT("客户端显示：你赢了！"));
			}
			else if (GameOverStatus == EGameOverStatus::GameOver)
			{
				UE_LOG(LogTemp, Log, TEXT("客户端显示：你输了！"));
			}
		}
	}
}

void AArmerFightGameState::SetGameOverStatus(EGameOverStatus NewStatus)
{
	GameOverStatus = NewStatus;
}
