#pragma once

// Unreal Engine
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"
#include "CommonTextBlock.h"
#include "InputMappingContext.h"
#include "InputAction.h"

// Coosys
#include "Abilitys/Ability.h"
#include "UI/Abilities/AbilityTooltip.h"


#include "AbilitySlot.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAbilitySlotClicked, class UAbilitySlot*, AbilitySlot);


// Warning : This is not an Unreal Panel slot !
UCLASS(Blueprintable)
class COOSYS_API UAbilitySlot : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(Category = "AbilitySlot", BlueprintCallable)
	void	UpdateWidget();
	UFUNCTION(Category = "AbilitySlot", BlueprintCallable)
	void	LinkAbility(UAbility* Ability);
	UFUNCTION(Category = "AbilitySlot", BlueprintCallable)
	void	UnLinkAbility();
	UFUNCTION(Category = "AbilitySlot", BlueprintCallable)
	bool	LinkInputAction(UPARAM(ref) UInputMappingContext* InputMappingContext, UPARAM(ref) UInputAction* InputAction);
	UFUNCTION(Category = "AbilitySlot", BlueprintCallable)
	void	UnLinkInputAction();

	UFUNCTION(Category = "AbilitySlot", BlueprintCallable)
	UAbility* GetLinkedAbility() const;
	UFUNCTION(Category = "AbilitySlot", BlueprintCallable)
	void	OnSlotClicked();

	UPROPERTY(Category = "AbilitySlot", BlueprintReadWrite, meta = (BindWidget))
	UButton* Button;
	UPROPERTY(Category = "AbilitySlot", BlueprintReadWrite, meta = (BindWidget))
	UProgressBar* CooldownBar;
	UPROPERTY(Category = "AbilitySlot", BlueprintReadWrite, meta = (BindWidget))
	UCommonTextBlock* UseCountText;
	UPROPERTY(Category = "AbilitySlot", BlueprintReadWrite, meta = (BindWidget))
	UCommonTextBlock* KeyBindText;
	UPROPERTY(Category = "AbilitySlot", BlueprintReadWrite, meta = (BindWidget))
	UImage* Image;

	UPROPERTY(Category = "AbilitySlot", BlueprintAssignable)
	FAbilitySlotClicked AbilitySlotClicked;
protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(Category = "AbilitySlot", BlueprintReadWrite)
	UAbility* _Ability = nullptr;
	UPROPERTY(Category = "AbilitySlot", BlueprintReadWrite, EditAnywhere)
	TSubclassOf<UAbilityTooltip> _TooltipClass = nullptr;
	UPROPERTY(Category = "AbilitySlot", BlueprintReadWrite)
	UInputAction* _InputAction = nullptr;

	FNumberFormattingOptions _FormatOptions;
};
