// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Net/UnrealNetwork.h"
#include "ArmerFightGameState.generated.h"

/**
 * 
 */
UCLASS()
class ARMERFIGHT_API AArmerFightGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	/** 存储每个队伍的分数，标记为同步 */
	UPROPERTY(ReplicatedUsing = OnRep_TeamScores, BlueprintReadOnly, Category = "Scores")
	TArray<int32> TeamScores;
	
public:
	AArmerFightGameState();

	/** 当服务器更新分数并同步到客户端时触发 */
	UFUNCTION()
	void OnRep_TeamScores();

	/** 增加指定队伍的分数（仅在服务器调用） */
	void AddScore(uint8 TeamIndex);

	/** 获取同步属性的设置 */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

};
