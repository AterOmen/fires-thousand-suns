#pragma once

// Unreal Engine
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"

// Coosys
#include "Abilitys/Ability.h"

#include "AbilityTooltip.generated.h"


UCLASS(Blueprintable)
class COOSYS_API UAbilityTooltip : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(Category = "Ability Tooltip", BlueprintCallable)
	void	Init(UPARAM(ref) const UAbility* Ability);

	UPROPERTY(Category = "Ability Tooltip", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UImage* Icon;
	UPROPERTY(Category = "Ability Tooltip", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UTextBlock* AbilityName;
	UPROPERTY(Category = "Ability Tooltip", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UTextBlock* Cooldown;
	UPROPERTY(Category = "Ability Tooltip", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UTextBlock* CastTime;
	UPROPERTY(Category = "Ability Tooltip", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UTextBlock* Description;
	UPROPERTY(Category = "Ability Tooltip", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UTextBlock* Modifiers;

};
