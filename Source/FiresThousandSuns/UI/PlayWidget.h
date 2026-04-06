#pragma once

// Unreal
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"

// Coosys
#include "UI/Core/NamedValueSlider.h"
#include "Abilitys/AbilityManager.h"
#include "UI/Abilities/AbilitySlotManager.h"
#include "UI/Abilities/AbilityBar.h"

// FTS
#include "../FiresThousandSunsPlayerState.h"
#include "../FiresThousandSunsSaveGame.h"
#include "MenuContent.h"

#include "PlayWidget.generated.h"


UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API UPlayWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	InitSliders();
	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	SetAllSlidersStyle(const FSliderStyle& NewStyle);
	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	InitAbilitys(UAbilityManager* Manager);
	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	InitFlasks(UAbilityManager* Manager);

	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	ApplyPlayerStatistics(const FPlayerStatistics Stats);
	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	ApplyDefaultArenaConfiguration();
	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	FPlayerStatistics	GeneratePlayerStatistics() const;
	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	LoadArenaConfigFromSaveGame(UPARAM(ref) UFiresThousandSunsSaveGame* SaveGame);
	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	DebugSaveGame(UPARAM(ref) UFiresThousandSunsSaveGame* SaveGame) const;


	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	SaveArenaConfig(UPARAM(ref) UFiresThousandSunsSaveGame* SaveGame);
	UFUNCTION(Category = "PlayWidget", BlueprintCallable)
	void	TransferArenaConfigToGameInstance();


	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UMenuContentButton* ButtonDefaultConfig;

	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UNamedValueSlider* NVSlider_MovSpeed;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UNamedValueSlider* NVSlider_Life;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UNamedValueSlider* NVSlider_LifeRegen;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UNamedValueSlider* NVSlider_FireRes;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UNamedValueSlider* NVSlider_SpellSuppChance;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UNamedValueSlider* NVSlider_SpellSuppEffect;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UNamedValueSlider* NVSlider_Fortify;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UNamedValueSlider* NVSlider_MaxTotems;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UCheckBox* CheckBoxMultipleTotems;

	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UCheckBox* CheckBoxKrangledMode;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UCheckBox* CheckBoxUberMode;

	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UAbilityBar* AbilityBar;
	UPROPERTY(Category = "PlayWidget", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UAbilityBar* FlaskBar;

protected:
	virtual void NativeConstruct() override;
};
