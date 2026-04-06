
#pragma once

// Unreal Engine
#include "CoreMinimal.h"
#include "Engine.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameFramework/Pawn.h"
#include "NavigationSystem.h"
#include "AI/Navigation/NavigationTypes.h"

// FTS
#include "FiresThousandSunsGameInstance.h"

#include "FuncLib.generated.h"

#define PATH_LOGFILE_RUNTIMEERRORS	"runtime-errors.log"

#define CAST_NUM(x)	static_cast<int>(x)

constexpr const wchar_t* GetFileName(const wchar_t* path) {
	const wchar_t* filename = path;
	for (const wchar_t* p = path; *p; ++p) {
		if (*p == L'/' || *p == L'\\')
			filename = p + 1;
	}
	return filename;
}
#define __FILENAMEW__ (GetFileName(__FILEW__))
#define LOG(Verbosity, Format, ...) \
    UE_LOG(LogTemp, Verbosity, TEXT("[%s:%d] [%s] ") Format, __FILENAMEW__, __LINE__, __FUNCTIONW__, ##__VA_ARGS__)


#define D_(x)			x
#define D(x)			if (GEngine){GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, x);}
#define DCOL(c, x)		if (GEngine){GEngine->AddOnScreenDebugMessage(-1, 5.0f, c, x);}
#define DKEY(k, x)		if (GEngine){GEngine->AddOnScreenDebugMessage((int32)(int64)(k), 5.0f, FColor::Yellow, x);}
#define WHEREAMI(k)		DKEY(k, FString(__FUNCTIONW__))
#define FUNC_APPEND(x)	FString(__FUNCTIONW__).Append(x)

#define GEN_UNAME(x) MakeUniqueObjectName(x, x->StaticClass(), FName())

UCLASS(Blueprintable)
class FIRESTHOUSANDSUNS_API UFuncLib : public UBlueprintFunctionLibrary
{  
	GENERATED_BODY()
public:
	//UPROPERTY(BlueprintReadWrite, EditAnywhere)
	static UFiresThousandSunsGameInstance* Fires_GI;
	static FString LogFile;

	UFUNCTION(Category = "FuncLib", BlueprintCallable, BlueprintPure)
	static FString GetActiveGPUName();
	UFUNCTION(Category = "FuncLib", BlueprintCallable)
	static void SaveThumbnail(FString ObjectPath, FString OutputPath);
	UFUNCTION(Category = "FuncLib", BlueprintCallable)
	static bool	CheckObject(UObject* obj, FString ErrorMsg);
	static FNavLocation FindClosestNavSysPoint(UPARAM(REF) UNavigationSystemV1* NavSys, FVector TargetDest, FVector InstigatorLocation, int32 Steps);
	UFUNCTION(Category = "FuncLib", BlueprintCallable)
	static void	CopyToClipboard(FString Input);
	UFUNCTION(Category = "FuncLib", BlueprintCallable)
	static FString	GetFromClipboard();
	UFUNCTION(Category = "FuncLib", BlueprintCallable, BlueprintPure)
	static FString	GetLogFilePath();
	UFUNCTION(Category = "FuncLib", BlueprintCallable, BlueprintPure)
	static FString	GetDirPaths();

	UFUNCTION(Category = "FuncLib", BlueprintCallable, BlueprintPure)
	static bool		IsWindows11_OrGreater();
	UFUNCTION(Category = "FuncLib", BlueprintCallable, BlueprintPure)
	static bool		IsWindows10();

	template<typename T>
	static void	ShuffleArray(TArray<T>* arr) {
		FRandomStream RandomStream;
		RandomStream.GenerateNewSeed();
		int32 len = arr->Num();

		for (int32 i = 0; i < len; ++i) {
			int32 SwapIdx = RandomStream.RandRange(i, len - 1);
			arr->Swap(i, SwapIdx);
		}
	}

	static AActor* SafeSpawnActor(
		UWorld* TheWorld,
		UClass* ActorClass,
		const FVector Loc = FVector::ZeroVector,
		const FRotator Rot = FRotator::ZeroRotator,
		//const bool		bNoCollisionFail = true,
		AActor* Owner = nullptr,
		APawn* Instigator = nullptr
	);
};
