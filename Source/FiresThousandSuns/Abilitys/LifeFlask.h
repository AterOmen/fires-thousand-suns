#pragma once

#include "CoreMinimal.h"
#include "Abilitys/Ability.h"
#include "../Buffs/BuffRubyFlask.h"

#include "LifeFlask.generated.h"

#define BP_PATH_BUFFRUBYFLASK	"/Game/TopDown/Blueprints/Actors/A_BuffRubyFlask"

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API ULifeFlask : public UAbility
{
	GENERATED_BODY()
public:
	ULifeFlask();
	virtual void	PostInitProperties() override;

	virtual bool	Activate(FEffectParameters& Parameters) override;
protected:
	double	HealValue = 4000.0;
};

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API ULifeFlaskQuenching : public ULifeFlask
{
	GENERATED_BODY()
public:
	ULifeFlaskQuenching();
	virtual bool	Activate(FEffectParameters& Parameters) override;

protected:
	double	Duration = 12.0;
	//TSubclassOf<ABuffIgniteImmunity>	_BuffClass;
};


UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API URubyFlask : public UAbility
{
	GENERATED_BODY()
public:
	URubyFlask();
	virtual void	PostInitProperties() override;
	virtual bool	Activate(FEffectParameters& Parameters) override;
protected:
	double	FireResistance = 0.05;
	double	Duration = 10.0;
	TSubclassOf<ABuffRubyFlask>	_BuffClass;
};

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API URubyFlaskQuenching : public URubyFlask
{
	GENERATED_BODY()
public:
	URubyFlaskQuenching();
	virtual bool	Activate(FEffectParameters& Parameters) override;

protected:
	double	Duration = 12.0;
	//TSubclassOf<ABuffIgniteImmunity>	_BuffClass;
};