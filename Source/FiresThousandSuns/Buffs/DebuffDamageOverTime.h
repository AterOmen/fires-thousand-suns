#pragma once

#include "CoreMinimal.h"
#include "Buffs/Buff.h"
#include "../FiresThousandSunsPlayerController.h"

#include "DebuffDamageOverTime.generated.h"

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API UDamageOverTime : public UDamageType
{
	GENERATED_BODY()
public:
};

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API ADebuffDamageOverTime : public ABuff
{
	GENERATED_BODY()
public:
	ADebuffDamageOverTime();
	virtual void	Tick(float DeltaSeconds) override;

	double	DamagePerSecond = 5000.0;
	TSubclassOf<UDamageType> DamageType = nullptr;
};

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API ADebuffIgnite : public ADebuffDamageOverTime
{
	GENERATED_BODY()
public:
	ADebuffIgnite();
};
