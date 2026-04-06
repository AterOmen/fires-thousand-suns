
#include "DebuffCauterisedFlesh.h"

#include "UI/Buffs/BuffTooltip.h"
#include "../FuncLib.h"

ADebuffCauterisedFlesh::ADebuffCauterisedFlesh() {
	PrimaryActorTick.bCanEverTick = true;

	_baseDuration = -1.0f;
	bIsDebuff = true;
	TooltipText = FString("Cauterised Flesh:\n"
		"You have -5% maximum Fire Resistance and your Travel Skills have -50% Cooldown Recovery Speed"
	);

	FString MatPath("/Script/Engine.Material'/Game/LevelPrototyping/Materials/tile5_UIMat.tile5_UIMat'");
	this->IconMaterial = LoadObject<UMaterial>(this, *MatPath);
	UFuncLib::CheckObject(this->IconMaterial, FString("LoadObject<UMaterial>() failed : ").Append(MatPath));
}

void	ADebuffCauterisedFlesh::ApplyTo(AActor* Target) {
	this->PlayerState = Cast<AFiresThousandSunsPlayerState>(Target);
	if (!this->PlayerState) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Target is not a FiresThousandSunsPlayerState"), __FUNCTIONW__);
		return;
	}

	this->PlayerState->RemoveBonusCooldownRecoverySpeed(this->MalusTravelSkillsCooldownRecoverySpeed);

	Super::ApplyTo(Target);
}
void	ADebuffCauterisedFlesh::Remove() {
	if (this->PlayerState) {
		this->PlayerState->AddBonusCooldownRecoverySpeed(this->MalusTravelSkillsCooldownRecoverySpeed);
	}
	Super::Remove();
}