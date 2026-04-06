#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Abilitys/Ability.h"

#include "AbilityManager.generated.h"


/*
	TODO:
		- refacto this as an ActorComponent
		- migrate FTSPlayerController::SetCastedAbility to this
		- migrate FTSPlayerController::FinalizeCastedAbility to this
		- migrate FTSPlayerController::IncrementBlockInputCounter to this
		- migrate FTSPlayerController::DecrementBlockInputCounter to this
		- migrate FTSPlayerController::GetIsCasting to this

		- FTSPlayerController add and use the component

	TMP before refacto:
		- store PlayerController in a variable in the current class
		- use the variable in the functions

*/
UDELEGATE(BlueprintCallable)
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStartCasting); // no args for now, currently used to block movement input
UDELEGATE(BlueprintCallable)
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStopCasting); // no args for now, currently used to block movement input

/*
	Ability container with a desired size
*/
UCLASS(Blueprintable)
class COOSYS_API UAbilityManager : public UObject
{
	GENERATED_BODY()

public:	
	UAbilityManager();

	virtual void	PostInitProperties() override;

	UFUNCTION(BlueprintCallable)
	void		AddAbility(UAbility* NewAbility);
	UFUNCTION(BlueprintCallable)
	void		SetAbilityAmount(int Amount);
	UFUNCTION(BlueprintCallable)
	bool		SetAbility(int Index, UAbility* Ability);
	UFUNCTION(BlueprintCallable)
	UAbility*	GetAbility(int Index) const;
	UFUNCTION(BlueprintCallable)
	UAbility*	GetAbilityByClass(const TSubclassOf<UAbility> AbilityClass) const; // FIX: make a template so it can return the correct type (check getComponentByClass())
	UFUNCTION(BlueprintCallable)
	int32		GetAbilityAmount() const;


	// PlayerController casting
	UFUNCTION(BlueprintCallable)
	bool	SetCastedAbility(UAbility* Ability, const FEffectParameters& InParameters);
	UPROPERTY(BlueprintReadWrite, BlueprintAssignable)
	FOnStartCasting OnStartCasting;
	UPROPERTY(BlueprintReadWrite, BlueprintAssignable)
	FOnStopCasting OnStopCasting;


	UFUNCTION(BlueprintCallable)
	void	FinalizeCastedAbility();

	UFUNCTION(BlueprintCallable)
	bool	GetIsCasting() const;

	// TMP
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	APlayerController* playerCtrl = nullptr;

protected:
	UPROPERTY(Transient)
	TArray<UAbility*>	_Abilitys; // https://forums.unrealengine.com/t/array-of-subclass/1199080
private:
	UAbility*			_CastedAbility;
	FEffectParameters	_Parameters;
	bool				_bIsCasting = false;
};
