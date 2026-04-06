
#include "FlaskBar.h"

void	UFlaskBar::NativeConstruct() {
	Super::NativeConstruct();
}

void	UFlaskBar::ManagerOnClick(UAbilitySlot* InSlot) {
	this->_LastSlotClicked = InSlot;
	this->UI_Picker->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void	UFlaskBar::PickerOnClick(UAbilitySlot* InSlot) {

	UAbility* Flask = nullptr;
	UAbility* Ability = InSlot->GetLinkedAbility();
	if (Ability) {
		Flask = NewObject<UAbility>(this, Ability->GetClass(), MakeUniqueObjectName(this, Ability->GetClass())); // GEN_UNAME(this));
		if (!Flask) {
			UE_LOG(LogTemp, Error, TEXT("[%s] : NewObject<UAbility> failed for %s"), __FUNCTIONW__, *Ability->GetName());
		}
	}

	this->_LastSlotClicked->LinkAbility(Flask); // still link to clear the slot if Flask is null, being intended or not.
	this->UI_Picker->SetVisibility(ESlateVisibility::Hidden);
}
