
#include "Totem.h"
#include "../FuncLib.h"

ATotem::ATotem() {
	PrimaryActorTick.bCanEverTick = true;

	this->_DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Default"));
	this->SetRootComponent(this->_DefaultSceneRoot);
}

void	ATotem::BeginPlay() {
	Super::BeginPlay();

	// HealthManager
	this->HealthManager = NewObject<UHealthManager>(this, GEN_UNAME(this));
	this->HealthManager->SetMaxHP(3750); // hardcoded too in UAbilityTotem::Init()
	this->HealthManager->SetHP(3750);
	this->HealthManager->HpEmpty.AddDynamic(this, &ATotem::TriggerDeathEvent);
}

void	ATotem::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);

	// regeneration 350 hp/s
	if (IsValid(this->HealthManager)) {
		this->HealthManager->AddHP(350 * DeltaSeconds);
	}
}

float	ATotem::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) {
	if (IsValid(this->HealthManager)) {
		this->HealthManager->RemoveHP(DamageAmount * 0.2f * 0.6f); // 80% less dmg + 40% resistance
	} else {
		UE_LOG(LogTemp, Error, TEXT("[%s] totem %s has no HealthManager"), __FUNCTIONW__, *this->GetName());
		return 0.0f;
	}

	return DamageAmount;
}
