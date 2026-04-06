#include "PlayWidget.h"
#include "../Abilitys/AbilityFlameDash.h"
#include "../Abilitys/AbilityMoltenShell.h"
#include "../Abilitys/AbilityTotem.h"
#include "../Abilitys/LifeFlask.h"
#include "../FiresThousandSunsSaveGame.h"
#include "../FuncLib.h"

void	UPlayWidget::NativeConstruct() {
	Super::NativeConstruct();

	this->InitSliders();
	UFiresThousandSunsGameInstance* Fires_GI = Cast<UFiresThousandSunsGameInstance>(this->GetGameInstance());
	this->InitAbilitys(Fires_GI->AbilityManager);
	this->InitFlasks(Fires_GI->FlaskManager);
	this->CheckBoxUberMode->SetIsChecked(true);

	FScriptDelegate script;
	script.BindUFunction(this, "ApplyDefaultArenaConfiguration");
	this->ButtonDefaultConfig->Button->OnClicked.Add(script);
}

void	UPlayWidget::InitSliders() {
	this->NVSlider_MovSpeed->SetTitleAndRange(			NSLOCTEXT("Fires", "NVSlider_MovSpeed_Name",		"Bonus Movement Speed"),		0.0f, 100.0f);
	this->NVSlider_Life->SetTitleAndRange(				NSLOCTEXT("Fires", "NVSlider_Life_Name",			"Life"),						1.0f, 10000.0f);
	this->NVSlider_LifeRegen->SetTitleAndRange(			NSLOCTEXT("Fires", "NVSlider_LifeRegen_Name",		"Life Regeneration Rate"),		0.0f, 1000.0f);
	this->NVSlider_FireRes->SetTitleAndRange(			NSLOCTEXT("Fires", "NVSlider_FireRes_Name",			"Fire Resistance"),				0.0f, 90.0f);
	this->NVSlider_SpellSuppChance->SetTitleAndRange(	NSLOCTEXT("Fires", "NVSlider_SpellSuppChance_Name",	"Spell Suppression Chance"),	0.0f, 100.0f);
	this->NVSlider_SpellSuppEffect->SetTitleAndRange(	NSLOCTEXT("Fires", "NVSlider_SpellSuppEffect_Name",	"Spell Suppression Effect"),	40.0f, 60.0f);
	this->NVSlider_Fortify->SetTitleAndRange(			NSLOCTEXT("Fires", "NVSlider_Fortify_Name",			"Fortify Stacks"),				0.0f, 20.0f);
	this->NVSlider_MaxTotems->SetTitleAndRange(			NSLOCTEXT("Fires", "NVSlider_MaxTotems_Name",		"Maximum Totems"),				1.0f, 10.0f);

	this->ApplyDefaultArenaConfiguration();
}

void	UPlayWidget::SetAllSlidersStyle(const FSliderStyle& NewStyle) {
	this->NVSlider_MovSpeed->SliderWidget->SetWidgetStyle(NewStyle);
	this->NVSlider_Life->SliderWidget->SetWidgetStyle(NewStyle);
	this->NVSlider_LifeRegen->SliderWidget->SetWidgetStyle(NewStyle);
	this->NVSlider_FireRes->SliderWidget->SetWidgetStyle(NewStyle);
	this->NVSlider_SpellSuppChance->SliderWidget->SetWidgetStyle(NewStyle);
	this->NVSlider_SpellSuppEffect->SliderWidget->SetWidgetStyle(NewStyle);
	this->NVSlider_Fortify->SliderWidget->SetWidgetStyle(NewStyle);
	this->NVSlider_MaxTotems->SliderWidget->SetWidgetStyle(NewStyle);
}

static inline void	ClearAbilitySlot(UWidget* Slot) {
	UAbilitySlot* AbSlot = Cast<UAbilitySlot>(Slot);
	if (UFuncLib::CheckObject(AbSlot, "UPlayWidget ClearAbilitySlot() cast failed : UAbilitySlot")) {
		AbSlot->UnLinkAbility();
	}
}

void	UPlayWidget::InitAbilitys(UAbilityManager* Manager) { // rename to load abilities and flasks bars
	this->AbilityBar->LoadAbilityManager(Manager);
	ClearAbilitySlot(this->AbilityBar->UI_Manager->ContainerPanel->GetChildAt(0));
	ClearAbilitySlot(this->AbilityBar->UI_Manager->ContainerPanel->GetChildAt(2));
	ClearAbilitySlot(this->AbilityBar->UI_Manager->ContainerPanel->GetChildAt(4));
}

void	UPlayWidget::InitFlasks(UAbilityManager* Manager) {
	this->FlaskBar->LoadAbilityManager(Manager);
}

void	UPlayWidget::ApplyPlayerStatistics(const FPlayerStatistics Stats) {
	this->NVSlider_MovSpeed->UpdateWithValue(Stats.MovementSpeed);
	this->NVSlider_Life->UpdateWithValue(Stats.Life);
	this->NVSlider_LifeRegen->UpdateWithValue(Stats.LifeRegeneration);
	this->NVSlider_FireRes->UpdateWithValue(Stats.FireResistance);
	this->NVSlider_SpellSuppChance->UpdateWithValue(Stats.SpellSuppressionChance);
	this->NVSlider_SpellSuppEffect->UpdateWithValue(Stats.SpellSuppressionEffect);
	this->NVSlider_Fortify->UpdateWithValue(Stats.FortifyEffect);
	this->NVSlider_MaxTotems->UpdateWithValue(Stats.MaxTotems);
	this->CheckBoxMultipleTotems->SetIsChecked(Stats.bMultipleTotems);
}

void	UPlayWidget::ApplyDefaultArenaConfiguration() {
	this->ApplyPlayerStatistics(FPlayerStatistics());
}

FPlayerStatistics	UPlayWidget::GeneratePlayerStatistics() const {
	return FPlayerStatistics{
		(int32)this->NVSlider_MovSpeed->GetValue(),
		(int32)this->NVSlider_Life->GetValue(),
		(int32)this->NVSlider_LifeRegen->GetValue(),
		(int32)this->NVSlider_FireRes->GetValue(),
		(int32)this->NVSlider_SpellSuppChance->GetValue(),
		(int32)this->NVSlider_SpellSuppEffect->GetValue(),
		(int32)this->NVSlider_Fortify->GetValue(),
		(int32)this->NVSlider_MaxTotems->GetValue(),
		this->CheckBoxMultipleTotems->IsChecked()
	};
}

void	UPlayWidget::LoadArenaConfigFromSaveGame(UPARAM(ref) UFiresThousandSunsSaveGame* SaveGame) {
	if (!SaveGame) {
		UE_LOG(LogTemp, Error, TEXT("[%s] SaveGame is null"), __FUNCTIONW__);
		return;
	}

	this->ApplyPlayerStatistics(SaveGame->PlayerStatistics);
	this->AbilityBar->UI_Manager->SetLayout(SaveGame->AbilityLayout);
	this->FlaskBar->UI_Manager->SetLayout(SaveGame->FlaskLayout, true);
	//this->DebugSaveGame(SaveGame);
}


void	UPlayWidget::SaveArenaConfig(UPARAM(ref) UFiresThousandSunsSaveGame* SaveGame) {
	if (!SaveGame) {
		UE_LOG(LogTemp, Error, TEXT("[%s] SaveGame is null"), __FUNCTIONW__);
		return;
	}

	SaveGame->PlayerStatistics = this->GeneratePlayerStatistics();
	SaveGame->AbilityLayout = this->AbilityBar->UI_Manager->GetLayout();
	SaveGame->FlaskLayout = this->FlaskBar->UI_Manager->GetLayout();
	SaveGame->Save();
	//this->DebugSaveGame(SaveGame);
}

void	UPlayWidget::DebugSaveGame(UPARAM(ref) UFiresThousandSunsSaveGame* SaveGame) const {
	if (GEngine) {
		int i = 0;
		for (TSubclassOf<UAbility> Ability : SaveGame->AbilityLayout) {
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Ability[%d] "), i).Append(
				Ability ? Ability->GetName() : "nullptr"));
			i++;
		}
		i = 0;
		for (TSubclassOf<UAbility> Flask : SaveGame->FlaskLayout) {
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Flask[%d] "), i).Append(
				Flask ? Flask->GetName() : "nullptr"));
			i++;
		}
	}
}

// repetitive with SaveArenaConfig. Use SaveGame for all shared values and only transfer unsaved values ?
void	UPlayWidget::TransferArenaConfigToGameInstance() {
	UFiresThousandSunsGameInstance* Fires_GI = Cast<UFiresThousandSunsGameInstance>(this->GetGameInstance());
	if (UFuncLib::CheckObject(Fires_GI, FString(__FUNCTIONW__).Append(" Game instance is null or cast failed "))) {
		// shared with SaveGame
		Fires_GI->BaseStats = this->GeneratePlayerStatistics();
		Fires_GI->AbilityLayout = this->AbilityBar->UI_Manager->GetLayout();
		Fires_GI->FlaskLayout = this->FlaskBar->UI_Manager->GetLayout();
		// not saved, thus not shared
		Fires_GI->bUberMode = this->CheckBoxUberMode->IsChecked();
		Fires_GI->bKrangledWaves = this->CheckBoxKrangledMode->IsChecked();
	}
}
