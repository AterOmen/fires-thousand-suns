#include "SnakeGrid.h"

constexpr int32 BASE_CELL = -9'999'999;

#define GO_RIGHT FIntVector2(1, 0)
#define GO_LEFT FIntVector2(-1, 0)
#define GO_UP FIntVector2(0, -1)
#define GO_DOWN FIntVector2(0, 1)

FIntVector2 SnakeDirections[4] = {
	GO_RIGHT, GO_LEFT, GO_UP, GO_DOWN
};

/*
	// FIX: need reliable way to put it on the floor. // _TopLeft.Z
	Somehow, the actual position is offseted by +100Z
	6Z is right on the floor
*/
#define TMP_OFFSET_POS_Z -94.0f

USnakeGrid::USnakeGrid() {
}

void	USnakeGrid::init(
	int32 GridWidth,
	int32 GridHeight,
	int32 SnakeAmount,
	int32 SnakeLength,
	TSubclassOf<AActor> SpawnActorClass,
	FVector TopLeft,
	FVector BottomRight
) {
	_SpawnActorClass = SpawnActorClass;
	_TopLeft = TopLeft;
	_BottomRight = BottomRight;

	_Width = GridWidth;
	_Height = GridHeight;
	_SnakeAmount = SnakeAmount;
	_SnakeLength = SnakeLength;
	_CurrentTurn = 1;

	// init grid
	_Grid.SetNum(_Height);
	for (int32 j = 0; j < _Height; j++) {
		_Grid[j].SetNum(_Width);
		for (int32 i = 0; i < _Width; i++) {
			_Grid[j][i] = BASE_CELL;
		}
	}

	AddSnakes(SnakeAmount);

	// Initialize the heads at the corners
	FIntVector2 corners[4] = {
		FIntVector2(0, 0),						// Top-left
		FIntVector2(_Width - 1, 0),				// Top-right
		FIntVector2(_Width - 1, _Height - 1),	// Bottom-right
		FIntVector2(0, _Height - 1)				// Bottom-left
	};
	for (int32 i = 0; i < _SnakeAmount && i < 4; i++) {
		_Heads[i] = corners[i];
		// 1 deterministic wave :
		//targetPos = corners[(i + 1) % 4]; // Set target position to the next corner to avoid the middle
	}

	UE_LOG(LogTemp, Log, TEXT("[%s] Initialized grid :\n%s"), __FUNCTIONW__, *ToString());
	_CurrentTurn++;
}

void		USnakeGrid::AddSnakes(uint32 Amount) {
	for (uint32 i = 0; i < Amount; i++) {
		FIntVector2 newHead = _GetRandomEmptyPosition();
		FIntVector2 newTarget = _GetRandomEmptyPosition();
		_Heads.Add(newHead);
		_PreviousHeadsPos.Add(newHead);
		_TargetPos.Add(newTarget);
		_SnakeAmount++;
		UE_LOG(LogTemp, Log, TEXT("[%s] Added new snake at %s with target %s"), __FUNCTIONW__, *FIntVec2_ToString(newHead), *FIntVec2_ToString(newTarget));
	}
}

void	USnakeGrid::PlayTurn(int32 count) {
	if (_CurrentTurn > 1'000'000) { // kind of impossible...
		TurnsOverflowProtection();
	}

	for (int32 i = 0; i < count; i++) {
		for (int32 j = 0; j < _SnakeAmount; j++) {
			AdvanceHead(j, 1);
		}
		_CurrentTurn++;
	}
}

void	USnakeGrid::AdvanceHead(int32 SnakeIndex, int32 Steps) {
	if (SnakeIndex < 0 || SnakeIndex >= _Heads.Num()) {
		return;
	}

	for (int32 step = 0; step < Steps; step++) {
		_UpdateTargetPositionForSnake(SnakeIndex);
		FIntVector2& head = _Heads[SnakeIndex];
		FIntVector2& target = _TargetPos[SnakeIndex];
		FIntVector2 dir = target - head;
		dir.X = FMath::Clamp(dir.X, -1, 1);
		dir.Y = FMath::Clamp(dir.Y, -1, 1);
		// if diagonal direction, we force horizontal or vertical
		if (dir.X * dir.Y != 0) {
			dir = FMath::RandBool() ? FIntVector2(dir.X, 0) : FIntVector2(0, dir.Y);
		}

		FIntVector2 newPos = head + dir;
		// It should always be valid, but we check just in case
		if (!IsValidPosition(newPos)) {
			UE_LOG(LogTemp, Error, TEXT("[%s] Invalid position %s for snake[%d]"), __FUNCTIONW__, *FIntVec2_ToString(newPos), SnakeIndex);
			return;
		}

		bool bSpawnActor = true;
		if (IsHeadStuck(SnakeIndex)) {
			// keep the newPos even if it is not empty, but dont spawn an actor
			//bSpawnActor = false;
		} else if (!IsEmptyPosition(newPos)) {
			// find a way around
			FIntVector2 result;
			if (_FindEmptyPositionAround(head, result)) {
				newPos = result; // Use the found empty position
			} else {
				// This should never happen as we check for stuck head before.
				UE_LOG(LogTemp, Error, TEXT("[%s] No empty position found around %s for snake[%d]"), __FUNCTIONW__, *FIntVec2_ToString(newPos), SnakeIndex);
				return; // No valid move available
			}
		}

		_Grid[newPos.Y][newPos.X] = _CurrentTurn;
		head = newPos;
		if (bSpawnActor) {
			SpawnActorAtGridPosition(newPos);
		}
	}

}

void	USnakeGrid::SpawnActorAtGridPosition(FIntVector2 Pos) const {
	if (!_SpawnActorClass) {
		UE_LOG(LogTemp, Error, TEXT("[%s] No actor class set for spawning"), __FUNCTIONW__);
		return;
	}
	if (!IsValidPosition(Pos)) {
		UE_LOG(LogTemp, Error, TEXT("[%s] Invalid position %s for spawning actor"), __FUNCTIONW__, *FIntVec2_ToString(Pos));
		return;
	}

	FVector location = _TopLeft + FVector(
		Pos.X * (_BottomRight.X - _TopLeft.X) / (_Width - 1), // -1 to have the last cell at the bottom-right corner
		Pos.Y * (_BottomRight.Y - _TopLeft.Y) / (_Height - 1),
		TMP_OFFSET_POS_Z
	);

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* spawnedActor = GetWorld()->SpawnActor<AActor>(_SpawnActorClass, location, FRotator::ZeroRotator, SpawnParams);
	if (spawnedActor) {
		spawnedActor->SetLifeSpan(_SpawnLifeSpan);
		FVector realLocation = spawnedActor->GetActorTransform().GetLocation();
	} else {
		UE_LOG(LogTemp, Error, TEXT("[%s] Failed to spawn actor at %s"), __FUNCTIONW__, *location.ToString());
	}
}

void		USnakeGrid::SpawnTheWholeGridFor(int32 Duration) const {
	if (!_SpawnActorClass) {
		UE_LOG(LogTemp, Error, TEXT("[%s] No actor class set for spawning"), __FUNCTIONW__);
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	for (int32 j = 0; j < _Height; j++) {
		for (int32 i = 0; i < _Width; i++) {
			FIntVector2 pos(i, j);
			FVector location = _TopLeft + FVector(
				pos.X * (_BottomRight.X - _TopLeft.X) / (_Width - 1), // -1 to have the last cell at the bottom-right corner
				pos.Y * (_BottomRight.Y - _TopLeft.Y) / (_Height - 1),
				TMP_OFFSET_POS_Z
			);
			AActor* spawnedActor = GetWorld()->SpawnActor<AActor>(_SpawnActorClass, location, FRotator::ZeroRotator, SpawnParams);
			if (spawnedActor) {
				spawnedActor->SetLifeSpan(Duration);
			} else {
				UE_LOG(LogTemp, Error, TEXT("[%s] Failed to spawn actor at %s"), __FUNCTIONW__, *location.ToString());
			}
		}
	}
}


FIntVector2 USnakeGrid::getHeadPosition(int32 SnakeIndex) const {
	if (SnakeIndex < 0 || SnakeIndex >= _Heads.Num()) {
		return FIntVector2(-1, -1); // invalid index
	}
	return _Heads[SnakeIndex];
}

bool	USnakeGrid::IsValidPosition(FIntVector2 Pos) const {
	return (Pos.X >= 0 && Pos.X < _Width && Pos.Y >= 0 && Pos.Y < _Height);
}

bool	USnakeGrid::IsEmptyPosition(FIntVector2 Pos) const {
	return (_Grid[Pos.Y][Pos.X] == BASE_CELL || (_CurrentTurn - _Grid[Pos.Y][Pos.X] > _SnakeLength));
}

bool	USnakeGrid::IsHeadStuck(int32 SnakeIndex) const {
	if (SnakeIndex < 0 || SnakeIndex >= _Heads.Num()) {
		return true;
	}
	FIntVector2 head = _Heads[SnakeIndex];
	for (const FIntVector2& direction : SnakeDirections) {
		FIntVector2 newPos = head + direction;
		if (!IsValidPosition(newPos)) {
			continue; // Skip invalid positions
		}
		if (IsEmptyPosition(newPos)) {
			return false; // Found a valid position to move
		}
	}
	return true; // No valid positions to move
}

// returns snake index or -1 if not a target
int32	USnakeGrid::IsATargetPos(FIntVector2 Pos) const {
	for (int32 i = 0; i < _TargetPos.Num(); i++) {
		if (_TargetPos[i] == Pos) {
			return i;
		}
	}
	return -1;
}

void	USnakeGrid::TurnsOverflowProtection() {
	int32 diff = _CurrentTurn - _SnakeLength;
	if (diff <= 0) {
		return; // too early to reset turns
	}
	UE_LOG(LogTemp, Warning, TEXT("[%s] Turns overflow protection triggered at turn %d, resetting turns by %d"), __FUNCTIONW__, _CurrentTurn, diff);

	for (int32 j = 0; j < _Height; j++) {
		for (int32 i = 0; i < _Width; i++) {
			if (_Grid[j][i] != BASE_CELL) {
				_Grid[j][i] -= diff;
			}
		}
	}
	_CurrentTurn -= diff;
}

FString		USnakeGrid::ToString() const {
	FString result = FString::Printf(TEXT("Grid %dx%d, Turn %d\n"), _Width, _Height, _CurrentTurn);
	// print each snake head position and target position
	for (int32 i = 0; i < _Heads.Num(); i++) {
		result += FString::Printf(TEXT("Snake[%d] at %s,\tTarget at %s\n"),
			i,
			*FIntVec2_ToString(_Heads[i]),
			*FIntVec2_ToString(_TargetPos[i])
		);
	}

	// print the grid header
	result += "\t";
	for (int32 i = 0; i < _Width; i++) {
		result += FString::Printf(TEXT("%d\t"), i);
	}
	result += "\n";
	for (int32 i = 0; i < _Width; i++) {
		result += "----";
	}
	result += "----\n";

	// print the grid values
	for (int32 j = 0; j < _Height; j++) {
		FString pad = j < 10 ? TEXT(" ") : TEXT("");
		result += FString::Printf(TEXT("%d%s|\t"), j, *pad);
		for (int32 i = 0; i < _Width; i++) {
			FIntVector2 pos(i, j);
			if (!IsEmptyPosition(pos)) {
				result += FString::Printf(TEXT("%d\t"), _Grid[j][i]);
			} else if (IsATargetPos(pos) != -1) {
				result += FString::Printf(TEXT("X\t"));
			} else {
				result += ".\t";
			}
		}
		result += "\n";
	}

	return result;
}

FIntVector2 USnakeGrid::_GetRandomEmptyPosition() const {
	FIntVector2 pos;
	do {
		pos.X = FMath::RandRange(0, _Width - 1);
		pos.Y = FMath::RandRange(0, _Height - 1);
	} while (!IsEmptyPosition(pos));
	return pos;
}

void	USnakeGrid::_UpdateTargetPositionForSnake(int32 index) {
	if (index < 0 || index >= _Heads.Num()) {
		return;
	}

	if (_Heads[index] == _TargetPos[index]) {
		_TargetPos[index] = _GetRandomEmptyPosition();
	}
}

bool	USnakeGrid::_FindEmptyPositionAround(FIntVector2 Pos, FIntVector2& Result) const {
	for (const FIntVector2& direction : SnakeDirections) {
		FIntVector2 newPos = Pos + direction;
		if (IsValidPosition(newPos) && IsEmptyPosition(newPos)) {
			Result = newPos;
			return true;
		}
	}
	return false;
}
