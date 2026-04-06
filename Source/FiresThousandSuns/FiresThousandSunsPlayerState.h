
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"

#include "Systems/HealthManager.h"
#include "Buffs/BuffManager.h"
#include "Abilitys/AbilityManager.h"
#include "Abilitys/AbilityTotem.h"

#include "FiresThousandSunsPlayerState.generated.h"

// CHECK see FJsonObjectConverter
USTRUCT(BlueprintType)
struct FPlayerStatistics
{
	GENERATED_BODY()
	//public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32	MovementSpeed = 40;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32	Life = 6000;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32	LifeRegeneration = 200;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32	FireResistance = 75;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32	SpellSuppressionChance = 100;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32	SpellSuppressionEffect = 50;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32	FortifyEffect = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32	MaxTotems = 3;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool	bMultipleTotems = true;
};

inline bool	operator==(const FPlayerStatistics& lhs, const FPlayerStatistics& rhs) {
	bool res = (
		(lhs.MovementSpeed == rhs.MovementSpeed)
		&& (lhs.Life == rhs.Life)
		&& (lhs.LifeRegeneration == rhs.LifeRegeneration)
		&& (lhs.FireResistance == rhs.FireResistance)
		//&& (lhs.SpellSuppressionChance == rhs.SpellSuppressionChance)
		//&& (lhs.SpellSuppressionEffect == rhs.SpellSuppressionEffect)
		&& (lhs.FortifyEffect == rhs.FortifyEffect)
		&& (lhs.MaxTotems == rhs.MaxTotems)
		&& (lhs.bMultipleTotems == rhs.bMultipleTotems)
		);
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString(__func__).Append(res ? " True" : " False"));
	return res;
}
inline bool operator!=(const FPlayerStatistics& lhs, const FPlayerStatistics& rhs) { return !(lhs == rhs); }


UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API AFiresThousandSunsPlayerState : public APlayerState
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	static void	PrintStatistics(const FPlayerStatistics& Stats);
	AFiresThousandSunsPlayerState();

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FPlayerStatistics	PlayerStatistics;

	// HealtManager
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UHealthManager* HealthManager = nullptr;
	UFUNCTION(BlueprintCallable)
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser);
	void	ApplyLifeRegeneration(float DeltaTime);
	void	ApplyTilesDamage(float DeltaTime);
	void	ApplyBuffs(float DeltaTime); // also debuffs
	void	IncrementSteppedOnATile();
	void	DecrementSteppedOnATile();

	// Cooldown recovery speed
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float	BonusCooldownRecoverySpeed = 0.0f;
	UFUNCTION(BlueprintCallable)
	void	AddBonusCooldownRecoverySpeed(float value);
	UFUNCTION(BlueprintCallable)
	void	RemoveBonusCooldownRecoverySpeed(float value);

	// Abilitys
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UAbilityManager* AbilityManager = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<AActor*>	activeTotems;
	UFUNCTION(BlueprintCallable)
	void	RegisterTotem(AActor* Totem);
	UFUNCTION(BlueprintCallable)
	void	UnregisterTotem(AActor* Totem);

	// Flask
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UAbilityManager* FlaskManager = nullptr;

	// Buffs component
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UBuffManager* BuffManager = nullptr;

	// Cannot regenerate life counter
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32		SteppedOnATile = 0;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool	bIsDead = false;

protected:
	void	_InitPreBeginPlay();
	void	_InitPostBeginPlay();
	void	_ApplyOnHitEffects(float BaseDamage);
	double	_ApplyMitigation(double damage) const;
	double	_ApplyHitMitigation(double damage) const;
	double	_ApplyDotMitigation(double damage) const;
	double	_ApplyGuardSkills(double damage) const;
	void	_ApplyBonusCooldownRecoverySpeed() const;
	virtual void BeginPlay();
private:
};
