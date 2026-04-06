#pragma once

// Unreal Engine
#include "CoreMinimal.h"
#include "Templates/SubclassOf.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "NavigationSystem.h"

// FTS
#include "Abilitys/Ability.h"
#include "Abilitys/AbilityManager.h"

#include "FiresThousandSunsPlayerController.generated.h"


UCLASS()
class AFiresThousandSunsPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	AFiresThousandSunsPlayerController();

	/** Time Threshold to know if it was a short press */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	float ShortPressThreshold;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	class UInputAction* SetDestinationClickAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	class UInputAction* SetDestinationTouchAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* StopCharacterAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	TEnumAsByte<ECollisionChannel>	ClickCollisionChannel = ECollisionChannel::ECC_Visibility;

	UFUNCTION(BlueprintCallable, Category = "Input")
	void	IncrementBlockInputCounter();
	UFUNCTION(BlueprintCallable, Category = "Input")
	void	DecrementBlockInputCounter();
	UFUNCTION(BlueprintCallable, Category = "Input")
	void	LinkAbilityManagerToMovements(UAbilityManager* AbilityManager);
	UFUNCTION(BlueprintCallable, Category = "Input")
	void	UnlinkAbilityManagerFromMovements();

protected:
	/** True if the controlled character should navigate to the mouse cursor. */
	uint32				bMoveToMouseCursor : 1;
	int32				_BlockInputCounter = 0;
	UAbilityManager*	_AbilityManager = nullptr;

	virtual void SetupInputComponent() override;
	
	// To add mapping context
	virtual void BeginPlay() override;

	/** Input handlers for SetDestination action. */
	void OnInputStarted();
	void OnSetDestinationTriggered();
	void OnSetDestinationReleased();
	void OnTouchTriggered();
	void OnTouchReleased();

private:
	UNavigationSystemV1* _NavSys = nullptr;
	FVector	CachedDestination;
	bool	bIsTouch; // Is it a touch device
	float	FollowTime; // For how long it has been pressed
	double	_MinimumDistanceToMove = 100.0;// this is the distance between the center of mass of the character and the point on the floor, they dont have the same Z
};
