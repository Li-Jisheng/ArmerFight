#include "ArmerFightUIManager.h"
#include "ShooterUI.h"
#include "ShooterBulletCounterUI.h"
#include "Blueprint/UserWidget.h"

// Sets default values for this component's properties
UArmerFightUIManager::UArmerFightUIManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

}

void UArmerFightUIManager::InitializeUI()
{
	APlayerController* PC = Cast<APlayerController>(GetOwner());
	if (!PC || !PC->IsLocalController()) return;

	// 创建并显示主分数 UI
	if (MainUIClass)
	{
		MainUI = CreateWidget<UShooterUI>(PC, MainUIClass);
		if (MainUI) MainUI->AddToViewport(0);
	}

	// 创建并显示子弹计数 UI
	if (BulletUIClass)
	{
		BulletUI = CreateWidget<UShooterBulletCounterUI>(PC, BulletUIClass);
		if (BulletUI) BulletUI->AddToViewport(1); 
	}
}

void UArmerFightUIManager::UpdateTeamScore(uint8 TeamIndex, int32 Score)
{
	if (MainUI)
	{
		MainUI->BP_UpdateScore(TeamIndex, Score);
	}
}

void UArmerFightUIManager::UpdateBulletCounter(int32 MagazineSize, int32 Bullets)
{
	if (BulletUI)
	{
		BulletUI->BP_UpdateBulletCounter(MagazineSize, Bullets);
	}
}

void UArmerFightUIManager::UpdateHealthUI(float LifePercent)
{
	if (BulletUI)
	{
		BulletUI->BP_Damaged(LifePercent);
	}
}

// Called when the game starts
void UArmerFightUIManager::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UArmerFightUIManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

