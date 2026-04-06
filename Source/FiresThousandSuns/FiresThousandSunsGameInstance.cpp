#include "FiresThousandSunsGameInstance.h"

#include "UI/DebugWidget.h"
#include "FuncLib.h"
#include "Misc/DateTime.h"
#include "Abilitys/AbilityHelper.h"

UFiresThousandSunsGameInstance::UFiresThousandSunsGameInstance() {
	UFuncLib::Fires_GI = this;
	FDateTime now = FDateTime::Now();
	this->StartTime = FString::Printf(
		TEXT("%d-%02d-%02d_%02d-%02d-%02d_"),
		now.GetYear(), now.GetMonth(), now.GetDay(),
		now.GetHour(), now.GetMinute(), now.GetSecond()
	);


	auto fullLogPath = FPaths::ConvertRelativePathToFull(FPaths::ProjectLogDir());
	UFuncLib::LogFile = FString(*fullLogPath).Append(this->StartTime).Append(PATH_LOGFILE_RUNTIMEERRORS);
}

void UFiresThousandSunsGameInstance::Init() {
	Super::Init();
	this->ApplyEngineSettings();

	this->GameConfig = NewObject<UConfig>(this, GEN_UNAME(this));
	this->GameConfig->UpdateConfig(FString(URL_CONFIG_FILE));
}

void	UFiresThousandSunsGameInstance::ApplyEngineSettings() {
	if (GEngine && GetWorld()) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Applying engine settings..."), __FUNCTIONW__);
		GEngine->Exec(GetWorld(), TEXT("r.ScreenPercentage 100"));
		GEngine->Exec(GetWorld(), TEXT("sg.TextureQuality 3"));
		GEngine->Exec(GetWorld(), TEXT("sg.ViewDistanceQuality 3"));
	} else {
		UE_LOG(LogTemp, Warning, TEXT("[%s] GEngine or GetWorld() is null!"), __FUNCTIONW__);
	}
}

void	UFiresThousandSunsGameInstance::InitSaveGame(FString SaveName, TSubclassOf<UFiresThousandSunsSaveGame> SaveGameClass) {
	this->Fires_SG = UFiresThousandSunsSaveGame::LoadSave(SaveName);
	if (!this->Fires_SG) {
		this->Fires_SG = UFiresThousandSunsSaveGame::CreateSave(SaveName, SaveGameClass);
	}
}

void	UFiresThousandSunsGameInstance::AddDebugMessage(FString Message) {
	if (!this->IsValidLowLevel()) {
		// NOTE: the editor often crashes here when stopping a PIE session, probly because the GI is being destroyed.
		UE_LOG(LogTemp, Warning, TEXT("[%s] GameInstance is not valid!"), __FUNCTIONW__);
	}
	if (!this->DebugWidget) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] DebugWidget is not set!"), __FUNCTIONW__);
		return;
	}

	UDebugWidget* debugW = Cast<UDebugWidget>(this->DebugWidget);
	if (debugW && debugW->IsValidLowLevel()) {
		debugW->AddMessage(Message);
	}
}

/*
	We should keep a per-player set of abilities and flasks in the PlayerState/Pawn.
	// FIXMAYBE: Specific to this solo game : abilities and flasks are created here too, for the MainMenu PlayWidget.
*/
void	UFiresThousandSunsGameInstance::InitAbilitys() { // rename to load abilities and flasks bars
	this->AbilityManager = NewObject<UAbilityManager>(this, GEN_UNAME(this));
	UAbilityHelper::PopulateAbilityManager(this->AbilityManager, this);
}

void	UFiresThousandSunsGameInstance::InitFlasks() {
	this->FlaskManager = NewObject<UAbilityManager>(this, GEN_UNAME(this));
	UAbilityHelper::PopulateFlaskManager(this->FlaskManager, this);
}

bool	UFiresThousandSunsGameInstance::DisableWidgetIfConfigNotFound(UWidget* Widget, const FString& ConfigKey) {
	if (this->GameConfig && !this->GameConfig->Get(ConfigKey).IsEmpty()) {
		return false;
	}
	if (Widget) {
		Widget->SetVisibility(ESlateVisibility::Collapsed);
	}
	return true;
}
