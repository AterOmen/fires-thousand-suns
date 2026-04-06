#pragma once

#include "CoreMinimal.h"

DECLARE_LOG_CATEGORY_EXTERN(LogFiresThousandSuns, Log, All);

/*
	TODO: check actors useless tick(). PrimaryComponentTick.bCanEverTick PrimaryComponentTick.SetTickFunctionEnable(true)


	meta:
		- Feedback google form
	Steam:
		- Player statistics via Steam stats (see cakez77)
	Unreal :
		- review collision channel with mouse click : se BP_PlayerController and "ClickCollisionChannel" 
			-> this might be the reason why we had hard time with floor/totems/invisible walls
		- FPS support for Windows/Nvidia/AMD
		- C++ : UPARAM(ref) for parameters needing it
	Coosys :
		- HealthWidget
			? make HealthManager an actor component
		- BuffWidget
		- BP W_SettingsControls -> C++
		- Settings Widgets :
			- Keybindings
	FTS :
		- prcheck
		Editor:
			fix : The BP_Character is present in Intro and MainMenu levels
		GameFeatures :
			- vaal arctic armor
			- visual clutter to match GGG vision
				- better sun explosion
				- maven sphere particles
			~ player death sound
		Graphics and UI :
			- settings for windowed/fullscreen/borderless, and display screen
			- UI background for arena
			- custom mouse cursor
			- a model for the player character and maven
			- help panel :
				- add red orange greed safezones image
				- tiles mecha and effects
				- suns mecha and effects
				- waves explanation
			~ vertical mainmenu with auto-hide/show animation (option to lock it)
			~ News Panel : pull a web page from pages.github.io
			- apparently, all the Cooldown are updated constantly, probably for UI, check if we can optimize this. UI-tick 20fps ?
			- Better Maven hairs... 
			- visual/audio feedbacks :
				- weblinks in case it doesn't open (need fix clipboard)
				- save button in settings
		Bugs & Fix :
			- review World in Cooldown and FEffectParameters, see cooking errors
			- check Editor warnings and errors in play/cooking/package
		Refactos :
			- check all UPROPERTY(EditAnywhere/EditDefaultsOnly), especialy the meta = (BindWidget). Lots have it but dont need it.
				- review custom class setter that can be set in BP defaults, everything that is created in cpp with a BP class.
					ex: AbilitySlot tooltip, suns, etc...
			- IconMaterial : make a .h with all paths as #define ?
			- review includes paths, eg "Coosys/Buffs/..." instead of "Buffs/..."
			~ Abilities : instigator/targets/parameters system : PlayerState should not be a target, it should not own the BuffManager
				-> All of this works because it's a solo game with only one player and no NPCs.
			~ Cooldown: abandon the old system (do tick)
			~ PLayerState -> StatsActorComponent AND/OR unreal's GAS : abilities, buffs, attriutes...
			- Actors pooling: suns and tiles
			- review logging (make a logger Class / or a macro)
				- FuncLib::CheckObject()
				- GEngine->AddOnScreenDebugMessage()
				- UE_LOG() : choose the right verbosity
				~ UOBject and derived classes : check validity with IsValid() or refactorized CheckObject()
			- rename all events to onEventName
			- change script bindings to envent.AddDynamic(this, &ThisClass::EventName)
			- refacto BP / c++
			- refacto GI GM SG interactions
			- refacto inputs: migrate in PlayerController
			- refacto GetXByClass() with Template to avoid casting
		Considerations :
			~ click on a buff icon to remove it. LMG or LMB
			~ easter egg: special sun mario star 
			~ localization (only for training purpose): 
				- use the unreal localization system, .po files, dashboard
			~ avoid spawning totems on the same spot
			~ Abilitys -> Abilities
			~ trade message (with fish312/CONCESOHO ref ?)
			~ infos message (quin is the first to enter fetid pool, ben is the first to kill, carn is the first to hit lv100, the realm is shutting down in 1min
		Refused :


	cast time :
		some skills are instant and will not register for the casting
		other skills will start a delayed action that locks the player, can only have 1

		cast cancel: the delayed action has a time window where it cannot be cancelled anymore
		determine what can be cancelled by what:
			- skills can be cancelled by player movement
			? skills can be cancelled by another skill
		anim cancel: same thing, but the action isn't cancelled, only the lock
		skill queue ? max amount, or max cumulated cast time, or both
*/
