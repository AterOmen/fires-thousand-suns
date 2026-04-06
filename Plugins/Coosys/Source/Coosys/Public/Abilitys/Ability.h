#pragma once

// Unreal Engine
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Materials/Material.h"
#include "Sound/SoundCue.h"

// Coosys
#include "Systems/Cooldown.h"
typedef int32* EffectClassPtr;
//#include "AbilityManager.h"
class UAbilityManager;

#include "Ability.generated.h"

// Any additional parameters generated during Ability activation. This class has to be inherited and specialized.
UCLASS(Blueprintable)
class COOSYS_API UGeneratedParameters : public UObject
{
	GENERATED_BODY()
public:
	UGeneratedParameters();
};

USTRUCT(BlueprintType)
struct FEffectParameters
{
	GENERATED_BODY()
//public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool		bRecheckActivatableOnActivate = false; // this is for casted (delayed) abilitys
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UWorld*		World = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	AActor*		ActorInstigator = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FVector		SpawnLocationOrSocket;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FVector		CursorHitLocation;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<AActor*>	Targets;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UGeneratedParameters* GeneratedParameters = nullptr;
};

UCLASS(Blueprintable)
class COOSYS_API UAbility : public UObject
{
	GENERATED_BODY()
public:
	UAbility();
	virtual void	PostInitProperties() override;

	UFUNCTION(BlueprintCallable)
	bool			TryActivate(FEffectParameters Parameters);// not a ref, this is intentional
	UFUNCTION(BlueprintCallable)
	virtual bool	IsActivatable(FEffectParameters& Parameters);
	UFUNCTION(BlueprintCallable)
	bool			StartCasting(FEffectParameters& Parameters);
	UFUNCTION(BlueprintCallable)
	virtual bool	Activate(FEffectParameters& Parameters);

	void			SetNewMaterial(UObject* Outer, const FString MatPath);
	virtual void	updateModifiersText();
	void			DebugMaterial() const;

	template <class T>
	T*				PrepareGeneratedParameters(UGeneratedParameters* GeneratedParameters) {
		T* GenParams = Cast<T>(GeneratedParameters);
		if (GenParams) {
			//UE_LOG(LogTemp, Warning, TEXT("[%s] Using existing GeneratedParameters object of type %s"),
			//	__FUNCTIONW__,
			//	*GenParams->GetClass()->GetName()
			//);
		} else {
			GenParams = NewObject<T>(this, MakeUniqueObjectName(this, this->StaticClass(), FName()));
			if (!GenParams) {
				UE_LOG(LogTemp, Error, TEXT("[%s] Failed to create GeneratedParameters object."), __FUNCTIONW__);
				return nullptr;
			}
		}

		return GenParams;
	}

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UCooldown*	Cooldown = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UCooldown*	CastTime = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool		bIsInstant = true;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UMaterial*	IconMaterial = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	USoundCue* ActivationSuccessSoundCue = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	USoundCue*	ActivationFailedSoundCue = nullptr;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString			TooltipName = "Ability";
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString			Description = "Ability Description";
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString			Modifiers = "Ability Modifiers";

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UAbilityManager* AbilityManager = nullptr; // TMP
private:
};
