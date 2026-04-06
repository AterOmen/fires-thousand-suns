#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Slider.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"

#include "SettingsAudio.generated.h"

UCLASS(Blueprintable)
class COOSYS_API USettingsAudio : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	SetDefaultVolumes();
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	SetAllVolumes(float Master, float Effects, float Music, float Dialogues, float Ambient);

	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	SetAllSlidersStyle(const FSliderStyle& NewStyle);

	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	LinkMasterVolumeSoundClass(USoundClass* Sound);
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	LinkEffectsVolumeSoundClass(USoundClass* Sound);
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	LinkMusicVolumeSoundClass(USoundClass* Sound);
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	LinkDialoguesVolumeSoundClass(USoundClass* Sound);
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	LinkAmbientVolumeSoundClass(USoundClass* Sound);


	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	SetMasterVolume(float Value) const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	SetEffectsVolume(float Value) const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	SetMusicVolume(float Value) const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	SetDialoguesVolume(float Value) const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	SetAmbientVolume(float Value) const;

	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	UpdateMasterVolume(float Value) const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	UpdateEffectsVolume(float Value) const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	UpdateMusicVolume(float Value) const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	UpdateDialoguesVolume(float Value) const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	void	UpdateAmbientVolume(float Value) const;

	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	float	GetMasterVolumeValue() const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	float	GetEffectsVolumeValue() const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	float	GetMusicVolumeValue() const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	float	GetDialoguesVolumeValue() const;
	UFUNCTION(Category = "SettingsAudio", BlueprintCallable)
	float	GetAmbientVolumeValue() const;

	UPROPERTY(Category = "SettingsAudio", BlueprintReadWrite, EditAnywhere)
	USoundMix* SoundMix = nullptr;
	UPROPERTY(Category = "SettingsAudio", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	USlider* MasterVolumeSlider;
	UPROPERTY(Category = "SettingsAudio", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	USlider* EffectsVolumeSlider;
	UPROPERTY(Category = "SettingsAudio", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	USlider* MusicVolumeSlider;
	UPROPERTY(Category = "SettingsAudio", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	USlider* DialoguesVolumeSlider;
	UPROPERTY(Category = "SettingsAudio", BlueprintReadWrite, EditAnywhere, meta = (BindWidget))
	USlider* AmbientVolumeSlider;
protected:
	virtual void NativeConstruct() override;
	void	_LinkSliderToFunc(USlider* Slider, const FName& FuncName);
	USoundClass* _MasterSound = nullptr;
	USoundClass* _EffectsSound = nullptr;
	USoundClass* _MusicSound = nullptr;
	USoundClass* _DialoguesSound = nullptr;
	USoundClass* _AmbientSound = nullptr;
};
