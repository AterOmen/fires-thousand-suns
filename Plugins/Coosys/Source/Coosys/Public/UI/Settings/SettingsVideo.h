#pragma once

// Unreal Engine
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Slider.h"
#include "Components/EditableTextBox.h"
#include "CommonTextBlock.h"
#include "Components/CheckBox.h"

#include "SettingsVideo.generated.h"

UCLASS(Blueprintable)
class COOSYS_API USettingsVideo : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(Category = "SettingsVideo", BlueprintCallable)
	void	Init();
	UFUNCTION(Category = "SettingsVideo", BlueprintCallable)
	void	OnTextChanged(const FText& Text);
	UFUNCTION(Category = "SettingsVideo", BlueprintCallable)
	void	OnTextCommitted(const FText& Text, ETextCommit::Type CommitMethod);


	UFUNCTION(Category = "SettingsVideo", BlueprintCallable)
	void	SetDefaultMaxFramerate();
	UFUNCTION(Category = "SettingsVideo", BlueprintCallable)
	void	SetMaxFramerate(int32 Framerate);
	UFUNCTION(Category = "SettingsVideo", BlueprintCallable)
	int32	GetMaxFramerate() const;

	UPROPERTY(Category = "SettingsVideo", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UCommonTextBlock* GPUName;
	UPROPERTY(Category = "SettingsVideo", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UEditableTextBox* TextFramerate;
	UPROPERTY(Category = "SettingsVideo", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UCheckBox*		CheckboxFPS;

	UFUNCTION(Category = "SettingsVideo", BlueprintCallable)
	void	PrintMonitorInfo() const;
protected:
	virtual void NativeConstruct() override;
private:
};
