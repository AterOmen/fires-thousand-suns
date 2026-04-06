
#include "UI/Buffs/BuffWidget.h"

// Unreal Engine
#include "Misc/Timespan.h"

// Coosys
#include "UI/Buffs/BuffTooltip.h"

void	UBuffWidget::NativeConstruct() {
	Super::NativeConstruct();
	this->bHasScriptImplementedTick = false;
}

//void	UBuffWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime) {
//	Super::NativeTick(MyGeometry, InDeltaTime);
//}

void	UBuffWidget::LinkBuff(UPARAM(ref) ABuff* Buff) {
	this->_LinkedBuff = Buff;

	// Material
	if (Buff->IconMaterial) {
		if (this->Image) {
			this->Image->SetBrushFromMaterial(Buff->IconMaterial);
		} else {
			UE_LOG(LogTemp, Warning, TEXT("[%s] %s : No Image for Buff %s"), __FUNCTIONW__, *this->GetName(), *Buff->GetName());
		}
	} else {
		UE_LOG(LogTemp, Warning, TEXT("[%s] %s : No Buff->IconMaterial for Buff %s"), __FUNCTIONW__, *this->GetName(), *Buff->GetName());
	}

	// Tooltip
	if (this->_TooltipClass) {
		if (auto newTooltip = CreateWidget<UBuffTooltip>(this, this->_TooltipClass)) {
			newTooltip->Init(Buff);
			this->SetToolTip(newTooltip);
			UE_LOG(LogTemp, Log, TEXT("[%s] Created BuffTooltip for Buff %s"), __FUNCTIONW__, *Buff->GetClass()->GetName());
		} else {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to create BuffTooltip for Buff %s"), __FUNCTIONW__, *Buff->GetClass()->GetName());
		}
	} else {
		this->SetToolTipText(FText::FromString(Buff->TooltipText));
	}

}

void	UBuffWidget::OnBuffExpired(ABuff* Buff) {
	// buff has already been linked so we dont really need the `Buff` parameter, it's only here to match the delegate parameters `FBuffExpired`
	this->_LinkedBuff = nullptr;
	this->RemoveFromParent();
}

ABuff* UBuffWidget::GetLinkedBuff() const { return this->_LinkedBuff; }

//////////////////////////////////////

void	UBuffWidgetValueDuration::NativeConstruct() {
	Super::NativeConstruct();
	this->bHasScriptImplementedTick = true;
}

void	UBuffWidgetValueDuration::NativeTick(const FGeometry& MyGeometry, float InDeltaTime) {
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (this->_LinkedBuff) {
		// TODO: setTextDisplayStringEnabled() + setTextDurationEnabled()

		auto displayString = this->_LinkedBuff->GetDisplayString();
		if (displayString.IsEmpty()) {
			//this->Text->SetText(FText::FromString(TEXT("")));
			this->CanvasDisplayText->SetVisibility(ESlateVisibility::Collapsed);
		}
		else {
			this->Text->SetText(FText::FromString(displayString));
			this->CanvasDisplayText->SetVisibility(ESlateVisibility::HitTestInvisible);
		}

		auto lifespan = this->_LinkedBuff->GetLifeSpan();
		if (lifespan <= 0.0f) {
			this->TextDuration->SetText(FText::FromString(TEXT("Inf"))); // infinite duration
			this->CanvasDuration->SetVisibility(ESlateVisibility::Collapsed);
		} else {
			FTimespan time(0, 0, lifespan + 1); // +1 to avoid flooring displaying 00:00
			FString timestring(time.ToString(TEXT("%m:%s")));
			timestring.RemoveAt(0, 2);
			this->TextDuration->SetText(FText::FromString(timestring));
			this->CanvasDuration->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
	}
}
