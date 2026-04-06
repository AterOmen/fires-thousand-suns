#pragma once

// Unreal Engine
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"

// Coosys
#include "Buffs/Buff.h"

#include "BuffTooltip.generated.h"


UCLASS(Blueprintable)
class COOSYS_API UBuffTooltip : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(Category = "Ability Tooltip", BlueprintCallable)
	void	Init(UPARAM(ref) const ABuff* Buff);

	UPROPERTY(Category = "Ability Tooltip", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UTextBlock* Description;
};
