#include "FiresThousandSunsCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/Material.h"
#include "Engine/World.h"
#include "FuncLib.h"
#include "FiresThousandSunsGameInstance.h"
#include "FiresThousandSunsPlayerController.h"
#include "Abilitys/AbilityMoltenShell.h"

AFiresThousandSunsPlayerState* AFiresThousandSunsCharacter::IsPlayer(AActor* OtherActor) {
	if (!OtherActor) {
		UE_LOG(LogTemp, Warning, TEXT("[AFiresThousandSunsPlayerState::%s] OtherActor is null"), __FUNCTIONW__);
		return nullptr;
	}
	auto* playerCharacter = Cast<AFiresThousandSunsCharacter>(OtherActor);
	if (!playerCharacter) {
		UE_LOG(LogTemp, Warning, TEXT("[AFiresThousandSunsPlayerState::%s] Actor is not a FiresThousandSunsCharacter : %s"), __FUNCTIONW__, *OtherActor->GetName());
		return nullptr;
	}
	auto* playerState = Cast<AFiresThousandSunsPlayerState>(playerCharacter->GetPlayerState());
	if (!playerState) {
		UE_LOG(LogTemp, Warning, TEXT("[AFiresThousandSunsPlayerState::%s] PlayerState is null or cast as FTS_PlayerState failed for actor : %s"), __FUNCTIONW__, *OtherActor->GetName());
		return nullptr;
	}
	return playerState;
}


AFiresThousandSunsCharacter::AFiresThousandSunsCharacter() {
	// Set size for player capsule, and change collision preset
	UCapsuleComponent* capsule = GetCapsuleComponent();
	capsule->InitCapsuleSize(30.f, 96.0f);
	//capsule->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Rotate character to moving direction
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	// Create a camera boom...
	/*
		/!\ All of this can be overriden by the BP inheriting from this, as such :
		pos estimated :
		TargetArmLength 1900
		absolute rotation / SetUsingAbsoluteRotation 0 -55 -44
		socket offset 0 0 -100
	*/
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true); // Don't want arm to rotate when character does
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(0.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false; // Don't want to pull camera in when it collides with level

	// Create a camera...
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	// Required (or can be) in Ctor 
	this->_InitPreBeginPlay();
}

// CHECK: still used ?
void	AFiresThousandSunsCharacter::SetAllBuffActorClasses(
	TSubclassOf<ABuffFortify> Fortify,
	TSubclassOf<ABuffMoltenShell> MoltenShell,
	TSubclassOf<ABuffVaalMoltenShell> VaalMoltenShell,
	TSubclassOf<ABuffSteelskin> Steelskin)
{
	UAbilityManager* Manager = this->FTS_PlayerState->AbilityManager;
	UClass* ActorClasses[3] = { MoltenShell, VaalMoltenShell, Steelskin };
	UGuardBase* Guards[3] = {
		Cast<UGuardBase>(Manager->GetAbilityByClass(UAbilityMoltenShell::StaticClass())),
		Cast<UGuardBase>(Manager->GetAbilityByClass(UAbilityVaalMoltenShell::StaticClass())),
		Cast<UGuardBase>(Manager->GetAbilityByClass(UAbilitySteelskin::StaticClass()))
	};
	for (size_t i = 0; i < 3; i++) {
		if (UFuncLib::CheckObject(Guards[i], FUNC_APPEND(" Couldn't Get/Cast Ability"))) {
			Guards[i]->BuffGuardClass = ActorClasses[i];
		}
	}
	this->BuffFortifyClass = Fortify;
}

void	AFiresThousandSunsCharacter::_InitPreBeginPlay() {
	ConstructorHelpers::FClassFinder<ABuffFortify> BuffClass(TEXT(BP_PATH_BUFFFORTIFY));
	if (UFuncLib::CheckObject(BuffClass.Class, FUNC_APPEND(" failed to get Actor class ").Append(BP_PATH_BUFFFORTIFY))) {
		this->BuffFortifyClass = BuffClass.Class;
	}
	else {
		this->BuffFortifyClass = ABuffFortify::StaticClass();
	}
}

void	AFiresThousandSunsCharacter::_InitPostBeginPlay() {
	// PlayerState
	APlayerState* ps = this->GetPlayerState();
	UFuncLib::CheckObject(ps, FUNC_APPEND(" GetPlayerState() returned nullptr"));
	this->FTS_PlayerState = Cast<AFiresThousandSunsPlayerState>(this->GetPlayerState());
	if (UFuncLib::CheckObject(this->FTS_PlayerState, FUNC_APPEND(" Cast<Fires..PlayerState>() failed"))) {
		//this->SetPlayerState(this->FTS_PlayerState); // TODO: not working ?

		UFiresThousandSunsGameInstance* Fires_GI = Cast<UFiresThousandSunsGameInstance>(this->GetGameInstance());
		if (UFuncLib::CheckObject(Fires_GI, FUNC_APPEND(" GetGameInstance() or Cast<>() failed"))) {
			this->UpdateStatistics(Fires_GI->BaseStats);
		}

		// Link HealthManager to Die();
		FScriptDelegate delegateScript;
		delegateScript.BindUFunction(this, "Die");
		this->FTS_PlayerState->HealthManager->HpEmpty.Add(delegateScript);
	}
}

void	AFiresThousandSunsCharacter::BeginPlay() {
	this->_InitPostBeginPlay(); // important before Super::BeginPlay()
	Super::BeginPlay(); // CHECK: this will call the BeginPlay of any blueprint inheriting this class, it's totally insane.
}

void AFiresThousandSunsCharacter::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);
	if (!FTS_PlayerState) {
		UE_LOG(LogTemp, Error, TEXT("[%s] FTS_PlayerState is nullptr!"), __FUNCTIONW__);
		return;
	}
	if (FTS_PlayerState->bIsDead) {
		return;
	}

	FTS_PlayerState->ApplyLifeRegeneration(DeltaSeconds); // CHECK: do a buff for this ?
	//FTS_PlayerState->ApplyBuffs(DeltaSeconds); // also debuffs
	FTS_PlayerState->ApplyTilesDamage(DeltaSeconds);
}

void	AFiresThousandSunsCharacter::Debug_PlayerState() {
	UFuncLib::CheckObject(this->FTS_PlayerState, FUNC_APPEND(" FTS_PlayerState nullptr"));
	APlayerState* ps = this->GetPlayerState();
	UFuncLib::CheckObject(ps, FUNC_APPEND(" GetPlayerState() returned nullptr"));
	AFiresThousandSunsPlayerState* casted = Cast<AFiresThousandSunsPlayerState>(this->GetPlayerState());
	UFuncLib::CheckObject(casted, FUNC_APPEND(" Cast<Fires..PlayerState>() failed"));
}

void AFiresThousandSunsCharacter::SpawnFortifyBuff() {
	if (UFuncLib::CheckObject(this->GetWorld(), FUNC_APPEND(" this->GetWorld() is null"))
		&& UFuncLib::CheckObject(this->FTS_PlayerState, FUNC_APPEND(" this->FTS_PlayerState is null"))
		&& this->FTS_PlayerState->PlayerStatistics.FortifyEffect > 0)
	{
		ABuffFortify* buff = Cast<ABuffFortify>(UFuncLib::SafeSpawnActor(this->GetWorld(), this->BuffFortifyClass));
		if (UFuncLib::CheckObject(buff, FUNC_APPEND(" buff failed to create"))) {
			buff->FortifyStacks = this->FTS_PlayerState->PlayerStatistics.FortifyEffect;
			buff->AttachToActor(this, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false));
			buff->ApplyTo(this->FTS_PlayerState);
		}
	}
}

void	AFiresThousandSunsCharacter::UpdateStatistics(const FPlayerStatistics& NewStats) {
	//AFiresThousandSunsPlayerState* state = Cast<AFiresThousandSunsPlayerState>(this->GetPlayerState());
	if (!UFuncLib::CheckObject(this->FTS_PlayerState, "AFiresThousandSunsCharacter UpdateStats() FTS_PlayerState is nullptr")) {
		return;
	}
	this->FTS_PlayerState->PlayerStatistics = NewStats;
	//UFuncLib::PrintStats(NewStats);
	//UFuncLib::PrintStats(this->FTS_PlayerState->PlayerStatistics);
	UCharacterMovementComponent* movcomp = this->GetCharacterMovement();
	if (UFuncLib::CheckObject(movcomp, "AFiresThousandSunsCharacter GetCharacterMovement() returned nullptr")) {
		movcomp->MaxWalkSpeed = 375.0 * (1.0 + (NewStats.MovementSpeed / 100.0));
		movcomp->MinAnalogWalkSpeed = 375.0 * (1.0 + (NewStats.MovementSpeed / 100.0));
	}
	this->FTS_PlayerState->HealthManager->SetMaxHP(this->FTS_PlayerState->PlayerStatistics.Life);
	this->FTS_PlayerState->HealthManager->SetHP(this->FTS_PlayerState->PlayerStatistics.Life);
}

void	AFiresThousandSunsCharacter::Die() {
	//this->Destroy();
	this->FTS_PlayerState->bIsDead = true;
	AFiresThousandSunsPlayerController* playerCtrl = Cast<AFiresThousandSunsPlayerController>(this->GetNetOwningPlayer()->GetPlayerController(0));
	if (UFuncLib::CheckObject(playerCtrl, "[AFiresThousandSunsCharacter::Die()] PlayerController is null or cast failed.")) {
		playerCtrl->StopMovement();
		playerCtrl->bBlockInput = true;
		//this->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	this->FTS_PlayerState->PlayerStatistics.LifeRegeneration = 0;
	this->GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
	this->GetMesh()->SetSimulatePhysics(true);

	this->PlayerDied.Broadcast();
}
