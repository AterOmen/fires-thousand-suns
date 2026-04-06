#pragma once

#include "CoreMinimal.h"

#include "Buffs/Buff.h"

#include "BuffIgniteImmunity.generated.h"

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API ABuffIgniteImmunity : public ABuff
{
	GENERATED_BODY()
public:
	ABuffIgniteImmunity();
	//virtual FString	GetDisplayString() const override;
	//virtual void	ApplyTo(AActor* Target) override;
	//virtual void	Remove() override;
};
