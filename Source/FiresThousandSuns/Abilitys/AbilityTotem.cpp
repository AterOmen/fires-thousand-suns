#include "AbilityTotem.h"

// Unreal Engine
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/Pawn.h"

// FTS
#include "../FiresThousandSunsPlayerController.h"
#include "../Buffs/DebuffLockedMovement.h"
#include "../FuncLib.h"

template UGeneratedParametersTotem* UAbility::PrepareGeneratedParameters<UGeneratedParametersTotem>(UGeneratedParameters* GeneratedParameters);
UGeneratedParametersTotem::UGeneratedParametersTotem() {}

UAbilityTotem::UAbilityTotem() {};
UAbilityTotem::UAbilityTotem(TSubclassOf<AActor> ActorClass) : _totemClass(ActorClass) {
	this->Init();
}

void	UAbilityTotem::Init() {
	this->TooltipName = "Totem";
	this->Description = "Summons a totem.";
	this->Modifiers = FString::Printf(TEXT("Totem lasts %.2f seconds\nTotem has 3750 Life"), this->_duration);

	this->Cooldown->SetMaxUses(1);
	this->Cooldown->SetDuration(0.0);
	this->Cooldown->Reset();

	this->bIsInstant = false;
	this->CastTime->SetMaxUses(0);
	this->CastTime->SetDuration(0.35); // TODO ? make it configurable playwidget -> totem placement speed
	this->CastTime->Reset();

	this->SetNewMaterial(this, FString("/Script/Engine.Material'/Game/LevelPrototyping/Materials/totem_UIMat.totem_UIMat'"));
	//this->NiagaraSystem = LoadObject<UNiagaraSystem>(this, *FString("/Script/Niagara.NiagaraSystem'/Game/LevelPrototyping/Particles/NS_FlameDash.NS_FlameDash'"));
	//this->ActivationSuccessSoundCue = LoadObject<USoundCue>(this, *FString("/Script/Engine.SoundCue'/Game/TopDown/Blueprints/Audio/fts-flame-dash_Cue.fts-flame-dash_Cue'"));
	this->_NavSys = UNavigationSystemV1::GetCurrent(this->GetWorld());
}

void	UAbilityTotem::PostInitProperties() {
	Super::PostInitProperties();

	UFuncLib::CheckObject(this->_totemClass, FUNC_APPEND(" this->_totemClass is null"));
	UFuncLib::CheckObject(this->GetWorld(), FUNC_APPEND(" this->GetWorld() is null"));
	//UFuncLib::CheckObject(this->NiagaraSystem, FUNC_APPEND(" LoadObject<UNiagaraSystem>() failed"));
	UFuncLib::CheckObject(this->IconMaterial, FUNC_APPEND(" failed to LoadObject() IconMaterial"));
	UFuncLib::CheckObject(this->ActivationSuccessSoundCue, FUNC_APPEND(" failed to LoadObject() USoundCue"));
	UFuncLib::CheckObject(this->_NavSys, FUNC_APPEND(" could not get NavSys"));
}


bool	UAbilityTotem::IsActivatable(FEffectParameters& Parameters) {
	if (!this->_totemClass) {
		UE_LOG(LogTemp, Error, TEXT("[%s] _totemClass is null"), __FUNCTIONW__);
		return false;
	}

	if (!Parameters.ActorInstigator) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Parameters.ActorInstigator is null"), __FUNCTIONW__);
		return false;
	}
	this->_NavSys = this->_NavSys ? this->_NavSys : UNavigationSystemV1::GetCurrent(this->GetWorld());
	if (!this->_NavSys) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] NavSys is null"), __FUNCTIONW__);
		return false;
	}

	auto GenParams = this->PrepareGeneratedParameters<UGeneratedParametersTotem>(Parameters.GeneratedParameters);
	if (!UFuncLib::CheckObject(GenParams, FUNC_APPEND(" failed to prepare parameters"))) { return false; }
	Parameters.GeneratedParameters = GenParams;
	Parameters.bRecheckActivatableOnActivate = false;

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

	// check if we can place back the targetDest in the navSys
	if (UFuncLib::CheckObject(this->_NavSys, FUNC_APPEND(" NavSys not found"))) {
		FNavLocation result = UFuncLib::FindClosestNavSysPoint(this->_NavSys, GenParams->TargetDest, instigatorLocation, 10.0);
		if (result.HasNodeRef()) {
			GenParams->TargetDest = result.Location;
		} else {
			D(FString(FUNC_APPEND(" NavSys: no location found for ").Append(GenParams->TargetDest.ToString())));
			UE_LOG(LogTemp, Warning, TEXT("[%s] NavSys: no location found for %s"), __FUNCTIONW__, *GenParams->TargetDest.ToString());
			return false;
		}
	}

	return true;
}

bool	UAbilityTotem::Activate(FEffectParameters& Parameters) {
	if (Parameters.Targets.Num() == 0) {
		UE_LOG(LogTemp, Error, TEXT("[%s] Parameters.Targets is empty"), __FUNCTIONW__);
		return false;
	}

	if (Parameters.bRecheckActivatableOnActivate && !this->IsActivatable(Parameters)) { return false; }
	auto GenParams = this->PrepareGeneratedParameters<UGeneratedParametersTotem>(Parameters.GeneratedParameters);
	if (!UFuncLib::CheckObject(GenParams, FUNC_APPEND(" failed to prepare parameters"))) { return false; }

	Parameters.GeneratedParameters = GenParams;
	FVector instigatorLocation = Parameters.ActorInstigator->GetActorLocation();
	Parameters.CursorHitLocation.Z = instigatorLocation.Z;

	// spawn the totems
	APawn* instigatorPawn = Cast<APawn>(Parameters.ActorInstigator);
	if (!instigatorPawn) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Parameters.ActorInstigator is not a Pawn"), __FUNCTIONW__);
	}
	auto FTS_PS = Cast<AFiresThousandSunsPlayerState>(Parameters.Targets[0]); // FIX: ugly, should be the instigator. Relica of guard abilities and flame dash.
	if (!FTS_PS) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to cast Targets[0] as FTS_PlayerState, cannot register new totem to him."), __FUNCTIONW__);
		UE_LOG(LogTemp, Warning, TEXT("[%s] Parameters.Targets[0] class: %s | name: %s"),
			__FUNCTIONW__,
			*Parameters.ActorInstigator->GetClass()->GetName(),
			*Parameters.ActorInstigator->GetName()
		);
	}

	FVector offset = Parameters.CursorHitLocation - instigatorLocation;
	auto normalizingOk = offset.Normalize();
	if (!normalizingOk) {
		UE_LOG(LogTemp, Error, TEXT("[%s] Failed to normalize offset vector, using default value"), __FUNCTIONW__);
		offset = FVector::ForwardVector; // fallback to a default direction
	}
	offset *= 35.0f;
	offset.Z = 0.0f; // keep the offset on the ground
	const FVector spawnLocations[2] = {
		GenParams->TargetDest - offset,
		GenParams->TargetDest + offset
	};
	const int32 spawnAmount = (FTS_PS && FTS_PS->PlayerStatistics.MaxTotems > 1 && FTS_PS->PlayerStatistics.bMultipleTotems) ? 2 : 1;
	for (int32 i = 0; i < spawnAmount; i++) {
		auto totem = UFuncLib::SafeSpawnActor(
			Parameters.World,
			this->_totemClass,
			//GenParams->TargetDest,
			spawnLocations[i],
			FRotator::ZeroRotator,
			Parameters.ActorInstigator,
			instigatorPawn
		);
		totem->SetLifeSpan(this->_duration + 1); // +1sec to compensate birth + death annimations
		if (FTS_PS) {
			FTS_PS->RegisterTotem(totem);
		}
	}

	// rotate the actor
	FRotator rot = UKismetMathLibrary::FindLookAtRotation(instigatorLocation, Parameters.CursorHitLocation);
	Parameters.ActorInstigator->SetActorRotation(rot);
	UPlayer* owner = Parameters.ActorInstigator->GetNetOwningPlayer();
	if (UFuncLib::CheckObject(owner, FUNC_APPEND(" failed to get owner"))) {
		AFiresThousandSunsPlayerController* playerCtrl = Cast<AFiresThousandSunsPlayerController>(owner->GetPlayerController(0));
		if (UFuncLib::CheckObject(playerCtrl, FUNC_APPEND(" PlayerController is null or cast failed."))) {
			playerCtrl->StopMovement();
		}
	}

	return Super::Activate(Parameters);
}
