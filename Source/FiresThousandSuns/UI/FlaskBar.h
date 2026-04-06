
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/Abilities/AbilityBar.h"
#include "UI/Abilities/AbilitySlotManager.h"
#include "Components/CanvasPanel.h"

#include "FlaskBar.generated.h"

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API UFlaskBar : public UAbilityBar
{
	GENERATED_BODY()
public:
	virtual void	ManagerOnClick(UAbilitySlot* InSlot) override;
	virtual void	PickerOnClick(UAbilitySlot* InSlot) override;

protected:
	virtual void NativeConstruct() override;
};
