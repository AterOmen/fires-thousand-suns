
#include "DebuffDamageOverTime.h"
#include "../FuncLib.h"

ADebuffDamageOverTime::ADebuffDamageOverTime() {
	PrimaryActorTick.bCanEverTick = true;

	_baseDuration = -1.0f; // -1 means infinite duration
	bIsDebuff = true;
	DamageType = UDamageOverTime::StaticClass();
	this->TooltipText = FString("Damage over Time:\n"
		"You are taking Damage over Time"
	);

	FString MatPath("/Script/Engine.Material'/Game/LevelPrototyping/Materials/tile-degen_UIMat.tile-degen_UIMat'");
	this->IconMaterial = LoadObject<UMaterial>(this, *MatPath);
	UFuncLib::CheckObject(this->IconMaterial, FString("LoadObject<UMaterial>() failed : ").Append(MatPath));
}

void	ADebuffDamageOverTime::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);
	if (_Target == nullptr) {
		return;
	}

	if (DamagePerSecond > 0.0f) {
		UGameplayStatics::ApplyDamage(_Target, DamagePerSecond * DeltaSeconds, nullptr, this, DamageType);
	} else {
		UE_LOG(LogTemp, Warning, TEXT("[%s] DamagePerSecond is not positive : %f"), __FUNCTIONW__, DamagePerSecond);
	}
}

/////////////////////////////////////////////////////

ADebuffIgnite::ADebuffIgnite() {
	PrimaryActorTick.bCanEverTick = true;
	_baseDuration = 4.0f;
	bIsDebuff = true;
	DamageType = UDamageOverTime::StaticClass();
	this->TooltipText = FString("Ignited:\n"
		"You're on fire"
	);
	FString MatPath("/Script/Engine.Material'/Game/LevelPrototyping/Materials/ignite_UIMat.ignite_UIMat'");
	this->IconMaterial = LoadObject<UMaterial>(this, *MatPath);
	UFuncLib::CheckObject(this->IconMaterial, FString("LoadObject<UMaterial>() failed : ").Append(MatPath));
}
