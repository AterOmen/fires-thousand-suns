#include "TriggerTile.h"

#include "../FuncLib.h"
#include "../FiresThousandSunsCharacter.h"

ATriggerTile::ATriggerTile() {
	PrimaryActorTick.bCanEverTick = false;

	_TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("_TriggerBox"));
	RootComponent = _TriggerBox;
	RootComponent->SetMobility(EComponentMobility::Static);
	_TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ATriggerTile::HandleBeginOverlap);
	_TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ATriggerTile::HandleEndOverlap);
}

void ATriggerTile::BeginPlay() {
	Super::BeginPlay();
}


void ATriggerTile::HandleBeginOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	auto playerState = AFiresThousandSunsCharacter::IsPlayer(OtherActor);
	if (!playerState) {
		return;
	}

	playerState->IncrementSteppedOnATile();
	this->_TargetPlayerState = playerState;
}

void ATriggerTile::HandleEndOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	auto playerState = AFiresThousandSunsCharacter::IsPlayer(OtherActor);
	if (!playerState) {
		return;
	}
	if (this->_TargetPlayerState != playerState) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] PlayerState mismatch: %s vs %s"), __FUNCTIONW__, *this->_TargetPlayerState->GetName(), *playerState->GetName());
		return;
	}

	this->_TargetPlayerState->DecrementSteppedOnATile();
	this->_TargetPlayerState = nullptr;
}
