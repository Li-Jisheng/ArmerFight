#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ArmerFightUIManager.generated.h"

class UShooterUI;
class UShooterBulletCounterUI;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ARMERFIGHT_API UArmerFightUIManager : public UActorComponent
{
	GENERATED_BODY()

protected:
	/** 配置项：主得分 UI 类 */
	UPROPERTY(EditAnywhere, Category = "UI|Classes")
	TSubclassOf<UShooterUI> MainUIClass;

	/** 配置项：子弹计数 UI 类 */
	UPROPERTY(EditAnywhere, Category = "UI|Classes")
	TSubclassOf<UShooterBulletCounterUI> BulletUIClass;

private:
	/** 持有的 UI 引用，防止 GC */
	UPROPERTY()
	TObjectPtr<UShooterUI> MainUI;

	UPROPERTY()
	TObjectPtr<UShooterBulletCounterUI> BulletUI;

public:	
	/** 构造函数 */
	UArmerFightUIManager();

	/** 初始化所有 UI 并添加到视口 */
	void InitializeUI();

	/** 更新分数的接口 */
	void UpdateTeamScore(uint8 TeamIndex, int32 Score);

	/** 更新子弹计数的接口 */
	void UpdateBulletCounter(int32 MagazineSize, int32 Bullets);

	/** 更新生命值的接口 */
	void UpdateHealthUI(float LifePercent);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
