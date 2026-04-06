
#include "BuffRubyFlask.h"
#include "../FuncLib.h"

ABuffRubyFlask::ABuffRubyFlask() {
	this->TooltipText = FString("Ruby Flask:\n"
		"You have additional Maximum Fire Resistance"
	);

	FString MatPath("/Script/Engine.Material'/Game/LevelPrototyping/Materials/flamer_UIMat.flamer_UIMat'");
	this->IconMaterial = LoadObject<UMaterial>(this, *MatPath);
	UFuncLib::CheckObject(this->IconMaterial, FString("LoadObject<UMaterial>() failed : ").Append(MatPath));
}
