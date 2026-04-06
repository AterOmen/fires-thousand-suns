
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySlotManager.h"
#include "Components/CanvasPanel.h"

#include "AbilityBar.generated.h"

UCLASS(Blueprintable)
class COOSYS_API UAbilityBar : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void	LoadAbilityManager(UAbilityManager* Manager);

	UFUNCTION(BlueprintCallable)
	virtual void	ManagerOnClick(UAbilitySlot* InSlot);
	UFUNCTION(BlueprintCallable)
	virtual void	PickerOnClick(UAbilitySlot* InSlot);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UAbilitySlotManager* UI_Manager;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UAbilitySlotManager* UI_Picker;

	UFUNCTION(BlueprintCallable)
	void	SetSize(int32 Size);
	UFUNCTION(BlueprintCallable)
	int32	GetSize() const;

protected:
	virtual void NativeConstruct() override;

	int32			_size = 5;
	UAbilitySlot*	_LastSlotClicked = nullptr;

	UPROPERTY(BlueprintReadWrite)
	UAbilityManager*	AbilityManager = nullptr;
};
