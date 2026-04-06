
#include "Sun.h"
#include "../FiresThousandSunsGameMode.h"
#include "Kismet/KismetMathLibrary.h"

#include "../Buffs/DebuffDamageOverTime.h"

ASun::ASun() {
	PrimaryActorTick.bCanEverTick = true;

	this->_DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Default"));
	this->SetRootComponent(this->_DefaultSceneRoot);
}

void	ASun::BeginPlay() {
	Super::BeginPlay();
	this->_SpawnLocation = this->GetTargetLocation();
}

void	ASun::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);

	if (this->GetGameTimeSinceCreation() >= this->_TimeBeforeMoving) {
		this->bIsMoving = true;
	}
	if (this->bIsMoving) {
		this->Move(DeltaSeconds);
		if (this->bMavenCancelled && this->IsInRangeForMavenCancellation()) {
			this->SunMavenCancelled.Broadcast();
			this->Destroy();
		}
	}
}

void	ASun::Move(float DeltaSeconds) {
	FVector location = this->_DefaultSceneRoot->GetComponentLocation();
	FVector diff = this->_Destination - location;

	if (diff.Length() <= (DeltaSeconds * this->_Speed)) {
		this->_DefaultSceneRoot->SetWorldLocation(this->_Destination);
		this->bIsMoving = false;
		this->Explode();
	} else {
		diff.Normalize();
		diff = diff * DeltaSeconds * this->_Speed;
		this->_DefaultSceneRoot->SetWorldLocation(location + diff);
	}
}

void	ASun::SetDestination(FVector Desto) {
	this->_Destination = Desto;
	this->_TotalTravelDistance = (Desto - this->_SpawnLocation).Length();
	FRotator rot = UKismetMathLibrary::FindLookAtRotation(this->_DefaultSceneRoot->GetComponentLocation(), this->_Destination);
	this->_DefaultSceneRoot->SetWorldRotation(rot);
}

void	ASun::Explode() {
	this->SunExploded.Broadcast(this->_DefaultSceneRoot->GetComponentLocation(), this->_Damage, this->_ExplosionRadius);
	this->Destroy();
}

bool	ASun::IsInRangeForMavenCancellation() const {
	double distanceTravelled = (this->GetActorLocation() - this->_SpawnLocation).Length();
	return ((distanceTravelled / this->_TotalTravelDistance) >= this->_MavenCancellationDistanceThreshold);
}

void	ASun::SetMavenCancellationDistanceThreshold(double Value) {
	this->_MavenCancellationDistanceThreshold = std::min(1.0, std::max(0.0, Value));
}

void	ASun::SetDamage(double Value) {
	this->_Damage = std::max(0.0, Value);
}

void	ASun::ApplyDamageToActor(AActor* TargetActor) {
	if (!TargetActor) {
		UE_LOG(LogTemp, Error, TEXT("[%s] TargetActor is null!"), __FUNCTIONW__);
	}

	UGameplayStatics::ApplyDamage(TargetActor, this->_Damage, nullptr, this, UDamageType::StaticClass());
}


double	ASun::GetDamage(double Value) const { return this->_Damage; }
double	ASun::GetMavenCancellationDistanceThreshold() const { return this->_MavenCancellationDistanceThreshold; }
