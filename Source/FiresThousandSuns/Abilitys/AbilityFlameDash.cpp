#include "AbilityFlameDash.h"

// Unreal Engine
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "CollisionQueryParams.h"

// FTS
#include "../FiresThousandSunsPlayerController.h"
#include "../Buffs/DebuffLockedMovement.h"
#include "../FuncLib.h"


template UGeneratedParametersFlameDash* UAbility::PrepareGeneratedParameters<UGeneratedParametersFlameDash>(UGeneratedParameters* GeneratedParameters);

UGeneratedParametersFlameDash::UGeneratedParametersFlameDash() {}

UAbilityFlameDash::UAbilityFlameDash() {
	this->TooltipName = "Fire Dash";
	this->Description = "Teleport to a location.";
	this->Modifiers = "";

	this->Cooldown->SetMaxUses(3);
	this->Cooldown->SetDuration(3.0);
	this->Cooldown->Reset();

	this->bIsInstant = false;
	this->CastTime->SetMaxUses(1);
	this->CastTime->SetDuration(0.8);
	this->CastTime->Reset();

	this->SetNewMaterial(this, FString("/Script/Engine.Material'/Game/LevelPrototyping/Materials/fire-dash_UIMat.fire-dash_UIMat'"));
	this->NiagaraSystem = LoadObject<UNiagaraSystem>(this, *FString("/Script/Niagara.NiagaraSystem'/Game/LevelPrototyping/Particles/NS_FlameDash.NS_FlameDash'"));
	this->ActivationSuccessSoundCue = LoadObject<USoundCue>(this, *FString("/Script/Engine.SoundCue'/Game/TopDown/Blueprints/Audio/fts-flame-dash_Cue.fts-flame-dash_Cue'"));
	this->_NavSys = UNavigationSystemV1::GetCurrent(this->GetWorld());
}

void	UAbilityFlameDash::PostInitProperties() {
	Super::PostInitProperties();

	UFuncLib::CheckObject(this->GetWorld(), FUNC_APPEND(" this->GetWorld() is null"));
	UFuncLib::CheckObject(this->IconMaterial, FUNC_APPEND(" failed to LoadObject() IconMaterial"));
	UFuncLib::CheckObject(this->NiagaraSystem, FUNC_APPEND(" LoadObject<UNiagaraSystem>() failed"));
	UFuncLib::CheckObject(this->ActivationSuccessSoundCue, FUNC_APPEND(" failed to LoadObject() USoundCue"));
	UFuncLib::CheckObject(this->_NavSys, FUNC_APPEND(" could not get NavSys"));
}



bool	UAbilityFlameDash::IsActivatable(FEffectParameters& Parameters) {
	if (!Parameters.ActorInstigator) {
		UE_LOG(LogTemp, Warning, TEXT("%s: Parameters.ActorInstigator is null"), __FUNCTIONW__);
		return false;
	}

	auto GenParams = this->PrepareGeneratedParameters<UGeneratedParametersFlameDash>(Parameters.GeneratedParameters);
	if (!UFuncLib::CheckObject(GenParams, FUNC_APPEND(" failed to prepare parameters"))) { return false; }
	Parameters.GeneratedParameters = GenParams;

	// calculate the target destination and direction
	FVector instigatorLocation = Parameters.ActorInstigator->GetActorLocation();
	Parameters.CursorHitLocation.Z = instigatorLocation.Z;
	GenParams->Direction = Parameters.CursorHitLocation - instigatorLocation;
	GenParams->Len = std::max(this->_minRange, std::min(this->_maxRange, GenParams->Direction.Length()));
	GenParams->Direction.Normalize();
	GenParams->TargetDest = instigatorLocation + GenParams->Direction * GenParams->Len;

	// line trace to check blocking volumes
	UWorld* world = Parameters.ActorInstigator->GetWorld();
	FHitResult Hit;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Parameters.ActorInstigator);
	world->LineTraceSingleByChannel(Hit, instigatorLocation, GenParams->TargetDest, ECollisionChannel::ECC_WorldStatic, QueryParams);

	if (Hit.bBlockingHit) {
		UE_LOG(LogTemp, Warning, TEXT("%s: Hit blocking actor class is %s | name %s"),
			__FUNCTIONW__,
			*Hit.GetActor()->GetClass()->GetName(),
			*Hit.GetActor()->GetName()
		);

		double hitlen = (Hit.Location - instigatorLocation).Length();
		GenParams->Len = std::min(GenParams->Len, hitlen);
		GenParams->TargetDest = instigatorLocation + GenParams->Direction * GenParams->Len;
	}

	// place back the targetDest in the navSys
	if (UFuncLib::CheckObject(this->_NavSys, FUNC_APPEND(" NavSys not found"))) {
		FNavLocation result = UFuncLib::FindClosestNavSysPoint(this->_NavSys, GenParams->TargetDest, instigatorLocation, 10.0);
		if (result.HasNodeRef()) {
			GenParams->TargetDest = result.Location;
			GenParams->TargetDest.Z = instigatorLocation.Z;
		} else {
			UE_LOG(LogTemp, Warning, TEXT("[%s] NavSys: no location found for %s"), __FUNCTIONW__, *GenParams->TargetDest.ToString());
			return false;
		}
		double moveLen = (GenParams->TargetDest - instigatorLocation).Length();
		if (moveLen < this->_minRange / 4.0) { // too close from a wall
			return false;
		}
	}
	return true;
}

// currently cannot flame dash through ECC_WorldStatic objects even if maxrange allows it.
bool	UAbilityFlameDash::Activate(FEffectParameters& Parameters) {
	if (Parameters.bRecheckActivatableOnActivate && !this->IsActivatable(Parameters)) { return false; }
	auto GenParams = this->PrepareGeneratedParameters<UGeneratedParametersFlameDash>(Parameters.GeneratedParameters);
	if (!UFuncLib::CheckObject(GenParams, FUNC_APPEND(" failed to prepare parameters"))) { return false; }

	Parameters.GeneratedParameters = GenParams;
	FVector instigatorLocation = Parameters.ActorInstigator->GetActorLocation();
	Parameters.CursorHitLocation.Z = instigatorLocation.Z;

	// place and rotate the actor
	Parameters.ActorInstigator->SetActorLocation(GenParams->TargetDest);
	FRotator rot = UKismetMathLibrary::FindLookAtRotation(instigatorLocation, Parameters.CursorHitLocation);
	Parameters.ActorInstigator->SetActorRotation(rot);
	UPlayer* owner = Parameters.ActorInstigator->GetNetOwningPlayer();
	if (UFuncLib::CheckObject(owner, FUNC_APPEND(" failed to get owner"))) {
		AFiresThousandSunsPlayerController* playerCtrl = Cast<AFiresThousandSunsPlayerController>(owner->GetPlayerController(0));
		if (UFuncLib::CheckObject(playerCtrl, FUNC_APPEND(" PlayerController is null or cast failed."))) {
			playerCtrl->StopMovement();
		}
	}

	// Movement debuff
	auto buff = Cast<ADebuffLockedMovement>(UFuncLib::SafeSpawnActor(Parameters.World, ADebuffLockedMovement::StaticClass()));
	if (UFuncLib::CheckObject(buff, FUNC_APPEND(" failed to create buff with SafeSpawnActor()"))) {
		buff->SetBaseDuration(this->_lockMovementDuration);
		buff->AttachToActor(Parameters.ActorInstigator, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false));
		buff->ApplyTo(Parameters.ActorInstigator);
		/*
			FIX: instigator is the Character indeed, pb is that the BuffManager is in the PlayerState aka Targets[0]... Lucky that it doesn't need it.
			Instigator should have the buff manager, not the PlayerState
			Everything currently works because all buffs act on the PlayerState, which is the Target[0] of the EffectParameters.
			When we will have multiple players, or NPC, this will not work anymore, we will need to get the player state from the instigator. What if it isn't a player?
		*/
	}

	// Niagara visual effect
	UNiagaraComponent* Ncomp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		Parameters.ActorInstigator->GetWorld(), this->NiagaraSystem,
		instigatorLocation + GenParams->Len * 0.5 * GenParams->Direction);
	if (UFuncLib::CheckObject(Ncomp, FUNC_APPEND(" Niagara SpawnSystemAtLocation() failed "))) {
		Ncomp->SetVariableVec2("InSpriteScale", FVector2D(GenParams->Len * 0.95, 580));
		Ncomp->SetVectorParameter("InSprite1FacingVector", GenParams->Direction.Cross(FVector(0, 0, 1)));
		Ncomp->SetVectorParameter("InSprite2AlignVector", GenParams->Direction.Cross(FVector(0, 0, -1)));
		// TODO: use the built-in system in Niagara to add multiple sprites
	}

	return Super::Activate(Parameters);
}
