
#include "BuffMoltenShell.h"
#include "../FuncLib.h"
#include "Components/MeshComponent.h"

ABuffGuard::ABuffGuard() {
}

void ABuffGuard::OnConstruction(const FTransform& Transform) {
	Super::OnConstruction(Transform);
	this->HealthManager = NewObject<UHealthManager>(this, GEN_UNAME(this)); // TODO: check all NewObject outers

	if (UFuncLib::CheckObject(this->HealthManager, FString(__FUNCSIG__).Append(" failed to create HealthManager"))) {
		this->HealthManager->SetMaxHP(100);
		this->HealthManager->SetHP(100);

		FScriptDelegate script;
		script.BindUFunction(this, "OnGuardHpEmpty");
		this->HealthManager->HpEmpty.Add(script);
	}

	UFuncLib::CheckObject(this->GetWorld(), FString(__FUNCSIG__).Append(" GetWorld() null"));
}

FString	ABuffGuard::GetDisplayString() const {
	return FString::FromInt(this->HealthManager->GetHP());
}


void	ABuffGuard::ApplyTo(AActor* Target) {
	Super::ApplyTo(Target);
	APlayerState* PlayerState = Cast<APlayerState>(Target);
	this->_TargetPawn = PlayerState->GetPawn();
}

void	ABuffGuard::OnGuardHpEmpty() {
	this->Destroy();
}

//////////////////////////////////////////////////////////////////////

ABuffMoltenShell::ABuffMoltenShell() {
	this->TooltipText = FString("Molten Shield:\n"
		"A percentage of damage from hits will be taken from this buff before your Life"
	);

	// CHECK where is materal init ?
}

//////////////////////////////////////////////////////////////////////

ABuffVaalMoltenShell::ABuffVaalMoltenShell() {
	this->TooltipText = FString("Lava Molten Shield:\n"
		"A percentage of damage from hits will be taken from this buff before your Life"
	);
	this->Absorption = 0.39;
	// CHECK where is materal init ?
}

//////////////////////////////////////////////////////////////////////

ABuffSteelskin::ABuffSteelskin() {
	this->TooltipText = FString("Iron Skin:\n"
		"A percentage of damage from hits will be taken from this buff before your Life"
	);
	this->Absorption = 0.70;
	this->IconMaterial = LoadObject<UMaterial>(this->GetWorld(), *FString("/Script/Engine.Material'/Game/LevelPrototyping/Materials/aura_opaque_UIMat.aura_opaque_UIMat'"));

	UFuncLib::CheckObject(this->IconMaterial, FString(__FUNCSIG__).Append(" failed to LoadObject UMaterial aura_opaque_UIMat"));
}

void	ABuffSteelskin::ApplyTo(AActor* Target) {
	Super::ApplyTo(Target);
	UMeshComponent* comp = this->_TargetPawn->GetComponentByClass<UMeshComponent>();
	if (UFuncLib::CheckObject(comp, "ABuffSteelskin::ApplyTo() failed to get component UMeshComponent")) {
		UMaterial* mat = LoadObject<UMaterial>(this->GetWorld(), *FString("/Script/Engine.Material'/Game/LevelPrototyping/Materials/M_Glow.M_Glow'"));
		if (UFuncLib::CheckObject(mat, "ABuffSteelskin::ApplyTo() failed to LoadObject UMaterial M_Glow.M_Glow")) {
			comp->SetOverlayMaterial(mat);
		}
	}
}

void	ABuffSteelskin::Remove() {
	Super::Remove();
	UMeshComponent* comp = this->_TargetPawn->GetComponentByClass<UMeshComponent>();
	if (UFuncLib::CheckObject(comp, "ABuffSteelskin::ApplyTo() failed to get component UMeshComponent")) {
		comp->SetOverlayMaterial(nullptr);
	}
}
