
#include "DebuffLockedMovement.h"
#include "../FuncLib.h"

ADebuffLockedMovement::ADebuffLockedMovement() {
	this->_baseDuration = 1.0;
}

void	ADebuffLockedMovement::ApplyTo(AActor* Target) {
	if (!Target) {
		UE_LOG(LogTemp, Error, TEXT("[%s] Target is null."), __FUNCTIONW__);
		return;
	}

	this->PlayerController = Cast<AFiresThousandSunsPlayerController>(Target->GetInstigatorController());
	if (this->PlayerController) {
		this->PlayerController->IncrementBlockInputCounter();
	} else {
		UE_LOG(LogTemp, Error, TEXT("[%s] PlayerController is null or cast failed."), __FUNCTIONW__);
	}
	UE_LOG(LogTemp, Warning, TEXT("[%s] Target : %s"), __FUNCTIONW__, *Target->GetName());

	// Note: Calling Super:: is required to set the SpanLife, but it will fail to add the buff to the manager.
	// The buff stores the PlayerController, and there is no need for the buff to be in the manager to act on its owner.
	// Also the target (BP_Character) does not have the buff manager...
	Super::ApplyTo(Target);
}

void	ADebuffLockedMovement::Remove() {
	if (this->PlayerController) {
		this->PlayerController->DecrementBlockInputCounter();
	} else {
		UE_LOG(LogTemp, Error, TEXT("[%s] PlayerController is null"), __FUNCTIONW__);
	}
	Super::Remove();
}
