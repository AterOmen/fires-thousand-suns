
#pragma once

#include "CoreMinimal.h"
#include "Engine.h"

#include "Abilitys/AbilityManager.h"

#include "AbilityHelper.generated.h"

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API UAbilityHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UAbilityHelper() {}

	static void	PopulateAbilityManager(UAbilityManager* Manager, UObject* Outer);
	static void	PopulateFlaskManager(UAbilityManager* Manager, UObject* Outer);
private:
};
