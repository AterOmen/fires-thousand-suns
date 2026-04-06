
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"

#include "Cooldown.generated.h"

#define RESET_VALUE -999'999'999.9

/*
	Currently a copy of UCooldownTickless. Maybe we will need to add simple impl with ticks.
*/
UCLASS(Blueprintable)
class COOSYS_API UCooldown : public UObject
{
	GENERATED_BODY()
public:
	UCooldown();
	UCooldown(UObject* WorldObject);

	UFUNCTION(BlueprintCallable)
	bool	TryUse();
	UFUNCTION(BlueprintCallable)
	void	Use();
	UFUNCTION(BlueprintCallable)
	void	Reset();
	UFUNCTION(BlueprintCallable)
	bool	IsReady();
	UFUNCTION(BlueprintCallable)
	double	Remaining();
	UFUNCTION(BlueprintCallable)
	double	RemainingRelative();
	UFUNCTION(BlueprintCallable)
	void	ApplyRecoverySpeed(double Speed);

	UFUNCTION(BlueprintCallable)
	int32	GetAvailableUses();
	UFUNCTION(BlueprintCallable)
	int32	GetMaxUses() const;
	UFUNCTION(BlueprintCallable)
	void	SetMaxUses(const int32 Uses);
	UFUNCTION(BlueprintCallable)
	void	SetDuration(const double Duration);
	UFUNCTION(BlueprintCallable)
	double	GetDuration() const;
	UFUNCTION(BlueprintCallable)
	FString	ToString();

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Default", meta = (ExposeOnSpawn = "true"))
	UObject* World = nullptr;

private:
	double	_baseDuration = 1.0;
	double	_duration = 1.0;
	double	_lastUse = RESET_VALUE;
	int32	_availableUses = 1;
	int32	_maxUses = 1;
	double	_lastRecoverySpeed = -1.0;

	void	_Update();
	double	_SafeGetTimeSeconds() const;

};
