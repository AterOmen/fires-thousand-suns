#include "UI/Buffs/BuffTooltip.h"

void	UBuffTooltip::Init(UPARAM(ref) const ABuff* Buff) {
	if (!Buff || !Buff->IsValidLowLevel()) {
		UE_LOG(LogTemp, Error, TEXT("[%s] : Invalid Buff"), __FUNCTIONW__);
		return;
	}
	this->Description->SetText(FText::FromString(Buff->TooltipText));
}
