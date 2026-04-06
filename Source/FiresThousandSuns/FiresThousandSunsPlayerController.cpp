#include "FiresThousandSunsPlayerController.h"

// Unreal Engine
#include "GameFramework/Pawn.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"

// FTS
#include "FuncLib.h"
#include "FiresThousandSunsCharacter.h"

#include "GenericPlatform/GenericPlatformMath.h"

AFiresThousandSunsPlayerController::AFiresThousandSunsPlayerController() {
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	CachedDestination = FVector::ZeroVector;
	FollowTime = 0.f;
}

void AFiresThousandSunsPlayerController::BeginPlay() {
	// Call the base class  
	Super::BeginPlay();

	//Add Input Mapping Context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}

	auto ControlledPawn = GetPawn();
	if (ControlledPawn) {
		this->_NavSys = UNavigationSystemV1::GetCurrent(ControlledPawn->GetWorld());
		if (!this->_NavSys) {
			UE_LOG(LogTemp, Error, TEXT("[%s] : Could not get NavSys. This should not happen."), __FUNCTIONW__);
		}
	}

}

void	AFiresThousandSunsPlayerController::IncrementBlockInputCounter() {
	this->_BlockInputCounter++;
	if (this->_BlockInputCounter > 0) {
		this->bBlockInput = true;
		this->StopMovement(); // ie stop all current movements and inertia
	}
}

void	AFiresThousandSunsPlayerController::DecrementBlockInputCounter() {
	this->_BlockInputCounter--;
	if (this->_BlockInputCounter == 0) {
		this->bBlockInput = false;
	} else if (this->_BlockInputCounter < 0) {
		UE_LOG(LogTemp, Error, TEXT("[%s] : %d < 0. This should not happen."), __FUNCTIONW__, this->_BlockInputCounter);
	}
}

void	AFiresThousandSunsPlayerController::LinkAbilityManagerToMovements(class UAbilityManager* AbilityManager) {
	UE_LOG(LogTemp, Log, TEXT("[%s] : Link AbilityManager to Movements"), __FUNCTIONW__);
	if (!AbilityManager) {
		UE_LOG(LogTemp, Error, TEXT("[%s] : AbilityManager is nullptr. This should not happen."), *FString(__FUNCTIONW__));
		return;
	}
	// bind events to inc/dec block input counter
	this->_AbilityManager = AbilityManager;
	AbilityManager->OnStartCasting.AddDynamic(this, &AFiresThousandSunsPlayerController::IncrementBlockInputCounter);
	AbilityManager->OnStopCasting.AddDynamic(this, &AFiresThousandSunsPlayerController::DecrementBlockInputCounter);
}

void	AFiresThousandSunsPlayerController::UnlinkAbilityManagerFromMovements() {
	UE_LOG(LogTemp, Log, TEXT("[%s] : Unlink AbilityManager to Movements"), __FUNCTIONW__);
	// unbind events to inc/dec block input counter
	if (this->_AbilityManager) {
		this->_AbilityManager->OnStartCasting.RemoveDynamic(this, &AFiresThousandSunsPlayerController::IncrementBlockInputCounter);
		this->_AbilityManager->OnStopCasting.RemoveDynamic(this, &AFiresThousandSunsPlayerController::DecrementBlockInputCounter);
		this->_AbilityManager = nullptr;
	}
}

////////////////////////// protected ////////////////////

void AFiresThousandSunsPlayerController::SetupInputComponent() {
	// set up gameplay key bindings
	Super::SetupInputComponent();

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent))	{
		// Setup mouse input events (LMB)
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Started, this, &AFiresThousandSunsPlayerController::OnInputStarted);
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Triggered, this, &AFiresThousandSunsPlayerController::OnSetDestinationTriggered);
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Completed, this, &AFiresThousandSunsPlayerController::OnSetDestinationReleased);
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Canceled, this, &AFiresThousandSunsPlayerController::OnSetDestinationReleased);

		// Setup touch input events (LMB)
		EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Started, this, &AFiresThousandSunsPlayerController::OnInputStarted);
		EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Triggered, this, &AFiresThousandSunsPlayerController::OnTouchTriggered);
		EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Completed, this, &AFiresThousandSunsPlayerController::OnTouchReleased);
		EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Canceled, this, &AFiresThousandSunsPlayerController::OnTouchReleased);

		// Setup stop input events (RMB)
		EnhancedInputComponent->BindAction(StopCharacterAction, ETriggerEvent::Started, this, &AFiresThousandSunsPlayerController::IncrementBlockInputCounter);
		EnhancedInputComponent->BindAction(StopCharacterAction, ETriggerEvent::Completed, this, &AFiresThousandSunsPlayerController::DecrementBlockInputCounter);
	}
}

void AFiresThousandSunsPlayerController::OnInputStarted() {
	StopMovement(); // why ?
}

void AFiresThousandSunsPlayerController::OnSetDestinationTriggered() {
	if (this->bBlockInput) { return; }

	// We flag that the input is being pressed
	FollowTime += GetWorld()->GetDeltaSeconds();
	
	// We look for the location in the world where the player has pressed the input
	FHitResult Hit;
	bool bHitSuccessful = false;
	if (bIsTouch) {
		//bHitSuccessful = GetHitResultUnderFinger(ETouchIndex::Touch1, this->ClickCollisionChannel, true, Hit);
		bHitSuccessful = GetHitResultUnderFingerByChannel(ETouchIndex::Touch1,	UEngineTypes::ConvertToTraceType(this->ClickCollisionChannel), true, Hit);
	} else {
		//bHitSuccessful = GetHitResultUnderCursor(this->ClickCollisionChannel, true, Hit);
		bHitSuccessful = GetHitResultUnderCursorByChannel(						UEngineTypes::ConvertToTraceType(this->ClickCollisionChannel), true, Hit);
	}

	// If we hit a surface, cache the location
	if (bHitSuccessful)	{
		/*
		DKEY(this, Hit.GetActor()->GetName());
		auto parent = Hit.Component.Get()->GetAttachParent();
		if (parent) { DKEY(this + 1, parent->GetName()); }
		DKEY(this+2, Hit.BoneName.ToString());
		DKEY(this+3, FString::FromInt(this->ClickCollisionChannel.GetIntValue()));
		*/
		CachedDestination = Hit.Location;
	}
	
	// Move towards mouse pointer or touch
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn != nullptr) {
		if (this->_NavSys) {
			// put the location back in the nav system
			FNavLocation result = UFuncLib::FindClosestNavSysPoint(this->_NavSys, Hit.Location, ControlledPawn->GetNavAgentLocation(), 10.0);
			CachedDestination = result.Location;
		}

		FVector	distance = CachedDestination - ControlledPawn->GetActorLocation();
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("dist: %f"), distance.Length()));
		if (distance.Length() >= this->_MinimumDistanceToMove) {
			FVector WorldDirection = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
			ControlledPawn->AddMovementInput(WorldDirection, 1.0, false);
		}
	}
}

void AFiresThousandSunsPlayerController::OnSetDestinationReleased() {
	if (this->bBlockInput) { return; }

	// If it was a short press
	//if (FollowTime <= ShortPressThreshold)
	//{
		// We move there and spawn some particles
		UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, CachedDestination);
	//}

	FollowTime = 0.f;
}

void AFiresThousandSunsPlayerController::OnTouchTriggered() {
	bIsTouch = true;
	OnSetDestinationTriggered();
}

void AFiresThousandSunsPlayerController::OnTouchReleased() {
	bIsTouch = false;
	OnSetDestinationReleased();
}
