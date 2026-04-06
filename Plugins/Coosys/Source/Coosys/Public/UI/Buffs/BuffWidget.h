
#pragma once

// Unreal Engine
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/CanvasPanel.h"
#include "CommonTextBlock.h"

// Coosys
#include "Buffs/Buff.h"
#include "UI/Buffs/BuffTooltip.h"

#include "BuffWidget.generated.h"

// TODO: probably merge BuffValue in the BuffWidget, delete BuffGuard, inherit BuffDuration : public BuffValue. Adapt BP

UCLASS(Blueprintable)
class COOSYS_API UBuffWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	virtual void	LinkBuff(UPARAM(ref) ABuff* Buff);
	UFUNCTION(BlueprintCallable)
	virtual void	OnBuffExpired(ABuff* Buff);

	UFUNCTION(BlueprintCallable)
	ABuff* GetLinkedBuff() const;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UImage* Image;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UImage*	ImageBorder;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<UBuffTooltip> _TooltipClass = nullptr;

protected:
	virtual void NativeConstruct() override;
	//virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
	ABuff* _LinkedBuff;
private:
};

UCLASS(Blueprintable)
class COOSYS_API UBuffWidgetValueDuration : public UBuffWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UCanvasPanel* CanvasDisplayText;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UCommonTextBlock* Text;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UCanvasPanel* CanvasDuration;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	UCommonTextBlock* TextDuration;
protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
