
#pragma once

#include "CoreMinimal.h"
#include "NavigationSystem.h"
#include "GameFramework/GameModeBase.h"

#include "Actors/Sun.h"
#include "FiresThousandSunsCharacter.h"
#include "FiresThousandSunsGameInstance.h"
#include "SnakeGrid.h"

#include "FiresThousandSunsGameMode.generated.h"

#define BP_CATEGORY			"FTS_GameMode"
#define BP_PATH_CHARACTER	"/Game/TopDown/Blueprints/BP_Character"
#define BP_PATH_CONTROLLER	"/Game/TopDown/Blueprints/BP_PlayerController"

#define DEFAULT_SNAKES_LENGTH		11

UENUM(BlueprintType)
enum class Side : uint8 {
	left = 0 UMETA(DisplayName = "left"),
	right UMETA(DisplayName = "right"),
	bottom UMETA(DisplayName = "bottom"),
	top UMETA(DisplayName = "top")
};

UENUM(BlueprintType)
enum class EGamePhase : uint8 {
	MoveTileSnakes = 0 UMETA(DisplayName = "Move tile Snakes"),
	SunsWaves UMETA(DisplayName = "Waves of suns"),
	WaitSunsExplode UMETA(DisplayName = "Wait all suns explode"),
};

UCLASS(minimalapi)
class AFiresThousandSunsGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AFiresThousandSunsGameMode();

	UFUNCTION(BlueprintCallable)
	void	Init(
		UPARAM(ref) TSubclassOf<AActor> SunsActorClassFor,
		FVector MinPosition,
		FVector MaxPosition,
		FVector MinPositionDegens,
		FVector MaxPositionDegens,
		UPARAM(ref) AFiresThousandSunsCharacter* PlayerCharacter,
		UPARAM(ref) AActor* MavenActor,
		UPARAM(ref) TSubclassOf<AActor> SnakeSpawnActorClass
	);
	UFUNCTION(BlueprintCallable)
	FVector	PlaceBackLocationOnNavSys(FVector Location);
	UFUNCTION(BlueprintCallable)
	FVector	ClampLocationToArenaBounds(FVector HitLocation, FVector PlayerLocation) const;

	UFUNCTION(BlueprintCallable)
	void	SpawnSunsRegular();
	UFUNCTION(BlueprintCallable)
	void	SpawnSunsSides(Side Start, Side End);
	UFUNCTION(BlueprintCallable)
	bool	IsInitDone() const;
	UFUNCTION(BlueprintCallable)
	FVector	GetLastSpawnSideLocation() const;
	UFUNCTION(BlueprintCallable)
	int32	GetWavesCounter() const; // for the current phase
	UFUNCTION(BlueprintCallable)
	int32	GetPhasesSurvived() const;

	// https://poedb.tw/us/The_Searing_Exarch#TheSearingExarchCleansingBoss

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	bool bIsUber = true;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	bool bIsKrangled = false;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	double	Normal_WavesDelay = 1.5;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	double	Uber_WavesDelay = 1.0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	double	Normal_DamageMin = 12264.0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	double	Normal_DamageMax = 18396.0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	double	Uber_DamageMin = 12871.0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	double	Uber_DamageMax = 19306.0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	int32	Normal_WavesPerPhase = 13;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	int32	Uber_WavesPerPhase = 17;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	int32	Normal_WavesSkippedBetweenPhases = 4;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	int32	Uber_WavesSkippedBetweenPhases = 7;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	int32	MavenCancelledSuns = 7;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	int32	SunsPerSide = 20;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	TSubclassOf<ASun>  SunActorClass;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = BP_CATEGORY)
	AFiresThousandSunsCharacter* Player = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UWorld*	World = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	AActor* Maven = nullptr;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	USnakeGrid* SnakeGrid = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	EGamePhase CurrentPhase = EGamePhase::MoveTileSnakes;
	UFUNCTION(BlueprintCallable)
	void	GameTick();
protected:
	virtual void BeginPlay();

	bool	_bIsInit = false;
	FVector	_MinPos;
	FVector	_MaxPos;
	FVector	_SidePos1[4];
	FVector	_SidePos2[4];
	FVector _LastSpawnSideLocation;
	int32	_LastSpawnSideCounter = 0;

	int32	_WavesPerPhase;
	int32	_WaveCounter = 0;
	int32	_PhasesSurvived = 0;
	int32	_WaitCounter = 0;
	int32	_WaitTickMax = 5; // 3 for normal version
	int32	_SnakesMoves = 0;
	int32	_SnakesMovesMax = DEFAULT_SNAKES_LENGTH;

	double	_DamageMin;
	double	_DamageMax;

	UNavigationSystemV1* NavSys = nullptr;
	UFiresThousandSunsGameInstance* Fires_GI = nullptr;
	USoundCue* _SunExplosionSoundCue = nullptr;
	USoundCue* _MavenCancelSoundCue = nullptr;
private:
	void	_GrabActorsWithTags() const;
	UFUNCTION(BlueprintCallable)
	void	_SelectSunsForMavenCancellation(TArray<ASun*> wave) const;
	TArray<int32> _GenerateDestinationIndexArray() const;
};
