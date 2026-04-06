
#include "FiresThousandSunsSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "FuncLib.h"

static void	debugSaveGame(const FString scope = "UFiresThousandSunsSaveGame::debugSaveGame") {
	UE_LOG(LogTemp, Log, TEXT("[%s] Save to user Dir ? %s"), *scope, FPaths::ShouldSaveToUserDir() ? TEXT("yes") : TEXT("no"));
	UE_LOG(LogTemp, Log, TEXT("[%s] Save Game Path : %s"), *scope, *FPaths::EngineSavedDir());


	//UEnhancedInputLocalPlayerSubsystem::AddMappingContext()

}

UFiresThousandSunsSaveGame* UFiresThousandSunsSaveGame::LoadSave(FString InSlotName) {
	debugSaveGame(FString(__FUNCTION__));
	UE_LOG(LogTemp, Log, TEXT("[%s] slot name : %s"), __FUNCTIONW__, *InSlotName);
    USaveGame* LoadedGame = UGameplayStatics::LoadGameFromSlot(InSlotName, 0);
	if (!LoadedGame) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to load SaveGame from slot: %s"), __FUNCTIONW__, *InSlotName);
		return nullptr;
	}
	auto saveFile = LoadedGame->GetPathName();
	UE_LOG(LogTemp, Log, TEXT("[%s] Loaded SaveGame from path: %s"), __FUNCTIONW__, *saveFile);

	auto SaveGameObject = Cast<UFiresThousandSunsSaveGame>(LoadedGame);
	if (!SaveGameObject) {
		UE_LOG(LogTemp, Error, TEXT("[%s] Cast failed for UFiresThousandSunsSaveGame from slot: %s"), __FUNCTIONW__, *InSlotName);
		return nullptr;
	}

    if (SaveGameObject->bKrangledUnlocked) {
        D(FString("bKrangledUnlocked true"));
    }

    //if (SaveGameObject) { D(SaveGameObject->ToString()); }
    return SaveGameObject;
}

UFiresThousandSunsSaveGame* UFiresThousandSunsSaveGame::CreateSave(FString InSlotName, TSubclassOf<UFiresThousandSunsSaveGame> SaveGameClass) {
	debugSaveGame(FString(__FUNCTION__));
    //USaveGame* SaveGame = UGameplayStatics::CreateSaveGameObject(SaveGameClass ? SaveGameClass->StaticClass() : UFiresThousandSunsSaveGame::StaticClass());
    USaveGame* SaveGame = UGameplayStatics::CreateSaveGameObject(UFiresThousandSunsSaveGame::StaticClass());
	if (!SaveGame) {
		UE_LOG(LogTemp, Error, TEXT("[%s] Failed to create SaveGame object for slot: %s"), __FUNCTIONW__, *InSlotName);
		return nullptr;
	}

    auto Fires_SG = Cast<UFiresThousandSunsSaveGame>(SaveGame);
	if (!Fires_SG) {
		UE_LOG(LogTemp, Error, TEXT("[%s] Cast failed for UFiresThousandSunsSaveGame"), __FUNCTIONW__);
		return nullptr;
	}

	UE_LOG(LogTemp, Log, TEXT("[%s] Created SaveGame object for slot: %s. State:\n%s"), __FUNCTIONW__, *InSlotName, *Fires_SG->ToString());
    D(Fires_SG->ToString());

	Fires_SG->SlotName = InSlotName;
    Fires_SG->Save();

    return Fires_SG;
}

///////////////////////////////////////////////////

UFiresThousandSunsSaveGame::UFiresThousandSunsSaveGame() {
}

bool    UFiresThousandSunsSaveGame::Save() {
    //D(this->ToString());

    bool success = UGameplayStatics::SaveGameToSlot(this, this->SlotName, 0);
    if (success) {
		UE_LOG(LogTemp, Log, TEXT("[%s] Game saved successfully to slot: %s"), __FUNCTIONW__, *this->SlotName);
    } else {
		UE_LOG(LogTemp, Error, TEXT("[%s] Failed to save game to slot: %s"), __FUNCTIONW__, *this->SlotName);
    }
    return success;
}

void	UFiresThousandSunsSaveGame::TryUnlockKrangledMode(int32 PhasesSurvived) {
    if (!this->bKrangledUnlocked && PhasesSurvived >= 5 && this->PlayerStatistics == FPlayerStatistics()) {
        this->bKrangledUnlocked = true;
        this->Save();
        D(FString("bKrangledUnlocked true"));
    }
}

// to facilitate Blueprint node branching
void	UFiresThousandSunsSaveGame::SetAllVolumes(float NewMasterVolume, float NewEffectsVolume, float NewMusicVolume, float NewDialoguesVolume, float NewAmbientVolume) {
	this->MasterVolume = NewMasterVolume;
	this->EffectsVolume = NewEffectsVolume;
	this->MusicVolume = NewMusicVolume;
	this->DialoguesVolume = NewDialoguesVolume;
	this->AmbientVolume = NewAmbientVolume;
}


FString	UFiresThousandSunsSaveGame::ToString() const {
    return FString::Printf(TEXT(
		"name: \"%s\"\n"
		"\tvolumes:\n"
			"\t\tmaster: %f\n"
			"\t\teffects: %f\n"
			"\t\tmusic: %f\n"
			"\t\tdialogues: %f\n"
			"\t\tambient: %f\n"
		"\tmaxFramerate: %d\n"
		"\tplayerStatistics:\n"
			"\t\tmoveSpeed: %f\n"
			"\t\tlife: %d\n"
			"\t\tlifeRegen: %d\n"
			"\t\tfireRes: %f\n"
			"\t\tsuppChance: %f\n"
			"\t\tsuppEffect: %f\n"
			"\t\tfortify: %f\n"
			"\t\tlessDmg : %f\n"
		),
        *this->SlotName,
			this->MasterVolume,
			this->EffectsVolume,
			this->MusicVolume,
			this->DialoguesVolume,
			this->AmbientVolume,
		this->MaxFramerate,
			this->PlayerStatistics.MovementSpeed,
			(int32)this->PlayerStatistics.Life,
			(int32)this->PlayerStatistics.LifeRegeneration,
			this->PlayerStatistics.FireResistance,
			this->PlayerStatistics.SpellSuppressionChance,
			this->PlayerStatistics.SpellSuppressionEffect,
			this->PlayerStatistics.FortifyEffect
    );
}

FString	UFiresThousandSunsSaveGame::GetSlotName() const { return this->SlotName; }
