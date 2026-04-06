#include "DebugWidget.h"
#include "../FuncLib.h"

void	UDebugLine::NativeConstruct() {
	Super::NativeConstruct();
}
void	UDebugLine::NativeOnInitialized() {
	Super::NativeOnInitialized();
}
void	UDebugLine::SetMessage(FString Message) {
	this->MultiLineTextBox->SetText(FText::FromString(Message));
}
///////////////////////////////

void	UDebugWidget::NativeConstruct() {
	Super::NativeConstruct();
}
void	UDebugWidget::NativeOnInitialized() {
	Super::NativeOnInitialized();
}

void	UDebugWidget::AddMessage(FString Message) {
	if (!this->LineWidgetClass) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] LineWidgetClass is not set!"), __FUNCTIONW__);
		return;
	}

	UDebugLine* Line = CreateWidget<UDebugLine>(this, this->LineWidgetClass);
	if (UFuncLib::CheckObject(Line, FUNC_APPEND(" Line creation failed"))) {
		Line->SetMessage(Message);
		UVerticalBoxSlot* slot = Cast<UVerticalBoxSlot>(this->ContainerPanel->AddChild(Line));
		if (UFuncLib::CheckObject(slot, FUNC_APPEND(" Couldn't get HBox slot"))) {
			//slot->SetVerticalAlignment(EVerticalAlignment::VAlign_Top);
			slot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Fill);
			slot->SetSize(ESlateSizeRule::Type::Automatic);
			slot->SetPadding(FMargin(0, 0, 0, 3));
		}
	}
}

FString	UDebugWidget::GetAllContent() {
	FString Content;
	auto childrens = this->ContainerPanel->GetAllChildren();
	for (auto line : childrens) {
		UDebugLine* debugLine = Cast<UDebugLine>(line);
		if (debugLine) {
			Content.Append(debugLine->MultiLineTextBox->GetText().ToString());
			Content.Append("\n");
		}
	}
	return Content;
}
