#pragma once

#include "CoreMinimal.h"
#include "Engine.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"

#include "../FiresThousandSunsPlayerState.h"
#include "../Buffs/DebuffDamageOverTime.h"


#include "TriggerTile.generated.h"

UCLASS()
class ATriggerTile : public AActor
{
    GENERATED_BODY()

public:
    ATriggerTile();

protected:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "TriggerTile")
    UBoxComponent* _TriggerBox;

    virtual void BeginPlay() override;

    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void HandleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
private:
	AFiresThousandSunsPlayerState* _TargetPlayerState = nullptr;
};
