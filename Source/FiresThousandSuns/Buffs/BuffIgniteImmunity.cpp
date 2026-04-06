#include "BuffIgniteImmunity.h"
#include "../FuncLib.h"

ABuffIgniteImmunity::ABuffIgniteImmunity() {
	this->TooltipText = FString("Ignite Immunity:\n"
		"You cannot be Ignited"
	);

	FString MatPath("/Script/Engine.Material'/Game/LevelPrototyping/Materials/ignite-immune_UIMat.ignite-immune_UIMat'"); // TODO change it
	this->IconMaterial = LoadObject<UMaterial>(this, *MatPath);
	UFuncLib::CheckObject(this->IconMaterial, FString("LoadObject<UMaterial>() failed : ").Append(MatPath));
}
