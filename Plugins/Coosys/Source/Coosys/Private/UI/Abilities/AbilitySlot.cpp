#include "UI/Abilities/AbilitySlot.h"

void UAbilitySlot::NativeConstruct() {
	Super::NativeConstruct();
	this->bHasScriptImplementedTick = true;
	this->_FormatOptions.MaximumFractionalDigits = 0;
	this->UseCountText->SetVisibility(ESlateVisibility::Hidden);
	this->KeyBindText->SetVisibility(ESlateVisibility::Hidden);

	FScriptDelegate script;
	script.BindUFunction(this, "OnSlotClicked");
	this->Button->OnClicked.Add(script);
}

void UAbilitySlot::NativeTick(const FGeometry& MyGeometry, float InDeltaTime) {
	Super::NativeTick(MyGeometry, InDeltaTime);
	this->UpdateWidget();
}

void UAbilitySlot::UpdateWidget() {
	if (this->_Ability) {
		if (this->_Ability->Cooldown) {
			this->CooldownBar->SetPercent(this->_Ability->Cooldown->RemainingRelative());
			this->UseCountText->SetText(FText::AsNumber(this->_Ability->Cooldown->GetAvailableUses(), &this->_FormatOptions));
		} else {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Ability %s : Cooldown is nullptr"), __FUNCTIONW__, *this->_Ability->GetName());
		}
	}
}

void UAbilitySlot::LinkAbility(UAbility* Ability) {
	this->_Ability = Ability;

	if (!this->_Ability) {
		// Ability is nullptr, it is used as a slot reset.
		this->UnLinkAbility();
	} else {
		if (this->_Ability->IconMaterial) {
			if (this->Image) {
				this->Image->SetBrushFromMaterial(this->_Ability->IconMaterial);
				this->Image->SetColorAndOpacity(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));
			}
		} else {
			// FIX: should not happen
			auto defaultIconPath = TEXT("/Engine/EngineMaterials/WorldGridMaterial.WorldGridMaterial");
			UE_LOG(LogTemp, Error, TEXT("[%s] Ability %s : IconMaterial is nullptr. Loading default : "), __FUNCTIONW__, *Ability->GetClass()->GetName(), defaultIconPath);
			ConstructorHelpers::FObjectFinder<UMaterial> DefaultMaterial(defaultIconPath);
			if (DefaultMaterial.Succeeded()) {
				this->Image->SetBrushFromMaterial(DefaultMaterial.Object);
			}
		}
		this->UseCountText->SetVisibility(
			(this->_Ability->Cooldown->GetMaxUses() > 1) ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);

		if (this->_TooltipClass) {
			if (auto newTooltip = CreateWidget<UAbilityTooltip>(this, this->_TooltipClass)) {
				newTooltip->Init(this->_Ability);
				this->SetToolTip(newTooltip);
				UE_LOG(LogTemp, Log, TEXT("[%s] Created UAbilityTooltip for Ability %s"), __FUNCTIONW__, *this->_Ability->GetClass()->GetName());
			} else {
				UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to create UAbilityTooltip for Ability %s"), __FUNCTIONW__, *this->_Ability->GetClass()->GetName());
			}
		} else {
			this->SetToolTipText(FText::FromString(this->_Ability->TooltipName));
		}
	}

	this->UpdateWidget();
}

void UAbilitySlot::UnLinkAbility() {
	this->_Ability = nullptr;
	this->CooldownBar->SetPercent(0.0f);
	this->Image->SetBrushFromMaterial(nullptr);
	this->Image->SetColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.0f));
	this->UseCountText->SetVisibility(ESlateVisibility::Hidden);
	this->SetToolTipText(FText());
}

bool UAbilitySlot::LinkInputAction(UPARAM(ref) UInputMappingContext* InputMappingContext, UPARAM(ref) UInputAction* InputAction) {
	if (!InputMappingContext) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] InputMappingContext is nullptr"), __FUNCTIONW__);
		return false;
	}
	this->_InputAction = InputAction;

	bool bFoundBinding = false;
	if (this->_InputAction) {
		TArray<FEnhancedActionKeyMapping> mapping = InputMappingContext->GetMappings();
		for (auto element : mapping) {
			if (element.Action == InputAction) {
				this->KeyBindText->SetText(element.Key.GetDisplayName());
				this->KeyBindText->SetVisibility(ESlateVisibility::HitTestInvisible);
				bFoundBinding = true;
				break;
			}
		}
	}
	if (!this->_InputAction) {
		this->UnLinkInputAction();
	}
	return bFoundBinding;
}

void UAbilitySlot::UnLinkInputAction() {
	this->_InputAction = nullptr;
	this->KeyBindText->SetVisibility(ESlateVisibility::Hidden);
}

void UAbilitySlot::OnSlotClicked() {
	this->AbilitySlotClicked.Broadcast(this);
}

UAbility* UAbilitySlot::GetLinkedAbility() const { return this->_Ability; }
