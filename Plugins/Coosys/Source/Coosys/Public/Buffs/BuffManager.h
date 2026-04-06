
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Buffs/Buff.h"

#include "BuffManager.generated.h"

UDELEGATE(BlueprintCallable)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBuffAdded, ABuff*, Buff);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COOSYS_API UBuffManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	UBuffManager();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void	AddBuff(ABuff* Buff);
	UFUNCTION(BlueprintCallable)
	void	RemoveBuff(ABuff* Buff);
	UFUNCTION(BlueprintCallable)
	ABuff* GetBuffByClass(TSubclassOf<ABuff> BuffClass, bool bRemoveFromArray = false);

	UPROPERTY(BlueprintAssignable, EditDefaultsOnly)
	FBuffAdded	OnBuffAdded;

protected:
	virtual void BeginPlay() override;
private:
	TArray<ABuff*>	_buffs;
};
