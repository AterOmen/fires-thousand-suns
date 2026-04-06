#include "LifeFlask.h"

// Unreal Engine
#include "Kismet/GameplayStatics.h"

// FTS
#include "../FiresThousandSunsPlayerState.h"
#include "../Buffs/DebuffDamageOverTime.h"
#include "../Buffs/BuffIgniteImmunity.h"
#include "../FuncLib.h"

ULifeFlask::ULifeFlask() {
	this->Cooldown->SetMaxUses(1);
	this->Cooldown->SetDuration(6.0);
	this->Cooldown->Reset();

	this->bIsInstant = true;
	this->CastTime->SetDuration(0.0);
	this->CastTime->Reset();

	this->TooltipName = "Life Flask";
	this->Description = "Restores a portion of your Life.";
	this->Modifiers = FString::Printf(TEXT("Recovers %d Life"), static_cast<int32>(this->HealValue));

	this->SetNewMaterial(this->GetWorld(), FString("/Script/Engine.Material'/Game/LevelPrototyping/Materials/flask-life-transparent_100x100_UIMat.flask-life-transparent_100x100_UIMat'"));
	this->ActivationSuccessSoundCue = LoadObject<USoundCue>(this->GetWorld(),
		*FString("/Script/Engine.SoundCue'/Game/TopDown/Blueprints/Audio/fts-flask_Cue.fts-flask_Cue'"));

}

void	ULifeFlask::PostInitProperties() {
	Super::PostInitProperties();

	UFuncLib::CheckObject(this->ActivationSuccessSoundCue, FUNC_APPEND(" failed to LoadObject() USoundCue"));
}

bool	ULifeFlask::Activate(FEffectParameters& Parameters) {
	for (auto target : Parameters.Targets) {
		AFiresThousandSunsPlayerState* state = Cast<AFiresThousandSunsPlayerState>(target);
		if (UFuncLib::CheckObject(state, FUNC_APPEND(" failed to cast target as Fires..PlayerState"))) {
			state->HealthManager->AddHP(this->HealValue);
		}
	}

	return Super::Activate(Parameters);
}
/////////////////////////////////

ULifeFlaskQuenching::ULifeFlaskQuenching() {
	this->TooltipName += " of Quenching";
	this->Modifiers += FString::Printf(TEXT("\nGrants Immunity to Ignite for %d seconds if used while Ignited\nRemoves all Burning when used"),
		static_cast<int32>(this->Duration)
	);

	this->SetNewMaterial(this->GetWorld(), FString("/Script/Engine.Material'/Game/LevelPrototyping/Materials/flask-life-magic_UIMat1.flask-life-magic_UIMat1'"));
}

bool	ULifeFlaskQuenching::Activate(FEffectParameters& Parameters) {
	for (auto target : Parameters.Targets) {
		auto state = Cast<AFiresThousandSunsPlayerState>(target);
		if (!state) {
			UE_LOG(LogTemp, Error, TEXT("[%s] Failed to cast target as Fires..PlayerState"), *FString(__FUNCTIONW__));
			continue;
		}

		auto ignite = state->BuffManager->GetBuffByClass(ADebuffIgnite::StaticClass(), false);
		if (ignite) {
			ignite->Destroy(); // will remove the ignite debuff
			auto buff = Cast<ABuffIgniteImmunity>(UFuncLib::SafeSpawnActor(Parameters.World, ABuffIgniteImmunity::StaticClass()));
			if (UFuncLib::CheckObject(buff, FUNC_APPEND(" failed to create buff with SafeSpawnActor()"))) {
				buff->SetBaseDuration(this->Duration);
				buff->AttachToActor(target->GetOwner(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false));
				buff->ApplyTo(target);
				UE_LOG(LogTemp, Warning, TEXT("[%s] Player %s used Life Flask of Quenching that removed an ignite"), __FUNCTIONW__, *target->GetName());
			}
		}
	}

	return Super::Activate(Parameters);
}

/////////////////////////////////

URubyFlask::URubyFlask() {
	this->Cooldown->SetMaxUses(1);
	this->Cooldown->SetDuration(15.0);
	this->Cooldown->Reset();

	this->bIsInstant = true;
	this->CastTime->SetDuration(0.0);
	this->CastTime->Reset();

	this->TooltipName = "Ruby Flask";
	this->Description = "Grants Fire Resistance for a short duration.";
	this->Modifiers = FString::Printf(TEXT("Lasts %.2f seconds\n+%d%% to maximum Fire Resistance"),
		this->Duration,
		static_cast<int32>(this->FireResistance * 100.0)
	);

	ConstructorHelpers::FClassFinder<ABuffRubyFlask> BuffClass(TEXT(BP_PATH_BUFFRUBYFLASK));
	if (UFuncLib::CheckObject(BuffClass.Class, FUNC_APPEND(" failed to get Actor class ").Append(BP_PATH_BUFFRUBYFLASK))) {
		UFuncLib::CheckObject(BuffClass.Class, FUNC_APPEND(" BuffClass.Class is null"));
		this->_BuffClass = BuffClass.Class;
	}
	else {
		this->_BuffClass = ABuffRubyFlask::StaticClass();
	}

	this->SetNewMaterial(this->GetWorld(), FString("/Script/Engine.Material'/Game/LevelPrototyping/Materials/flask-fire-transparent_100x100_UIMat.flask-fire-transparent_100x100_UIMat'"));
	this->ActivationSuccessSoundCue = LoadObject<USoundCue>(this->GetWorld(),
		*FString("/Script/Engine.SoundCue'/Game/TopDown/Blueprints/Audio/fts-flask_Cue.fts-flask_Cue'"));
}

void	URubyFlask::PostInitProperties() {
	Super::PostInitProperties();

	UFuncLib::CheckObject(this->ActivationSuccessSoundCue, FUNC_APPEND(" failed to LoadObject() USoundCue"));
	UFuncLib::CheckObject(this->_BuffClass, FUNC_APPEND(" this->_BuffClass is null"));
}

bool	URubyFlask::Activate(FEffectParameters& Parameters) {
	for (auto target : Parameters.Targets) {
		auto buff = Cast<ABuffRubyFlask>(UFuncLib::SafeSpawnActor(Parameters.World, this->_BuffClass));
		if (UFuncLib::CheckObject(buff, FUNC_APPEND(" failed to create buff with SafeSpawnActor()"))) {
			buff->BonusFireResistance = this->FireResistance;
			buff->SetBaseDuration(this->Duration);
			buff->AttachToActor(target->GetOwner(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false));
			buff->ApplyTo(target);
			/*
				TODO: pb: target is the PlayerState (see BP Arena)
					using a PlayerState as target is not possible for NPC...
					how do we manage HP or any statistics without PlayerState ?
					how do we replicate NPC state/attributes ?
			*/
		}
	}

	return Super::Activate(Parameters);
}

/////////////////////////////////

URubyFlaskQuenching::URubyFlaskQuenching() {
	this->TooltipName += " of Quenching";
	this->Modifiers += FString::Printf(TEXT("\nGrants Immunity to Ignite for %d seconds if used while Ignited\nRemoves all Burning when used"),
		static_cast<int32>(this->Duration)
	);

	this->SetNewMaterial(this->GetWorld(), FString("/Script/Engine.Material'/Game/LevelPrototyping/Materials/flask-fire-magic_UIMat1.flask-fire-magic_UIMat1'"));
}

bool	URubyFlaskQuenching::Activate(FEffectParameters& Parameters) {
	for (auto target : Parameters.Targets) {
		auto state = Cast<AFiresThousandSunsPlayerState>(target);
		if (!state) {
			UE_LOG(LogTemp, Error, TEXT("[%s] Failed to cast target as Fires..PlayerState"), *FString(__FUNCTIONW__));
			continue;
		}

		auto ignite = state->BuffManager->GetBuffByClass(ADebuffIgnite::StaticClass(), false);
		if (ignite) {
			ignite->Destroy(); // will remove the ignite debuff
			auto buff = Cast<ABuffIgniteImmunity>(UFuncLib::SafeSpawnActor(Parameters.World, ABuffIgniteImmunity::StaticClass()));
			if (UFuncLib::CheckObject(buff, FUNC_APPEND(" failed to create buff with SafeSpawnActor()"))) {
				buff->SetBaseDuration(this->Duration);
				buff->AttachToActor(target->GetOwner(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false));
				buff->ApplyTo(target);
				UE_LOG(LogTemp, Warning, TEXT("[%s] Player %s used Ruby Flask of Quenching that removed an ignite"), __FUNCTIONW__, *target->GetName());
			}
		}
	}

	return Super::Activate(Parameters);
}

