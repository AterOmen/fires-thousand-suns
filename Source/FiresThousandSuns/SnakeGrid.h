
#pragma once

#include "CoreMinimal.h"
#include "Engine.h"

#include "SnakeGrid.generated.h"

#define FIntVec2_ToString(Pos) FString::Printf(TEXT("X=%d Y=%d"), Pos.X, Pos.Y)

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API USnakeGrid : public UObject // maybe AActor
{
	GENERATED_BODY()
public:
	USnakeGrid();
	UFUNCTION(Category = "SnakeGrid", BlueprintCallable)
	void		init(
		int32 GridWidth,
		int32 GridHeight,
		int32 SnakeAmount,
		int32 SnakeLength,
		TSubclassOf<AActor> SpawnActorClass,
		FVector TopLeft,
		FVector BottomRight
	);
	void		AddSnakes(uint32 Amount);
	UFUNCTION(Category = "SnakeGrid", BlueprintCallable)
	void		PlayTurn(int32 count = 1);
	void		AdvanceHead(int32 SnakeIndex, int32 Steps);
	FIntVector2	getHeadPosition(int32 SnakeIndex) const;
	bool		IsValidPosition(FIntVector2 Pos) const;
	bool		IsEmptyPosition(FIntVector2 Pos) const;
	int32		IsATargetPos(FIntVector2 Pos) const; // returns snake index or -1 if not a target
	bool		IsHeadStuck(int32 SnakeIndex) const;
	void		TurnsOverflowProtection();
	void		SpawnActorAtGridPosition(FIntVector2 Pos) const;
	UFUNCTION(Category = "SnakeGrid", BlueprintCallable)
	void		SpawnTheWholeGridFor(int32 Duration) const;
	UFUNCTION(Category = "SnakeGrid", BlueprintCallable)
	FString		ToString() const;

protected:
	TSubclassOf<AActor>	_SpawnActorClass = nullptr;
	//int32				_SpawnLifeSpan = 12 / (1 / 1); // SnakeLength / (1/SpawnRate) 
	int32				_SpawnLifeSpan = 26; // arbitrary value that match a phase of the game
	FVector				_TopLeft = FVector::ZeroVector;
	FVector				_BottomRight = FVector::ZeroVector;

	int32	_Width = 25;
	int32	_Height = 25;
	int32	_SnakeAmount = 4;
	int32	_SnakeLength = 12;

	TArray<TArray<int32>>	_Grid;
	TArray<FIntVector2>		_Heads;
	TArray<FIntVector2>		_PreviousHeadsPos;
	TArray<FIntVector2>		_TargetPos;
	int32					_CurrentTurn = 0;
private:
	FIntVector2	_GetRandomEmptyPosition() const;
	void		_UpdateTargetPositionForSnake(int32 Index);
	bool		_FindEmptyPositionAround(FIntVector2 Pos, FIntVector2& Result) const;
};
