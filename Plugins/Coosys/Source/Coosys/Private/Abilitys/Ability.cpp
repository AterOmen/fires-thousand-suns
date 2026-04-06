#include "Abilitys/Ability.h"
#include "Kismet/GameplayStatics.h"
#include "Coosys.h"
//#include "../FiresThousandSunsPlayerController.h"
#include "Abilitys/AbilityManager.h"

UGeneratedParameters::UGeneratedParameters() {}

UAbility::UAbility() {
	this->Cooldown = CreateDefaultSubobject<UCooldown>(COOSYS_GEN_UNAME(this));
	this->CastTime = CreateDefaultSubobject<UCooldown>(COOSYS_GEN_UNAME(this));
	this->ActivationFailedSoundCue = LoadObject<USoundCue>(this->GetWorld(), *FString("/Script/Engine.SoundCue'/Game/TopDown/Blueprints/Audio/mixkit-old-camera-shutter-click-1137_Cue.mixkit-old-camera-shutter-click-1137_Cue'"));
}

void	UAbility::PostInitProperties() {
	Super::PostInitProperties();

	if (this->Cooldown) { // TODO: funclib::check
		this->Cooldown->World = this->GetWorld();
	}
	if (this->Cooldown) { // TODO: funclib::check
		this->CastTime->World = this->GetWorld();
	}
}

bool	UAbility::TryActivate(FEffectParameters Parameters) {
	if (this->Cooldown->IsReady() && this->IsActivatable(Parameters)) {
		return (this->bIsInstant ? this->Activate(Parameters) : this->StartCasting(Parameters));
	} else {
		UGameplayStatics::PlaySound2D(this->Cooldown->World, this->ActivationFailedSoundCue);
		return false;
	}
}

bool	UAbility::IsActivatable(FEffectParameters& Parameters) {
	return true;
}

bool	UAbility::StartCasting(FEffectParameters& Parameters) {
	//UE_LOG(LogTemp, Warning, TEXT("[%s] ..."), __FUNCTIONW__); // TMP
	if (this->CastTime->IsReady()) {
		//UE_LOG(LogTemp, Warning, TEXT("[%s] Activating ability %s"), __FUNCTIONW__, *this->GetClass()->GetName()); // TMP
		//UE_LOG(LogTemp, Warning, TEXT("[%s] cast time: %s"), __FUNCTIONW__, *this->CastTime->ToString()); // TMP
		return this->Activate(Parameters);
	} else {
		//UE_LOG(LogTemp, Warning, TEXT("[%s] slow casting ability %s"), __FUNCTIONW__, *this->GetClass()->GetName()); // TMP
		UPlayer* owner = Parameters.ActorInstigator->GetNetOwningPlayer();
		APlayerController* playerCtrl = Cast<APlayerController>(owner->GetPlayerController(0));
		if (!playerCtrl) {
			UE_LOG(LogTemp, Error, TEXT("[%s] failed to get player controller"), __FUNCTIONW__);
			return false;
		}
		if (!this->AbilityManager) {
			UE_LOG(LogTemp, Error, TEXT("[%s] failed to get AbilityManager"), __FUNCTIONW__);
			return false;
		}
		return this->AbilityManager->SetCastedAbility(this, Parameters); // TMP, see below
		//return playerCtrl->GetComponentByClass(UAbilityManager::StaticClass())->SetCastedAbility(this, Parameters); // or an ability is always linked to an AbilityManager, as above
	}
}

bool	UAbility::Activate(FEffectParameters& Parameters) {
	this->Cooldown->Use();
	this->CastTime->Use();
	UGameplayStatics::PlaySound2D(this->Cooldown->World, this->ActivationSuccessSoundCue);
	return true;
}

void	UAbility::SetNewMaterial(UObject* Outer, const FString MatPath) {
	this->IconMaterial = LoadObject<UMaterial>(Outer, *MatPath);
	//this->DebugMaterial();
	//UFuncLib::CheckObject(this->IconMaterial, FString("LoadObject<UMaterial>() failed : ").Append(MatPath));
}

static void MatTextureDebug(const UMaterial* Mat) {
	if (!Mat) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Mat is nullptr"), __FUNCTIONW__);
		return;
	}
	const auto uiMat = Mat->GetDefaultMaterial(EMaterialDomain::MD_RuntimeVirtualTexture);
	if (uiMat) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] %s DefaultMaterial : %s"), __FUNCTIONW__, *Mat->GetName(), *uiMat->GetName());
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("[%s] %s DefaultMaterial is nullptr"), __FUNCTIONW__, *Mat->GetName());
	}
}

void	UAbility::updateModifiersText() {
}

void	UAbility::DebugMaterial() const {
	if (this->IconMaterial) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] %s IconMaterial : %s"), __FUNCTIONW__, *this->GetClass()->GetName(), *this->IconMaterial->GetName());
		MatTextureDebug(this->IconMaterial);
	} else {
		UE_LOG(LogTemp, Warning, TEXT("[%s] IconMaterial is nullptr"), __FUNCTIONW__);
	}
}
