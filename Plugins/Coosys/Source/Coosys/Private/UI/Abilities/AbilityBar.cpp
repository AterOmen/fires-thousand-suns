#include "UI/Abilities/AbilityBar.h"

void	UAbilityBar::NativeConstruct() {
	Super::NativeConstruct();
}

void	UAbilityBar::LoadAbilityManager(UAbilityManager* Manager) {
	if (!Manager) {
		UE_LOG(LogTemp, Error, TEXT("[%s] : Manager is nullptr"), __FUNCTIONW__);
		return;
	}
	this->UI_Manager->LinkAbilityManager(Manager, this->_size);
	this->UI_Picker->LinkAbilityManager(Manager);

	int32 count = 0;
	// slots bindings
	TArray<UWidget*> Children = this->UI_Manager->ContainerPanel->GetAllChildren();
	for (auto child : Children) {
		UAbilitySlot* slot = Cast<UAbilitySlot>(child);
		if (!slot) {
			UE_LOG(LogTemp, Error, TEXT("[%s] : Cast<UAbilitySlot> failed for child[%d] %s"), __FUNCTIONW__, count, *child->GetName());
			continue;
		}

		const UAbility* ability = slot->GetLinkedAbility();
		const FString abilityName = ability ? *ability->GetClass()->GetName() : FString("no-ability");
		UE_LOG(LogTemp, Log, TEXT("[%s] : Slot[%d] %s linked binded to ManagerOnClick"), __FUNCTIONW__, count, *abilityName);

		FScriptDelegate script;
		script.BindUFunction(this, "ManagerOnClick");
		slot->AbilitySlotClicked.Clear();
		slot->AbilitySlotClicked.Add(script);
		count++;
	}

	count = 0;
	// slots bindings for the picker
	TArray<UWidget*> Children2 = this->UI_Picker->ContainerPanel->GetAllChildren();
	for (auto child : Children2) {
		UAbilitySlot* slot = Cast<UAbilitySlot>(child);
		if (!slot) {
			UE_LOG(LogTemp, Error, TEXT("[%s] : Cast<UAbilitySlot> failed for child[%d] %s"), __FUNCTIONW__, count, *child->GetName());
			continue;
		}

		const UAbility* ability = slot->GetLinkedAbility();
		const FString abilityName = ability ? *ability->GetClass()->GetName() : FString("no-ability");
		UE_LOG(LogTemp, Log, TEXT("[%s] : Slot[%d] %s linked binded to PickerOnClick"), __FUNCTIONW__, count, *abilityName);

		FScriptDelegate script;
		script.BindUFunction(this, "PickerOnClick");
		slot->AbilitySlotClicked.Add(script);
		count++;
	}
}

void	UAbilityBar::ManagerOnClick(UAbilitySlot* InSlot) {
	this->_LastSlotClicked = InSlot;
	this->UI_Picker->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void	UAbilityBar::PickerOnClick(UAbilitySlot* InSlot) {
	UAbility* previousAbility = this->_LastSlotClicked->GetLinkedAbility();
	UAbility* newAbility = InSlot->GetLinkedAbility();

	FString previousAbilityName = previousAbility ? *previousAbility->GetClass()->GetName() : FString("no-ability");
	FString newAbilityName = newAbility ? *newAbility->GetClass()->GetName() : FString("no-ability");
	UE_LOG(LogTemp, Log, TEXT("[%s] replacing %s by %s"), __FUNCTIONW__, *previousAbilityName, *newAbilityName);

	this->_LastSlotClicked->LinkAbility(newAbility);
	this->UI_Picker->SetVisibility(ESlateVisibility::Hidden);
}

void	UAbilityBar::SetSize(int32 Size) {
	this->_size = std::max(1, Size);
	// TODO: Update UI
}

int32	UAbilityBar::GetSize() const {
	return this->_size;
}