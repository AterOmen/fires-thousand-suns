#pragma once

#include "CoreMinimal.h"

#include "FpsCounter.generated.h"

constexpr int32 DEFAULT_DELTA_MOMORY_SIZE = 10;

UCLASS(Blueprintable)
class COOSYS_API UFpsCounter : public UObject
{
	GENERATED_BODY()
public:
	UFpsCounter();
	UFUNCTION(Category = "FpsCounter", BlueprintCallable)
	float	AddDelta(float DeltaTime); // returns the average FPS too
	UFUNCTION(Category = "FpsCounter", BlueprintCallable)
	float	GetAverageFPS() const;

private:
	TArray<float>	_DeltaMemory;
	int32			_counter = 0;
};
