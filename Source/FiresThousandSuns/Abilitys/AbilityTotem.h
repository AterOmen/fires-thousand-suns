#pragma once

#include "CoreMinimal.h"
#include "Abilitys/Ability.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"

#include "AbilityTotem.generated.h"

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API UGeneratedParametersTotem : public UGeneratedParameters
{
	GENERATED_BODY()
public:
	UGeneratedParametersTotem();
	FVector	Direction;
	double	Len = 0.0;
	FVector	TargetDest;
};

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API UAbilityTotem : public UAbility
{
	GENERATED_BODY()
public:
	UAbilityTotem();
	UAbilityTotem(TSubclassOf<AActor> ActorClass);
	void			Init();
	virtual void	PostInitProperties() override;

	virtual bool	IsActivatable(FEffectParameters& Parameters) override;
	virtual bool	Activate(FEffectParameters& Parameters) override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<AActor> _totemClass;

protected:
	double	_maxRange = 800.0;
	double	_minRange = 0.0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	double  _duration = 8.0;
	int32	_maxTotems = 3;
private:
	UNavigationSystemV1* _NavSys = nullptr;
};
