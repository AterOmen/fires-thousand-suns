
#include "UI/Settings/SettingsVideo.h"
#include "RHI.h"
//#include "Kismet/GameplayStatics.h"
//#include "GenericPlatform/GenericApplication.h"
//#include "Framework/Application/SlateApplication.h"

constexpr int32 DEFAULT_MAX_FPS = 60;
constexpr int32 LOWEST_MAX_FPS = 10;

void USettingsVideo::NativeConstruct() {
	Super::NativeConstruct();
	Init();
}

void	USettingsVideo::Init() {
	UE_LOG(LogTemp, Log, TEXT("[%s] Initializing..."), __FUNCTIONW__);

	if (TextFramerate) {
		auto maxFPS = GetMaxFramerate();
		if (maxFPS <= 0) {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Invalid max framerate: %d, setting to default: %d"), __FUNCTIONW__, maxFPS, DEFAULT_MAX_FPS);
			maxFPS = DEFAULT_MAX_FPS;
		}
		SetMaxFramerate(maxFPS);
		const auto appliedFPS = GetMaxFramerate();
		if (appliedFPS != maxFPS) {
			UE_LOG(LogTemp, Warning, TEXT("[%s] Applied max framerate does not match requested: %d != %d"), __FUNCTIONW__, appliedFPS, maxFPS);
		}

		TextFramerate->OnTextChanged.AddDynamic(this, &USettingsVideo::OnTextChanged);
		TextFramerate->OnTextCommitted.AddDynamic(this, &USettingsVideo::OnTextCommitted);
		UE_LOG(LogTemp, Log, TEXT("[%s] TextFramerate binded and initialized with value: %d"), __FUNCTIONW__, maxFPS);
	}

	if (GPUName) {
		GPUName->SetText(FText::FromString(GRHIAdapterName));
		UE_LOG(LogTemp, Log, TEXT("[%s] GPUName initialized with value: %s"), __FUNCTIONW__, *GRHIAdapterName);
	}

}

void	USettingsVideo::SetDefaultMaxFramerate() {
	if (GEngine) {
		const int32 maxFPS = GEngine->GetMaxFPS();
		SetMaxFramerate(maxFPS > 0 ? maxFPS : DEFAULT_MAX_FPS);
	}
}

void	USettingsVideo::SetMaxFramerate(int32 Framerate) {
	if (GEngine) {
		if (Framerate == 0) {
			// avoid infinite fps cap
			Framerate = DEFAULT_MAX_FPS;
			UE_LOG(LogTemp, Warning, TEXT("[%s] Framerate was 0 (Inf), setting to default: %d"), __FUNCTIONW__, DEFAULT_MAX_FPS);
		}
		UE_LOG(LogTemp, Warning, TEXT("[%s] Setting max framerate to: %d"), __FUNCTIONW__, Framerate);
		GEngine->SetMaxFPS(std::max(LOWEST_MAX_FPS, Framerate));
		TextFramerate->SetText(FText::FromString(FString::Printf(TEXT("%d"), GetMaxFramerate())));
	} else {
		UE_LOG(LogTemp, Warning, TEXT("[%s] GEngine is null! Cannot set max framerate."), __FUNCTIONW__);
	}
}

void USettingsVideo::OnTextChanged(const FText& Text) {
	FString Input = Text.ToString();
	FString Filtered;

	auto count = 0;
	for (TCHAR Char : Input) {
		if (FChar::IsDigit(Char) && count < 3) {
			Filtered.AppendChar(Char);
			count++;
		}
	}

	if (Input != Filtered) {
		TextFramerate->SetText(FText::FromString(Filtered));
	}
}

void	USettingsVideo::OnTextCommitted(const FText& Text, ETextCommit::Type CommitMethod) {
	//UE_LOG(LogTemp, Warning, TEXT("[%s] Text committed: %s, CommitMethod: %d"), __FUNCTIONW__, *Text.ToString(), static_cast<int32>(CommitMethod));
	if (CommitMethod == ETextCommit::OnUserMovedFocus || CommitMethod == ETextCommit::OnCleared) {
		float fps = FCString::Atoi(*Text.ToString());
		if (fps >= LOWEST_MAX_FPS) {
			SetMaxFramerate(fps);
		} else {
			SetMaxFramerate(LOWEST_MAX_FPS);
		}
	}
}

int32	USettingsVideo::GetMaxFramerate() const {
	return GEngine ? GEngine->GetMaxFPS() : -1;
}

void	USettingsVideo::PrintMonitorInfo() const {
	if (!GEngine || !GEngine->GameViewport) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] GEngine or GameViewport is null!"), __FUNCTIONW__);
		return;
	}
	FViewport* Viewport = GEngine->GameViewport->Viewport;
	if (!Viewport) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Viewport is null!"), __FUNCTIONW__);
		return;
	}

	const FIntPoint Size = Viewport->GetSizeXY();
	FDisplayMetrics DisplayMetrics;
	FDisplayMetrics::RebuildDisplayMetrics(DisplayMetrics);

	UE_LOG(LogTemp, Log, TEXT("Monitor infos: \nsize: %dx%d"), Size.X, Size.Y);

	for (const FMonitorInfo& Monitor : DisplayMetrics.MonitorInfo) {
		auto maxRes = Monitor.MaxResolution;
		auto rect = Monitor.DisplayRect;
		auto rectWorkArea = Monitor.WorkArea;

		UE_LOG(LogTemp, Log, TEXT(
			"Monitor %s:\n"
			"\tbIsPrimary:\t%s\n"
			"\tID:\t%s\n"
			"\tNative Width:\t%d\n"
			"\tNative Height:\t%d\n"
			"\tMax Resolution:\t(%d, %d)\n"
			"\tDPI:\t%d\n"
			"\tRect:\t(%d, %d, %d, %d)\n"
			"\tWork Area:\t(%d, %d, %d, %d)\n"
		),
			*Monitor.Name,
			Monitor.bIsPrimary ? TEXT("true") : TEXT("false"),
			*Monitor.ID,
			Monitor.NativeWidth,
			Monitor.NativeHeight,
			maxRes.X, maxRes.Y,
			Monitor.DPI,
			rect.Left, rect.Top, rect.Right, rect.Bottom,
			rectWorkArea.Left, rectWorkArea.Top, rectWorkArea.Right, rectWorkArea.Bottom
		);
	}
}
