#include "UI/Abilities/AbilitySlotManager.h"
#include "UI/Abilities/AbilitySlot.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/PanelSlot.h"

void	UAbilitySlotManager::NativeConstruct() {
	Super::NativeConstruct();
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString("UAbilitySlotManager::NativeConstruct()"));
}

void	UAbilitySlotManager::NativeOnInitialized() {
	Super::NativeOnInitialized();
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString("UAbilitySlotManager::NativeOnInitialized()"));
}

void	UAbilitySlotManager::NativeTick(const FGeometry& MyGeometry, float InDeltaTime) {
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void	UAbilitySlotManager::SetSlotClass(TSubclassOf<UAbilitySlot> Class) {
	this->_SlotClass = Class;
}

void	UAbilitySlotManager::LinkAbilityManager(UAbilityManager* InManager, int32 Size) {
	this->_Manager = InManager;
	int32 amount = Size == -1 ? this->_Manager->GetAbilityAmount() : Size;
	this->_Slots.Empty();
	this->ClearContainer();
	this->_Slots.SetNum(amount);
	
	for (int32 index = 0; index < amount; index++) {
		if (!this->_Slots[index]) {
			this->_Slots[index] = this->CreateNewSlot();
			this->AddSlot(this->_Slots[index]);
		}
		if (this->_Slots[index]) {
			this->_Slots[index]->LinkAbility(this->_Manager->GetAbility(index)); // FIX : this will set the ability of the picker the same as the main bar, showing CD on both bars
		}
	}
}

void	UAbilitySlotManager::LinkSlotsWithInputActions(UInputMappingContext* InputMappingContext, TArray<UInputAction*> InputActionArray) {
	if (!InputMappingContext) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] InputMappingContext is null."), __FUNCTIONW__);
		return;
	}

	int32 count = std::min(this->ContainerPanel->GetChildrenCount(), InputActionArray.Num());
	for (int32 i = 0; i < count; i++) {
		UAbilitySlot* ChildSlot = Cast<UAbilitySlot>(this->ContainerPanel->GetChildAt(i));
		if (ChildSlot) {
			ChildSlot->LinkInputAction(InputMappingContext, InputActionArray[i]);
		} else {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to cast child widget to UAbilitySlot at index %d."), __FUNCTIONW__, i);
		}
	}
}

void	UAbilitySlotManager::ClearContainer() const {
	if (!this->ContainerPanel) {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString("IAbilitySlotManager::ClearContainer() ContainerPanel is nullptr"));
	} else {
		this->ContainerPanel->ClearChildren();
	}
}

UAbilitySlot* UAbilitySlotManager::CreateNewSlot() {
	if (!this->_SlotClass.Get()) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] _SlotClass is nullptr."), __FUNCTIONW__);
		return nullptr;
	}
	UAbilitySlot* slot = CreateWidget<UAbilitySlot>(this, this->_SlotClass);
	if (!slot) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] CreateWidget<UAbilitySlot> failed."), __FUNCTIONW__);
	}
	return slot;
}

UPanelSlot*	UAbilitySlotManager::AddSlot(UAbilitySlot* NewSlot) {
	if (!NewSlot) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] NewSlot is nullptr."), __FUNCTIONW__);
		return nullptr;
	}
	NewSlot->SetDesiredSizeInViewport(FVector2D(100.0f, 100.0f));
	const auto panelSlot = this->ContainerPanel->AddChild(NewSlot);
	if (!panelSlot) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] AddChild failed for NewSlot."), __FUNCTIONW__);
		return nullptr;
	}
	return panelSlot;
}

void	UAbilitySlotManager::SetLayout(const TArray<TSubclassOf<UAbility>>& Layout, bool UsingCopys) {
	int32 count = std::min(Layout.Num(), this->ContainerPanel->GetChildrenCount());

	for (int32 i = 0; i < count; i++) {
		UWidget* w = this->ContainerPanel->GetChildAt(i);
		if (!w) {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to get child widget at index %d."), __FUNCTIONW__, i);
			continue;
		}
		UAbilitySlot* slot = Cast<UAbilitySlot>(w);
		if (!slot) {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to cast child widget to UAbilitySlot at index %d."), __FUNCTIONW__, i);
			continue;
		}

		UAbility* Linked = this->_Manager->GetAbilityByClass(Layout[i]);
		if (UsingCopys && Linked) {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Using copy of ability %s."), __FUNCTIONW__, *Layout[i]->GetName());
			Linked = NewObject<UAbility>(this, Linked->GetClass(), MakeUniqueObjectName(this, Linked->GetClass())); // CHECK : if it works with the linked->class istread of 'this'
			if (!Linked) {
				UE_LOG(LogTemp, Warning, TEXT("[%s] NewObject<UAbility> failed for class %s."), __FUNCTIONW__, *Layout[i]->GetName());
				// could set Linked to an 'error' ability here, eg logos: [X] [!] [?]
			}
		}
		slot->LinkAbility(Linked); // can link nullptr for empty slots

	}
}

TArray<TSubclassOf<UAbility>>	UAbilitySlotManager::GetLayout() const {
	TArray<TSubclassOf<UAbility>> Layout;
	int32 count = this->ContainerPanel->GetChildrenCount();
	Layout.SetNum(count);

	for (int32 i = 0; i < count; i++) {
		UWidget* w = this->ContainerPanel->GetChildAt(i);
		if (!w) {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to get child widget at index %d."), __FUNCTIONW__, i);
			continue;
		}
		UAbilitySlot* slot = Cast<UAbilitySlot>(w);
		if (!slot) {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to cast child widget to UAbilitySlot at index %d."), __FUNCTIONW__, i);
			continue;
		}
		UAbility* Ability = slot->GetLinkedAbility();
		Layout[i] = Ability ? Ability->GetClass() : nullptr;
	}

	return Layout;
}

bool	UAbilitySlotManager::TryUseAbilityAt(int32 Index, FEffectParameters Parameters) {
	UAbilitySlot* slot = Cast<UAbilitySlot>(this->ContainerPanel->GetChildAt(Index));
	if (!slot) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to get or cast slot at index %d."), __FUNCTIONW__, Index);
		return false;
	}

	UAbility* Ability = slot->GetLinkedAbility();
	if (Ability) {
		//Parameters.World = this->GetWorld();
		Parameters.World = Parameters.ActorInstigator ? Parameters.ActorInstigator->GetWorld() : this->GetWorld();
		if (!Parameters.World) {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Parameters.World is nullptr."), __FUNCTIONW__);
		}
		return Ability->TryActivate(Parameters);
	}
	return false;
}

UAbilityManager*	UAbilitySlotManager::GetLinkedAbilityManager() const { return this->_Manager; }

UAbilitySlot*		UAbilitySlotManager::GetAbilitySlotAt(int32 Index) const {
	if (Index < 0 || Index >= this->ContainerPanel->GetChildrenCount())	{
		return nullptr;
	}
	return Cast<UAbilitySlot>(this->ContainerPanel->GetChildAt(Index));
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////   UAbilitySlotManagerHBox   ///////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

void	UAbilitySlotManagerHBox::NativeConstruct() {
	Super::NativeConstruct();
	//this->ContainerPanel = this->ContainerHBox;
}

void	UAbilitySlotManagerHBox::NativeOnInitialized() {
	Super::NativeOnInitialized();
}

void	UAbilitySlotManagerHBox::NativeTick(const FGeometry& MyGeometry, float InDeltaTime) {
	Super::NativeTick(MyGeometry, InDeltaTime);
}

UPanelSlot* UAbilitySlotManagerHBox::AddSlot(UAbilitySlot* NewSlot) {
	UHorizontalBoxSlot* slot = Cast<UHorizontalBoxSlot>(Super::AddSlot(NewSlot));
	if (!slot) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to cast NewSlot to UHorizontalBoxSlot."), __FUNCTIONW__);
		return nullptr;
	}
	slot->SetSize(ESlateSizeRule::Type::Automatic);
	slot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Left);
	slot->SetVerticalAlignment(EVerticalAlignment::VAlign_Top);
	return slot;
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////   TESTS IAbilitySlotManager ///////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
#ifdef TESTS_IABILITYMANAGER
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Engine/Texture2D.h"
#include "Blueprint/WidgetTree.h"
#include "GroundTruthData.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Styling/SlateBrush.h"
#ifdef CreateWidget_POSSIBLE_OVERLOADS
static void f() {
	UUserWidget* UUserWidget::CreateWidgetInstance(	UWorld&,				TSubclassOf<UUserWidget>, FName);
	UUserWidget *UUserWidget::CreateWidgetInstance(	UGameInstance &,		TSubclassOf<UUserWidget>, FName);
	UUserWidget *UUserWidget::CreateWidgetInstance(	APlayerController &,	TSubclassOf<UUserWidget>, FName);
	UUserWidget *UUserWidget::CreateWidgetInstance(	UWidgetTree &,			TSubclassOf<UUserWidget>, FName);
	UUserWidget *UUserWidget::CreateWidgetInstance(	UWidget &,				TSubclassOf<UUserWidget>, FName);
}
#endif
/*
	/Game = /Content
	Object soft path:	/Game/LevelPrototyping/Textures/Default.Default
	Object path:		/Game/LevelPrototyping/Textures/Default.Default
	Object system path:	$ProjectDir/Content/LevelPrototyping/Textures/Default.uasset
*/
void	IAbilitySlotManager::TEST_ReplaceRoot() {
	const FString tempIconPath = "/Game/LevelPrototyping/Textures/FireShield_01_50x50.FireShield_01_50x50";
	UTexture2D* tempTexture = LoadObject<UTexture2D>(this->GetWorld(), *tempIconPath);
	if (!UFuncLib::CheckObject(tempTexture, "LoadObject<UTexture2D> failed")) {
		return;
	}
	UCanvasPanel* MyCanvas = this->WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass());
	if (!UFuncLib::CheckObject(MyCanvas, "WidgetTree->ConstructWidget<UCanvasPanel> failed")) {
		return;
	}
	this->WidgetTree->RootWidget = MyCanvas;
	Super::RebuildWidget();
	auto tmpImage = WidgetTree->ConstructWidget<UImage>();
	if (!UFuncLib::CheckObject(MyCanvas, "WidgetTree->ConstructWidget<UImage> failed")) {
		return;
	}
	tmpImage->SetBrush(UWidgetBlueprintLibrary::MakeBrushFromTexture(tempTexture));
	//tmpImage->SetBrushSize(FVector2D(16.0f,16.0f));
	UFuncLib::CheckObject(MyCanvas->AddChild(tmpImage), "MyCanvas->AddChild(tmpImage) no slot");
	const auto tempSlot = Cast<UCanvasPanelSlot>(tmpImage->Slot);
	UFuncLib::CheckObject(tempSlot, "Cast<UCanvasPanelSlot>(tmpImage->Slot) failed");
	if (tempSlot)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString("SetAnchors"));
		//tempSlot->SetSize(FVector2D(0.0f, 1.0f));
		tempSlot->SetOffsets(FMargin(0, 0));
		tempSlot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
	}

	return;
}

void IAbilitySlotManager::DebugRoot() {
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::Printf(TEXT("GetRootWidget() : %p"), this->GetRootWidget()));
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::Printf(TEXT("WidgetTree      : %p"), this->WidgetTree));
	TArray<UWidget*>	arr;
	this->WidgetTree->GetChildWidgets(this, arr);
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::Printf(TEXT("this->GetChildWidgets() Num() : %d"), arr.Num()));
}
#endif // TESTS_IABILITYMANAGER