#pragma once

// C++
#include <iostream>
#include <map>
#include <string>

// Unreal Engine
#include "CoreMinimal.h"

#include "ConfigFetcher.generated.h"

// format is key=value pairs, one per line
constexpr const char* URL_CONFIG_FILE = "https://AterOmen.github.io/remote-configs/fires-thousand-suns.ini";

typedef std::map<std::string, std::string> ConfigMap;

class ConfigFetcher
{
public:
	// all in one function
	static ConfigMap	GetConfig(const std::string Url);

	static bool	Fetch(const std::string Url, std::string& Result);
	static bool	ParseConfigData(const std::string Data, ConfigMap& Result);
	static bool	SaveConfigToFile(const std::string FilePath, const ConfigMap& Config);

protected:
private:
	ConfigFetcher();
};

UCLASS(Blueprintable)
class UConfig : public UObject
{
	GENERATED_BODY()
public:
	UConfig();

	UFUNCTION(Category = "FTS Config", BlueprintCallable)
	bool		UpdateConfig(const FString Url);
	bool		GetConfigFromCache();
	void		UseDefaultConfig();

	UFUNCTION(Category = "FTS Config", BlueprintCallable, BlueprintPure)
	FString		Get(const FString& Key) const;

protected:
private:
	FString		CacheFilePath;
	FString		ConfigUrl;
	double		FetchCooldown = 300.0; // 5 minutes
	double		FetchDate = -9999.0;
	ConfigMap	Config;
	void		_UpdateTwithchLiveStatus();
};
