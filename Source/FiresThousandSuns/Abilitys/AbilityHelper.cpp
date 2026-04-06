#include "AbilityHelper.h"

#include "AbilityFlameDash.h"
#include "AbilityMoltenShell.h"
#include "AbilityTotem.h"
#include "LifeFlask.h"
#include "../FuncLib.h"

void	UAbilityHelper::PopulateAbilityManager(UAbilityManager* Manager, UObject* Outer) {
	auto FlameDash = NewObject<UAbilityFlameDash>(Outer, GEN_UNAME(Outer));
	auto Steelskin = NewObject<UAbilitySteelskin>(Outer, GEN_UNAME(Outer));
	auto MoltenShell = NewObject<UAbilityMoltenShell>(Outer, GEN_UNAME(Outer));
	auto VaalMoltenShell = NewObject<UAbilityVaalMoltenShell>(Outer, GEN_UNAME(Outer));
	auto Totem = NewObject<UAbilityTotem>(Outer, GEN_UNAME(Outer));
	Totem->Init(); // required...

	// shieldCharge // /Script/Engine.Material'/Game/LevelPrototyping/Materials/shield-bash_100x100_UIMat.shield-bash_100x100_UIMat'

	Manager->SetAbilityAmount(6);
	Manager->SetAbility(0, nullptr); // used as a 'slot clearer'
	Manager->SetAbility(1, FlameDash);
	Manager->SetAbility(2, Steelskin);
	Manager->SetAbility(3, MoltenShell);
	Manager->SetAbility(4, VaalMoltenShell);
	Manager->SetAbility(5, Totem);
}

void	UAbilityHelper::PopulateFlaskManager(UAbilityManager* Manager, UObject* Outer) {
	auto LifeFlask = NewObject<ULifeFlask>(Outer, GEN_UNAME(Outer));
	auto LifeFlaskQuenching = NewObject<ULifeFlaskQuenching>(Outer, GEN_UNAME(Outer));
	auto RubyFlask = NewObject<URubyFlask>(Outer, GEN_UNAME(Outer));
	auto RubyFlaskQuenching = NewObject<URubyFlaskQuenching>(Outer, GEN_UNAME(Outer));

	Manager->SetAbilityAmount(5);
	Manager->SetAbility(0, nullptr); // used as a 'slot clearer'
	Manager->SetAbility(1, LifeFlask);
	Manager->SetAbility(2, LifeFlaskQuenching);
	Manager->SetAbility(3, RubyFlask);
	Manager->SetAbility(4, RubyFlaskQuenching);
}
