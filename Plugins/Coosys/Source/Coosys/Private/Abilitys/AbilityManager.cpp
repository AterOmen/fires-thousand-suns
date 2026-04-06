#include "Abilitys/AbilityManager.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"

constexpr int32	DEFAULT_SLOTS_AMOUNT = 5;

UAbilityManager::UAbilityManager() {
	this->_Abilitys.SetNum(DEFAULT_SLOTS_AMOUNT);
}

void	UAbilityManager::PostInitProperties() {
	Super::PostInitProperties();
	this->_Abilitys.SetNum(DEFAULT_SLOTS_AMOUNT);

	// TMP: until we refactor this as an ActorComponent, and attach it to the player controller or actor
	this->playerCtrl = UGameplayStatics::GetPlayerController(this->GetWorld(), 0);
}

void	UAbilityManager::AddAbility(UAbility* Ability) {
	this->_Abilitys.Push(Ability);
	Ability->AbilityManager = this;
}

void	UAbilityManager::SetAbilityAmount(int Amount) {
	this->_Abilitys.SetNum(std::max(0, Amount));
}

bool	UAbilityManager::SetAbility(int Index, UAbility* Ability) {
	if (Index >= this->_Abilitys.Num()) {
		return false;
	}
	this->_Abilitys[Index] = Ability;
	if (Ability) {
		Ability->AbilityManager = this;
	}
	return true;
}

UAbility* UAbilityManager::GetAbility(int Index) const {
	if (Index >= this->_Abilitys.Num()) {
		return nullptr;
	}
	return this->_Abilitys[Index];
}

UAbility* UAbilityManager::GetAbilityByClass(const TSubclassOf<UAbility> AbilityClass) const {
	if (UClass* TargetClass = AbilityClass.Get()) {
		for (UAbility* Ability : this->_Abilitys) {
			if (Ability && Ability->IsA(TargetClass)) {
				return Ability;
			}
		}
	}
	return nullptr;
}

int32		UAbilityManager::GetAbilityAmount() const { return this->_Abilitys.Num(); }


bool	UAbilityManager::SetCastedAbility(UAbility* Ability, const FEffectParameters& InParameters) {
	if (this->_bIsCasting || !Ability) {
		//DCOL(FColor::Purple, "SetCastedAbility() refused, already casting or supplied ability is null");
		return false;
	}

	if (!this->playerCtrl) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] this->playerCtrl is null"), __FUNCTIONW__);
		return false;
	}

	this->_CastedAbility = Ability;
	this->_Parameters = InParameters;
	this->_bIsCasting = true;
	OnStartCasting.Broadcast();

	FVector	location = InParameters.CursorHitLocation;
	location.Z = InParameters.ActorInstigator->GetActorLocation().Z;
	FRotator rot = UKismetMathLibrary::FindLookAtRotation(InParameters.ActorInstigator->GetActorLocation(),	location);
	InParameters.ActorInstigator->SetActorRotation(rot);
	//DCOL(FColor::Purple, FString::SanitizeFloat(Ability->CastTime->Remaining()).Append("s remaining until cast ends"));
	//UE_LOG(LogTemp, Log, TEXT("[%s] Casting ability %s with cast time %.2f seconds"),
		//__FUNCTIONW__, *Ability->GetName(), Ability->CastTime->Remaining());
	UKismetSystemLibrary::Delay(this->GetWorld(), Ability->CastTime->Remaining(),
		FLatentActionInfo(0, (int64)this, *FString("FinalizeCastedAbility"), this));
	return true;
}

void	UAbilityManager::FinalizeCastedAbility() {
	this->_CastedAbility->CastTime->Reset();// Delay() will not match perfectly the CastTime recharge, so we force reset to update _lastUse
	//DCOL(FColor::Purple, FString::SanitizeFloat(this->_CastedAbility->CastTime->Remaining()).Append(" (has just been reset by FinalizeCastedAbility())"));
	this->_CastedAbility->Activate(this->_Parameters);
	this->_CastedAbility = nullptr;
	this->_bIsCasting = false;
	OnStopCasting.Broadcast();
}

bool	UAbilityManager::GetIsCasting() const { return this->_bIsCasting; }


