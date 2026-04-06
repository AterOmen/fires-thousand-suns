
#pragma once

// Unreal Engine
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
//#include "EnhancedInputSubsystems.h" // TMP
#include "InputMappingContext.h"
// FTS
#include "FiresThousandSunsPlayerState.h"

#include "FiresThousandSunsSaveGame.generated.h"


UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API UFiresThousandSunsSaveGame : public USaveGame
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	static UFiresThousandSunsSaveGame* LoadSave(FString SlotName);
	UFUNCTION(BlueprintCallable)
	static UFiresThousandSunsSaveGame* CreateSave(FString SlotName, TSubclassOf<UFiresThousandSunsSaveGame> SaveGameClass);
	
	UFiresThousandSunsSaveGame();
	UFUNCTION(BlueprintCallable)
	bool	Save();
	UFUNCTION(BlueprintCallable)
	void	TryUnlockKrangledMode(int32 PhasesSurvived);

	UFUNCTION(BlueprintCallable)
	void	SetAllVolumes(float NewMasterVolume, float NewEffectsVolume, float NewMusicVolume, float NewDialoguesVolume, float NewAmbientVolume);

	UFUNCTION(BlueprintCallable)
	FString	ToString() const;
	UFUNCTION(BlueprintCallable)
	FString	GetSlotName() const;
	// void	SetNewSaveName(FString NewName);

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString SlotName;

	// video settings
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool	bShowFPS = false;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32	MaxFramerate = 100;

	// audio settings
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float	MasterVolume = 0.75f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float	EffectsVolume = 0.75f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float	MusicVolume = 0.5f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float	DialoguesVolume = 0.75f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float	AmbientVolume = 0.75f;

	// keybindings settings
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<FString, FKey>	KeyBindings; // TODO: delete and make sure it's not used in BP
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UInputMappingContext* ActiveInputMappingContext = nullptr; // TODO: delete and make sure it's not used in BP
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<FEnhancedActionKeyMapping> KeyMappings;

	// arena settings
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FPlayerStatistics	PlayerStatistics;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<TSubclassOf<UAbility>>	AbilityLayout;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<TSubclassOf<UAbility>>	FlaskLayout;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool	bKrangledUnlocked = false;
protected:
private:
};
