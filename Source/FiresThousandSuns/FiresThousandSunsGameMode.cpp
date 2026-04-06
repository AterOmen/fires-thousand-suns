#include "FiresThousandSunsGameMode.h"
#include "FiresThousandSunsPlayerController.h"
#include "FiresThousandSunsCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "EngineUtils.h"
#include "Math/RandomStream.h"
#include "Math/UnrealMathUtility.h"
#include "FuncLib.h"
#include "FiresThousandSunsPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "GenericPlatform/GenericPlatformMath.h"

AFiresThousandSunsGameMode::AFiresThousandSunsGameMode() {
	// use our custom classes
	PlayerControllerClass = AFiresThousandSunsPlayerController::StaticClass();
	PlayerStateClass = AFiresThousandSunsPlayerState::StaticClass();

	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT(BP_PATH_CHARACTER)); // CHECK: why static ?
	if (PlayerPawnBPClass.Class != nullptr)	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

	// set default controller to our Blueprinted controller
	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerBPClass(TEXT(BP_PATH_CONTROLLER)); // CHECK: why static ?
	if (PlayerControllerBPClass.Class != NULL) {
		PlayerControllerClass = PlayerControllerBPClass.Class;
	}
	 
	this->World = this->GetWorld();
	this->NavSys = UNavigationSystemV1::GetCurrent(this->GetWorld());
}

void AFiresThousandSunsGameMode::BeginPlay() {
	WHEREAMI(this);
}

void	AFiresThousandSunsGameMode::Init(
	UPARAM(ref) TSubclassOf<AActor> SunsActorClassFor,
	FVector MinPosition,
	FVector MaxPosition,
	FVector MinPositionDegens,
	FVector MaxPositionDegens,
	UPARAM(ref) AFiresThousandSunsCharacter* PlayerCharacter,
	UPARAM(ref) AActor* MavenActor,
	UPARAM(ref) TSubclassOf<AActor> SnakeSpawnActorClass
) {
	this->Fires_GI = Cast<UFiresThousandSunsGameInstance>(this->GetGameInstance());// must be outside of ctor
	if (UFuncLib::CheckObject(this->Fires_GI, FUNC_APPEND(" failed to get/cast game instance"))) {
		this->bIsUber = this->Fires_GI->bUberMode;
		this->bIsKrangled = this->Fires_GI->bKrangledWaves;
	}
	if (this->bIsUber) {
		this->_DamageMin = this->Uber_DamageMin;
		this->_DamageMax = this->Uber_DamageMax;
		this->_WavesPerPhase = this->Uber_WavesPerPhase;
	} else {
		this->_DamageMin = this->Normal_DamageMin;
		this->_DamageMax = this->Normal_DamageMax;
		this->_WavesPerPhase = this->Normal_WavesPerPhase;
		this->_WaitTickMax = 3;
	}

	this->Player = PlayerCharacter;
	this->SunActorClass = SunsActorClassFor;
	this->Maven = MavenActor;

	this->SnakeGrid = NewObject<USnakeGrid>(this);
	this->SnakeGrid->init(12, 12, 4, 12, SnakeSpawnActorClass, MinPositionDegens, MaxPositionDegens); // 12x12, 4 snakes of len 12, grid positions.
	// this will be used to move snakes, their lenght is ignored
	this->_SnakesMovesMax = this->bIsUber ? DEFAULT_SNAKES_LENGTH : DEFAULT_SNAKES_LENGTH * 0.75;
	if (this->bIsKrangled) {
		_SnakesMovesMax = 4;
		UE_LOG(LogTemp, Warning, TEXT("[%s] Krangled mode: setting _SnakesMovesMax to %d"), __FUNCTIONW__, _SnakesMovesMax);
	}

	this->_MinPos = MinPosition;
	this->_MaxPos = MaxPosition;

	FVector topleft = MinPosition;
	FVector bottomRight = MaxPosition;
	FVector bottomLeft = FVector(topleft.X, bottomRight.Y, topleft.Z);
	FVector topRight = FVector(bottomRight.X, topleft.Y, topleft.Z);

	this->_SidePos1[CAST_NUM(Side::left)] = topleft;
	this->_SidePos2[CAST_NUM(Side::left)] = bottomLeft;
	this->_SidePos1[CAST_NUM(Side::right)] = topRight;
	this->_SidePos2[CAST_NUM(Side::right)] = bottomRight;
	this->_SidePos1[CAST_NUM(Side::top)] = topleft;
	this->_SidePos2[CAST_NUM(Side::top)] = topRight;
	this->_SidePos1[CAST_NUM(Side::bottom)] = bottomLeft;
	this->_SidePos2[CAST_NUM(Side::bottom)] = bottomRight;

	this->_SunExplosionSoundCue = LoadObject<USoundCue>(this->GetWorld(),
		*FString("/Script/Engine.SoundCue'/Game/TopDown/Blueprints/Audio/fts-sun-explosion_Cue.fts-sun-explosion_Cue'"));
	this->_MavenCancelSoundCue = LoadObject<USoundCue>(this->GetWorld(),
		*FString("/Script/Engine.SoundCue'/Game/TopDown/Blueprints/Audio/fts-maven-cancel_Cue.fts-maven-cancel_Cue'"));
	UFuncLib::CheckObject(this->_SunExplosionSoundCue, "AFiresThousandSunsGameMode::init() Failed to load sun explosion SoundCue");
	UFuncLib::CheckObject(this->_MavenCancelSoundCue, "AFiresThousandSunsGameMode::init() Failed to load Maven cancel SoundCue");

	this->_bIsInit = true;
}

FVector	AFiresThousandSunsGameMode::PlaceBackLocationOnNavSys(FVector Location) {
	if (UFuncLib::CheckObject(this->NavSys, FString(__FUNCTION__).Append(" NavSys not found"))) {
		FNavLocation result;
		this->NavSys->ProjectPointToNavigation(Location, result);
		if (result.HasNodeRef()) {
			Location = result.Location;
		} else {
			D(FString("AFiresThousandSunsGameMode NavSys no location found"));
		}
	}
	return Location;
}

void	AFiresThousandSunsGameMode::GameTick() {
	switch (this->CurrentPhase) {
		case EGamePhase::MoveTileSnakes:
			UE_LOG(LogTemp, Display, TEXT("[%s] Phase: MoveTileSnakes"), __FUNCTIONW__);
			if (this->SnakeGrid) {
				if (this->_SnakesMoves < this->_SnakesMovesMax) {
					this->SnakeGrid->PlayTurn(1);
					this->_SnakesMoves++;
				} else {
					this->_SnakesMoves = 0;
					this->CurrentPhase = EGamePhase::SunsWaves;
				}
			} else {
				UE_LOG(LogTemp, Error, TEXT("[%s] SnakeGrid is not initialized!"), __FUNCTIONW__);
			}
			break;
		case EGamePhase::SunsWaves:
			UE_LOG(LogTemp, Display, TEXT("[%s] Phase: SunsWaves #%d"), __FUNCTIONW__, this->_WaveCounter);
			if (this->_WaveCounter < this->_WavesPerPhase) {
				this->SpawnSunsRegular();
			} else {
				this->_WaveCounter = 0;
				this->CurrentPhase = EGamePhase::WaitSunsExplode;
			}
			break;
		case EGamePhase::WaitSunsExplode:
			UE_LOG(LogTemp, Display, TEXT("[%s] Phase: WaitSunsExplode"), __FUNCTIONW__);
			if (this->_WaitCounter <= this->_WaitTickMax) {
				this->_WaitCounter++;
			} else {
				this->_PhasesSurvived++;
				this->_WaveCounter = 0;
				this->_WaitCounter = 0;
				if (this->Fires_GI->Fires_SG) {
					this->Fires_GI->Fires_SG->TryUnlockKrangledMode(this->_PhasesSurvived);
				}
				this->CurrentPhase = EGamePhase::MoveTileSnakes;
			}
			break;
		default:
			UE_LOG(LogTemp, Error, TEXT("[%s] Unknown phase %d"), __FUNCTIONW__, (int32)this->CurrentPhase);
			break;
	}
}

/*
	RBRTLBRBRBRBRTRLR	BLTBTBTLTLBRBTLTR	LRBLRTRBRBLTBLTLR	RTBLTLBLBRTBLTBTR	TRBTLBRLBTLRLBTRT
	TRBRLRLRLBLTLTLTB	BRLBTLBLRTBTRLTRT	LRBLTLBTBLTRBRTRB	RLTLBLBLRTRTRTBLR	RTLRLBTLTRBTLBRLB
	RTLRTLRBTBTBLBRLB	BRLRBLRTBRLBRLRTB	LBLTLRTRTRLRTLTLBT	LRBTBTRTBRLBRLTRTR	TRLBLRLRBTRBTRBLRB
	BLBLBRTBLBLRTBTLT	LBRBLBTBLBLBRLRLRB	LBRTBTBRTLRBLBRLR	TRBLRBRLBLTBRBTBR	LBRLRLBTRLRBT	TBTRBTLBTBLRB
*/
void	AFiresThousandSunsGameMode::SpawnSunsRegular() {
	int32	r = std::rand() % 4;
	if (r == this->_LastSpawnSideCounter) {
		r = (r + 5) % 4;
	}
	if (this->_LastSpawnSideCounter == 0) {
		this->SpawnSunsSides(Side::left, Side::right);
	} else if (this->_LastSpawnSideCounter == 1) {
		this->SpawnSunsSides(Side::right, Side::left);
	} else if (this->_LastSpawnSideCounter == 2) {
		this->SpawnSunsSides(Side::top, Side::bottom);
	} else if (this->_LastSpawnSideCounter == 3) {
		this->SpawnSunsSides(Side::bottom, Side::top);
	}
	this->_LastSpawnSideCounter = r;
}

#define OFFSET 5.0f
void	AFiresThousandSunsGameMode::SpawnSunsSides(Side Start, Side End) {
	if (!this->_bIsInit) {
		D("[Fires..GameMode] Spawn positions are not initialized. Aborting.");
		return;
	}

	this->_WaveCounter++;
	FVector offsets[4] = { // a little offsets to avoid mirrored meating suns, leading to disturbing effects for the player
		FVector(0, -OFFSET, 0),
		FVector(0, OFFSET, 0),
		FVector(-OFFSET, 0, 0),
		FVector(OFFSET, 0, 0),
	};
	int32 s = CAST_NUM(Start);
	int32 e = CAST_NUM(End);
	FVector spawn1 = this->_SidePos1[s] + offsets[s];
	FVector spawn2 = this->_SidePos2[s] + offsets[s];
	FVector sideVecSpawn = spawn2 - spawn1;
	FVector dest1 = this->_SidePos1[e] + offsets[s];
	FVector dest2 = this->_SidePos2[e] + offsets[s];
	FVector sideVecDest = dest2 - dest1;
	this->_LastSpawnSideLocation = spawn1 + 0.5 * sideVecSpawn;

	TArray<int32>	destIndex = this->_GenerateDestinationIndexArray();
	TArray<ASun*>	wave;
	wave.Reserve(this->SunsPerSide);

	FActorSpawnParameters spawnInfo;
	FRotator rotation(0.0f, 0.0f, 0.0f);
	for (int32 i = 0; i < this->SunsPerSide; i++) {
		// - 1 because we will have suns-1 "segments" with 1 sun on each sides, starting at 0
		FVector spawnPos = spawn1 + sideVecSpawn * (double(i) / (double)(this->SunsPerSide - 1));
		FVector destPos = dest1 + sideVecDest * (double(destIndex[i]) / (double)(this->SunsPerSide - 1));

		ASun* sun = Cast<ASun>(this->GetWorld()->SpawnActor<AActor>(this->SunActorClass, spawnPos, rotation, spawnInfo));
		if (UFuncLib::CheckObject(sun, FString::Printf(TEXT("[Fires..GameMode] Failed to spawn ASun %d"), i))) {
			double dmg = FMath::Lerp(this->_DamageMin, this->_DamageMax, FMath::RandRange(0.0f, 1.0f));
			sun->SetDamage(dmg);
			wave.Add(sun);
			sun->SetDestination(destPos);
			sun->bIsMoving = false;
		}
	}
	this->_SelectSunsForMavenCancellation(wave);
}

#include "DrawDebugHelpers.h"
// imperfection at the corners of the arena
FVector	AFiresThousandSunsGameMode::ClampLocationToArenaBounds(FVector HitLocation, FVector PlayerLocation) const {
	float time = 0.05f;
	HitLocation.Z = this->_MinPos.Z;// ~ player height
	FVector BoundCorrection(50, 50, 0);// because _MinPos and _MaxPos are spawn pos for suns, not actual arena bounds
	FVector clampLoc = ClampVector(HitLocation, this->_MinPos - BoundCorrection, this->_MaxPos + BoundCorrection);
	FVector clampVec = clampLoc - HitLocation;
	FVector finalIntersectionPoint = clampLoc;
	DrawDebugLine(this->Player->GetWorld(), PlayerLocation, HitLocation, FColor::Yellow, false, time);
	DrawDebugLine(this->Player->GetWorld(), HitLocation, clampLoc, FColor::Green, false, time);

	if (clampVec.SquaredLength() > 0.5f) {
		FVector clampLocDir = clampLoc - PlayerLocation;
		FVector wallDir;
		float c = 0;
		if (FGenericPlatformMath::Abs(clampVec.X) > FGenericPlatformMath::Abs(clampVec.Y)) {
			c = clampLocDir.X / clampVec.X;
			clampVec.Y = 0;
			wallDir = c * clampVec;
			c = clampVec.X / (clampVec.X - wallDir.X);
		}
		else {
			c = clampLocDir.Y / clampVec.Y;
			clampVec.X = 0;
			wallDir = c * clampVec;
			c = clampVec.Y / (clampVec.Y - wallDir.Y);
		}
		D(FString::FromInt(c*100));
		finalIntersectionPoint = FMath::Lerp(HitLocation, PlayerLocation, c);

		DrawDebugLine(this->Player->GetWorld(), PlayerLocation, PlayerLocation + wallDir, FColor::Cyan, false, time);
		//DrawDebugLine(this->Player->GetWorld(), clampLoc, playerToWall, FColor::Yellow, false, time);
		DrawDebugLine(this->Player->GetWorld(), PlayerLocation, finalIntersectionPoint, FColor::Purple, false, time, 0, 3.0f);
	}

	return finalIntersectionPoint;
}

bool	AFiresThousandSunsGameMode::IsInitDone() const { return this->_bIsInit; }
FVector	AFiresThousandSunsGameMode::GetLastSpawnSideLocation() const { return this->_LastSpawnSideLocation; }
int32	AFiresThousandSunsGameMode::GetWavesCounter() const { return this->_WaveCounter; }
int32	AFiresThousandSunsGameMode::GetPhasesSurvived() const { return this->_PhasesSurvived; }

//////////////////////////////////////// Private

TArray<int32>	AFiresThousandSunsGameMode::_GenerateDestinationIndexArray() const {
	TArray<int32>	destIndex;
	destIndex.SetNum(this->SunsPerSide);
	for (int32 i = 0; i < this->SunsPerSide; ++i) {
		destIndex[i] = i;
	}
	if (this->bIsKrangled) {
		UFuncLib::ShuffleArray<int32>(&destIndex);
	}
	return destIndex;
}

void	AFiresThousandSunsGameMode::_SelectSunsForMavenCancellation(TArray<ASun*> wave) const {
	UFuncLib::ShuffleArray<ASun*>(&wave);
	// important to do it after the suffle to not have duplicates
	for (int32 i = 0; i < this->MavenCancelledSuns; ++i) {
		(wave)[i]->bMavenCancelled = true;
		(wave)[i]->SetMavenCancellationDistanceThreshold(double(i)*0.01 + (wave)[i]->GetMavenCancellationDistanceThreshold());
	}
}

 void	AFiresThousandSunsGameMode::_GrabActorsWithTags() const {
	AActor *actor1 = nullptr;
	AActor *actor2 = nullptr;
	TActorIterator<AActor> ActorItr = TActorIterator<AActor>(this->GetWorld());

	// grab pin actors
	while (ActorItr) {
		//debug info, useful if this function is in a player controller class
		//ClientMessage(ActorItr->GetClass()->GetDesc());
		//ClientMessage(ActorItr->GetActorLocation().ToString());

		if (ActorItr->ActorHasTag("minPos")) {
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, FString::Printf(TEXT("Found actor minPos")));
			actor1 = *ActorItr;
		}
		else if (ActorItr->ActorHasTag("maxPos")) {
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, FString::Printf(TEXT("Found actor maxPos")));
			actor2 = *ActorItr;
		}

		++ActorItr;
	}

	if (!actor1 || !actor2) {
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Error: missing actor (BottomLeft or TopRight)")));
	}

}

