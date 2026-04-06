#pragma once

// Unreal
#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Blueprint/UserWidget.h"

// FTS
#include "FiresThousandSunsPlayerState.h"
#include "FiresThousandSunsSaveGame.h"
#include "SnakeGrid.h"
#include "ConfigFetcher.h"

#include "FiresThousandSunsGameInstance.generated.h"


UCLASS()
class FIRESTHOUSANDSUNS_API UFiresThousandSunsGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	UFiresThousandSunsGameInstance();
	UFUNCTION(BlueprintCallable)
	void Init() override;

	UFUNCTION(BlueprintCallable)
	void	ApplyEngineSettings();
	UFUNCTION(BlueprintCallable)
	void	InitSaveGame(FString SaveName, TSubclassOf<UFiresThousandSunsSaveGame> SaveGameClass);
	UFUNCTION(BlueprintCallable)
	void	AddDebugMessage(FString Message);
	UFUNCTION(BlueprintCallable)
	void	InitAbilitys();
	UFUNCTION(BlueprintCallable)
	void	InitFlasks();

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString StartTime;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UFiresThousandSunsSaveGame* Fires_SG = nullptr;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UUserWidget*	UserWidgetRef = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UUserWidget*	DebugWidget = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FPlayerStatistics	BaseStats;

	UPROPERTY(BlueprintReadWrite)
	UAbilityManager* AbilityManager = nullptr;
	UPROPERTY(BlueprintReadWrite)
	UAbilityManager* FlaskManager = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<TSubclassOf<UAbility>>	AbilityLayout;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<TSubclassOf<UAbility>>	FlaskLayout;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool	bUberMode = false;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool	bKrangledWaves = false;

	// TMP ?
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	USnakeGrid*		DegenGrid;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UConfig* GameConfig;
	UFUNCTION(Category = "FTS Config", BlueprintCallable)
	bool	DisableWidgetIfConfigNotFound(UWidget* Widget, const FString& ConfigKey); // no const so it becomes impure in BP
};
