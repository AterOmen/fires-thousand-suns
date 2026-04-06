#include "UI/Abilities/AbilityTooltip.h"

void	UAbilityTooltip::Init(UPARAM(ref) const UAbility* Ability) {
	if (!Ability || !Ability->IsValidLowLevel()) {
		UE_LOG(LogTemp, Error, TEXT("[%s] : Invalid Ability"), __FUNCTIONW__);
		return;
	}

	if (Ability->IconMaterial->IsValidLowLevel()) {
		UE_LOG(LogTemp, Log, TEXT("[%s] : Ability %s IconMaterial is %s"), __FUNCTIONW__, *Ability->GetClass()->GetName(), *Ability->IconMaterial->GetName());
		this->Icon->SetBrushFromMaterial(Ability->IconMaterial);
	} else {
		UE_LOG(LogTemp, Warning, TEXT("[%s] : Ability %s IconMaterial is not valid"), __FUNCTIONW__, *Ability->GetClass()->GetName());
	}

	auto cooldownText = FString::SanitizeFloat(Ability->Cooldown->GetDuration()) + " sec";
	auto castTime = Ability->CastTime->GetDuration();
	auto castTimeText = castTime == 0.0 ? "Instant" : (FString::SanitizeFloat(castTime) + " sec");

	this->AbilityName->SetText(FText::FromString(Ability->TooltipName));
	this->Cooldown->SetText(FText::FromString(cooldownText));
	this->CastTime->SetText(FText::FromString(castTimeText));
	this->Description->SetText(FText::FromString(Ability->Description));
	this->Modifiers->SetText(FText::FromString(Ability->Modifiers));
}
