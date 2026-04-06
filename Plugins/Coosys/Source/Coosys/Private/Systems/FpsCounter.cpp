#include "Systems/FpsCounter.h"

#include "CoreMinimal.h"
#include "Math/UnrealMathUtility.h"

UFpsCounter::UFpsCounter() {
	_DeltaMemory.SetNum(10);
	for (int32 i = 0; i < _DeltaMemory.Num(); ++i) {
		_DeltaMemory[i] = 1.0f / 60.0f;
	}
}

float UFpsCounter::AddDelta(float DeltaTime) {
	if (DeltaTime <= 0.0f) {
		//return GetAverageFPS();
		return -1.0f;
	}

	_DeltaMemory[_counter] = DeltaTime;
	_counter = (_counter + 1) % _DeltaMemory.Num();

	return GetAverageFPS();
}

float UFpsCounter::GetAverageFPS() const {
	float sum = 0;
	for (float delta : _DeltaMemory) {
		sum += delta;
	}
	return _DeltaMemory.Num() / sum;
}
