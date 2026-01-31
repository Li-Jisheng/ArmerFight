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

	// 将 TeamScores 标记为从服务器复制到所有客户端
	DOREPLIFETIME(AArmerFightGameState, TeamScores);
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