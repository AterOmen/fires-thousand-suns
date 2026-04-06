#pragma once

#include "CoreMinimal.h"

#include "Buffs/Buff.h"
#include "../FiresThousandSunsPlayerState.h"

#include "DebuffCauterisedFlesh.generated.h"


UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API ADebuffCauterisedFlesh : public ABuff
{
	GENERATED_BODY()
public:
	ADebuffCauterisedFlesh();
	virtual void	ApplyTo(AActor* Target) override;
	virtual void	Remove() override;

	float	MalusFireResistance = 0.05;
	float	MalusTravelSkillsCooldownRecoverySpeed = 0.5;
	float	LingeringDuration = 10.0f;
	AFiresThousandSunsPlayerState* PlayerState = nullptr;
};
