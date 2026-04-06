
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Systems/HealthManager.h"

#include "Totem.generated.h"


UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API ATotem : public AActor
{
	GENERATED_BODY()
	
public:	
	ATotem();

	UFUNCTION(BlueprintImplementableEvent, Category = "Totem")
	void			TriggerDeathEvent();
	UFUNCTION(BlueprintCallable)
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser);

	// HealtManager
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UHealthManager* HealthManager = nullptr;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
private:
	TObjectPtr<USceneComponent> _DefaultSceneRoot;
};
