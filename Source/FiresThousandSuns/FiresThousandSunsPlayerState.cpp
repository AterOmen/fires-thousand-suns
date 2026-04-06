
#include "FiresThousandSunsPlayerState.h"

// C++
#include <algorithm>

// Coosys
#include "Systems/HealthManager.h"

// FTS
#include "FuncLib.h"
#include "FiresThousandSunsGameInstance.h"
#include "FiresThousandSunsPlayerController.h"
#include "Actors/Totem.h"
#include "Abilitys/LifeFlask.h"
#include "Abilitys/AbilityFlameDash.h"
#include "Abilitys/AbilityMoltenShell.h"
#include "Abilitys/AbilityHelper.h"
#include "Buffs/BuffMoltenShell.h"
#include "Buffs/BuffRubyFlask.h"
#include "Buffs/BuffFortify.h"
#include "Buffs/DebuffDamageOverTime.h"
#include "Buffs/DebuffCauterisedFlesh.h"
#include "Buffs/BuffIgniteImmunity.h"

constexpr float D_LEN = 5.0f;
void	AFiresThousandSunsPlayerState::PrintStatistics(const FPlayerStatistics& Stats) {
	if (GEngine) {
		D_(GEngine->AddOnScreenDebugMessage(-1, D_LEN, FColor::Cyan, FString::Printf(
			TEXT(
				"Movement Speed          : %d\n"
				"Life                    : %d\n"
				"Life Regeneration       : %d\n"
				"Fire Resistance         : %d\n"
				"Spell Supression Chance : %d\n"
				"Spell Supression Effect : %d\n"
				"Fortify Stacks          : %d\n"
				"Maximum Totem Amount    : %d\n"
				"Multiple Totems Support : %s\n"
			),
			Stats.MovementSpeed,
			Stats.Life,
			Stats.LifeRegeneration,
			Stats.FireResistance,
			Stats.SpellSuppressionChance,
			Stats.SpellSuppressionEffect,
			Stats.FortifyEffect,
			Stats.bMultipleTotems ? "true" : "false"
		)));
	}
}

AFiresThousandSunsPlayerState::AFiresThousandSunsPlayerState() {
	this->_InitPreBeginPlay();
}

void	AFiresThousandSunsPlayerState::_InitPreBeginPlay() {
	this->AbilityManager = NewObject<UAbilityManager>(this, GEN_UNAME(this));
	this->FlaskManager = NewObject<UAbilityManager>(this, GEN_UNAME(this));
	UAbilityHelper::PopulateAbilityManager(this->AbilityManager, this);
	UAbilityHelper::PopulateFlaskManager(this->FlaskManager, this);

	// Buffs
	this->BuffManager = CreateDefaultSubobject<UBuffManager>(TEXT("BuffManager"));
	// must be built in the constructor, has to be done in a valid world (when the owner has a world)

	// HealthManager
	this->HealthManager = NewObject<UHealthManager>(this, GEN_UNAME(this));
	this->HealthManager->SetMaxHP(this->PlayerStatistics.Life);
	this->HealthManager->SetHP(this->PlayerStatistics.Life);


}

void	AFiresThousandSunsPlayerState::_InitPostBeginPlay() {
	UE_LOG(LogTemp, Warning, TEXT("[%s]"), __FUNCTIONW__);

	// Buffs
	this->AddOwnedComponent(this->BuffManager);
	//this->BuffManager->RegisterComponent();

	// link abilityManager to the FTS_PlayerController
	auto FTS_PlayerController = Cast<AFiresThousandSunsPlayerController>(this->GetPlayerController());
	if (FTS_PlayerController) {
		FTS_PlayerController->LinkAbilityManagerToMovements(this->AbilityManager);
	} else {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to get or cast as FTS_PlayerController"), __FUNCTIONW__);
	}

}

void AFiresThousandSunsPlayerState::BeginPlay() {
	Super::BeginPlay();

	this->_InitPostBeginPlay();

	// Check Cooldowns Worlds
	int32 count = this->AbilityManager->GetAbilityAmount();
	for (int32 i = 0; i < count; i++) {
		auto ability = this->AbilityManager->GetAbility(i);
		if (ability) {
			UFuncLib::CheckObject(ability->Cooldown->World, FUNC_APPEND(" Missing Cooldown->World on ability"));
			UFuncLib::CheckObject(ability->CastTime->World, FUNC_APPEND(" Missing CastTime->World on ability"));
		}

	}
}

float	AFiresThousandSunsPlayerState::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) {
	//UE_LOG(LogTemp, Warning, TEXT("[%s] Player %s took %.2f unmitigated damage"), __FUNCTIONW__, *this->GetName(), DamageAmount);
	if (bIsDead) {
		//UE_LOG(LogTemp, Warning, TEXT("[%s] Player %s is already dead, cannot take damage"), __FUNCTIONW__, *this->GetName());
		return 0.0f;
	}
	if (IsValid(this->HealthManager)) {
		const bool bIsHit = DamageEvent.DamageTypeClass && !DamageEvent.DamageTypeClass->IsChildOf(UDamageOverTime::StaticClass());
		if (bIsHit) {
			this->_ApplyOnHitEffects(DamageAmount);
		}
		DamageAmount = this->_ApplyMitigation(DamageAmount);
		if (bIsHit) {
			DamageAmount = this->_ApplyHitMitigation(DamageAmount);
			DamageAmount = this->_ApplyGuardSkills(DamageAmount);
			UE_LOG(LogTemp, Warning, TEXT("[%s] Player %s took %.2f Hit damage"), __FUNCTIONW__, *this->GetName(), DamageAmount);
		} else {
			DamageAmount = this->_ApplyDotMitigation(DamageAmount);
			//UE_LOG(LogTemp, Warning, TEXT("[%s] Player %s took %.2f DoT damage"), __FUNCTIONW__, *this->GetName(), DamageAmount);
		}
		this->HealthManager->RemoveHP(DamageAmount);
	} else {
		UE_LOG(LogTemp, Error, TEXT("[%s] Player %s has no HealthManager"), __FUNCTIONW__, *this->GetName());
		return 0.0f;
	}

	return DamageAmount;
}

void	AFiresThousandSunsPlayerState::_ApplyOnHitEffects(float BaseDamage) {
	if (BaseDamage <= 0.0) {
		UE_LOG(LogTemp, Error, TEXT("[%s] BaseDamage is zero or negative, skipping on-hit effects"), __FUNCTIONW__);
		return;
	}

	// ignite
	auto buffIgniteImmunity = Cast<ABuffIgniteImmunity>(this->BuffManager->GetBuffByClass(ABuffIgniteImmunity::StaticClass()));
	if (buffIgniteImmunity) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Player %s has Ignite Immunity, skipping ignite application"), __FUNCTIONW__, *this->GetName());
	} else {
		auto debuff = Cast<ADebuffIgnite>(UFuncLib::SafeSpawnActor(this->GetWorld(), ADebuffIgnite::StaticClass()));
		if (UFuncLib::CheckObject(debuff, FUNC_APPEND(" failed to create buff with SafeSpawnActor()"))) {
			debuff->DamagePerSecond = BaseDamage * 0.9 / debuff->GetBaseDuration();
			UE_LOG(LogTemp, Warning, TEXT("[%s] Ignite DamagePerSecond = %f"), __FUNCTIONW__, debuff->DamagePerSecond);
			debuff->AttachToActor(this, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false)); // FIX: this should be in Buff::ApplyTo()
			debuff->ApplyTo(this);
		}
	}
}

double	AFiresThousandSunsPlayerState::_ApplyMitigation(double damage) const {
	auto RubyFlaskBuff = Cast<ABuffRubyFlask>(this->BuffManager->GetBuffByClass(ABuffRubyFlask::StaticClass()));
	auto tileDebuff = Cast<ADebuffCauterisedFlesh>(this->BuffManager->GetBuffByClass(ADebuffCauterisedFlesh::StaticClass()));

	FPlayerStatistics	Statistics = this->PlayerStatistics;
	double fireRes = Statistics.FireResistance / 100.0; // ie max fire res, we assume player is always overcapped
	// cap is 90% fire resistance
	double finalFireRes = std::min(0.90,
		fireRes
		+ (RubyFlaskBuff ? RubyFlaskBuff->BonusFireResistance : 0.0)
		- (tileDebuff ? tileDebuff->MalusFireResistance : 0.0)
	);

	//double rubyFlaskLess = RubyFlaskBuff ? RubyFlaskBuff->LessFireDamage : 0.0; // removed in 3.24.0
	//double supressLess = (suppRand <= (Statistics.SpellSuppressionChance / 100.0) ? 1.0 : 0.0) * (Statistics.SpellSuppressionEffect / 100.0);
	return damage
		* (1.0 - finalFireRes)
		//* (1.0 - rubyFlaskLess)
		//* (1.0 - supressLess) // cannot be blocked or dodged or suppressed
		;
}

double	AFiresThousandSunsPlayerState::_ApplyHitMitigation(double damage) const {
	ABuffFortify* FortifyBuff = Cast<ABuffFortify>(this->BuffManager->GetBuffByClass(ABuffFortify::StaticClass()));
	double fortifyLess = FortifyBuff ? FortifyBuff->FortifyStacks / 100.0 : 0.0;

	return damage
		* (1.0 - fortifyLess)
		;
}

double	AFiresThousandSunsPlayerState::_ApplyDotMitigation(double damage) const {
	return damage;
}

double	AFiresThousandSunsPlayerState::_ApplyGuardSkills(double damage) const {
	UBuffManager* manager = this->GetComponentByClass<UBuffManager>();
	if (UFuncLib::CheckObject(manager, "AFiresThousandSunsPlayerState::_ApplyGuardSkills() failed to get Buff Manager")) {
		UClass* buffClasses[3] = { ABuffGuard::StaticClass(), ABuffMoltenShell::StaticClass(), ABuffVaalMoltenShell::StaticClass() };
		for (int32 t = 0; t < 3; t++) {
			ABuffGuard* GuardBuff = Cast<ABuffGuard>(manager->GetBuffByClass(buffClasses[t]));
			if (GuardBuff) {
				double healthBefore = GuardBuff->HealthManager->GetHP();
				GuardBuff->HealthManager->RemoveHP(damage * GuardBuff->Absorption);
				damage -= (healthBefore - GuardBuff->HealthManager->GetHP());
			}
		}
	}
	return damage;
}

void	AFiresThousandSunsPlayerState::AddBonusCooldownRecoverySpeed(float value) {
	if (value < 0.0f) {
		UE_LOG(LogTemp, Error, TEXT("[%s] BonusCooldownRecoverySpeed cannot be negative, ignoring value %f. Use RemoveBonusCooldownRecoverySpeed()"), __FUNCTIONW__, value);
		return;
	}
	this->BonusCooldownRecoverySpeed += value;
	this->_ApplyBonusCooldownRecoverySpeed();
}

void AFiresThousandSunsPlayerState::RemoveBonusCooldownRecoverySpeed(float value) {
	if (value < 0.0f) {
		UE_LOG(LogTemp, Error, TEXT("[%s] BonusCooldownRecoverySpeed cannot be negative, ignoring value %f. Use AddBonusCooldownRecoverySpeed()"), __FUNCTIONW__, value);
		return;
	}
	this->BonusCooldownRecoverySpeed -= value;
	this->_ApplyBonusCooldownRecoverySpeed();
}

void	AFiresThousandSunsPlayerState::_ApplyBonusCooldownRecoverySpeed() const {
	for (int32 i = 0; i < this->AbilityManager->GetAbilityAmount(); i++) {
		auto ability = this->AbilityManager->GetAbility(i);
		// ability must be FlameDash (travel type)
		if (ability && ability->GetClass()->IsChildOf(UAbilityFlameDash::StaticClass())) {
			ability->Cooldown->ApplyRecoverySpeed(1.0 + this->BonusCooldownRecoverySpeed);
		}
	}
}

void	AFiresThousandSunsPlayerState::RegisterTotem(AActor* Totem) {
	if (!Totem) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Totem is nullptr"), __FUNCTIONW__);
		return;
	}
	if (this->activeTotems.Contains(Totem)) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Totem %s already registered"), __FUNCTIONW__, *Totem->GetName());
		return;
	}

	if (this->activeTotems.Num() >= this->PlayerStatistics.MaxTotems) {
		AActor* OldestTotem = this->activeTotems[0];
		this->activeTotems.RemoveAt(0); // We do it now, dont wait for the totem destroyed event. The DeathEvent takes time to process (animation).
		auto asTotem = Cast<ATotem>(OldestTotem);
		if (asTotem) {
			asTotem->TriggerDeathEvent();
		} else {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to cast oldest totem as ATotem, class is %s"), __FUNCTIONW__, *OldestTotem->GetClass()->GetName());
		}
	}

	int32 i = this->activeTotems.Add(Totem);
}

void	AFiresThousandSunsPlayerState::UnregisterTotem(AActor* Totem) {
	if (!Totem) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Totem is nullptr"), __FUNCTIONW__);
		return;
	}
	if (!this->activeTotems.Contains(Totem)) {
		//UE_LOG(LogTemp, Warning, TEXT("[%s] Totem %s not found in active totems"), __FUNCTIONW__, *Totem->GetName());
		return;
	}
	int32 i = this->activeTotems.Remove(Totem);
}

void	AFiresThousandSunsPlayerState::ApplyLifeRegeneration(float DeltaSeconds) {
	if (this->SteppedOnATile > 0) {
		return;
	}
	this->HealthManager->AddHP(this->PlayerStatistics.LifeRegeneration * DeltaSeconds);
}

/*
	Apply buffs and debuffs to the player state. This is not used currently.
	This is useful to order the application of buffs and debuffs in a specific way, and apply some conditions in-between them.
	Example:
		1. order the damage application and healing application :
			- apply healing
			- apply conditional buffs (like damage on full life support)
			- apply damage debuffs (eg this or Blood Rage)
*/
void	AFiresThousandSunsPlayerState::ApplyBuffs(float DeltaTime) {
	if (!this->BuffManager) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] BuffManager is nullptr"), __FUNCTIONW__);
		return;
	}

	if (auto dotDebuff = Cast<ADebuffDamageOverTime>(this->BuffManager->GetBuffByClass(ADebuffDamageOverTime::StaticClass()))) {
		UGameplayStatics::ApplyDamage(this, dotDebuff->DamagePerSecond * DeltaTime, nullptr, nullptr, dotDebuff->DamageType);
	} else {
		//UE_LOG(LogTemp, Warning, TEXT("[%s] No dot debuff found"), __FUNCTIONW__);
	}
}

void	AFiresThousandSunsPlayerState::ApplyTilesDamage(float DeltaTime) {
	if (this->SteppedOnATile == 0) {
		return;
	}
	UGameplayStatics::ApplyDamage(this, 10000.0f * DeltaTime, nullptr, nullptr, UDamageOverTime::StaticClass());
}

static ADebuffCauterisedFlesh* AddNewTileDebuffTo(AActor* Target) {
	auto buff = Cast<ADebuffCauterisedFlesh>(UFuncLib::SafeSpawnActor(Target->GetWorld(), ADebuffCauterisedFlesh::StaticClass()));
	if (UFuncLib::CheckObject(buff, FUNC_APPEND(" Failed to create buff with SafeSpawnActor()"))) {
		buff->SetBaseDuration(-1); // infinite duration
		buff->AttachToActor(Target, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false));
		buff->ApplyTo(Target);
	}
	return buff;
}

void	AFiresThousandSunsPlayerState::IncrementSteppedOnATile() {
	if (this->SteppedOnATile < 0) {
		UE_LOG(LogTemp, Error, TEXT("[%s] SteppedOnATile is negative (%d), reseting. This should not happen."), __FUNCTIONW__, this->SteppedOnATile);
		this->SteppedOnATile = 0; // reset the counter
	}
	this->SteppedOnATile++;

	// if no tile debuff, apply it
	auto buff = Cast<ADebuffCauterisedFlesh>(this->BuffManager->GetBuffByClass(ADebuffCauterisedFlesh::StaticClass()));
	auto needToCreateBuff = false;
	if (this->SteppedOnATile == 1) {
		if (buff) {
			UE_LOG(LogTemp, Log, TEXT("[%s] SteppedOnATile++ (%d) : Player already has a Cauterised Flesh debuff, it should be a lingering debuff."), __FUNCTIONW__, this->SteppedOnATile);
		} else {
			needToCreateBuff = true;
			UE_LOG(LogTemp, Log, TEXT("[%s] SteppedOnATile++ (%d) : Player stepped on a tile, creating Cauterised Flesh debuff"), __FUNCTIONW__, this->SteppedOnATile);
		}
	} else {
		if (buff) {
			UE_LOG(LogTemp, Log, TEXT("[%s] SteppedOnATile++ (%d) : Player stepped on multiple tiles, already has Cauterised Flesh debuff"), __FUNCTIONW__, this->SteppedOnATile);
		} else {
			needToCreateBuff = true;
			UE_LOG(LogTemp, Error, TEXT("[%s] SteppedOnATile++ (%d) : Player stepped on multiple tiles, but does not have buff... Creating a new one."), __FUNCTIONW__, this->SteppedOnATile);
		}
	}
	if (needToCreateBuff) {
		buff = AddNewTileDebuffTo(this);
	}
	buff->SetBaseDuration(-1); // infinite duration
	buff->SetLifeSpan(-1);
}

void	AFiresThousandSunsPlayerState::DecrementSteppedOnATile() {
	if (this->SteppedOnATile <= 0) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] SteppedOnATile-- is already 0, cannot decrement. Ignoring event."), __FUNCTIONW__);
		return;
	}

	this->SteppedOnATile--;
	if (this->SteppedOnATile == 0) {
		auto buff = Cast<ADebuffCauterisedFlesh>(this->BuffManager->GetBuffByClass(ADebuffCauterisedFlesh::StaticClass()));
		if (buff) {
			// good, nothing to do, the buff is already applied
			UE_LOG(LogTemp, Log, TEXT("[%s] SteppedOnATile-- (%d) : Player left a tile and has Cauterised Flesh debuff, updating it to lingering debuff"), __FUNCTIONW__, this->SteppedOnATile);
		} else {
			UE_LOG(LogTemp, Error, TEXT("[%s] SteppedOnATile-- (%d) : Left a tile and Player has no Cauterised Flesh debuff to remove"), __FUNCTIONW__, this->SteppedOnATile);
			buff = AddNewTileDebuffTo(this);
		}
		buff->SetBaseDuration(buff->LingeringDuration);
		buff->SetLifeSpan(buff->LingeringDuration);
	} else {
		UE_LOG(LogTemp, Log, TEXT("[%s] SteppedOnATile-- (%d) : Player left a tile, but still is on another"), __FUNCTIONW__, this->SteppedOnATile, this->SteppedOnATile);
	}
}
