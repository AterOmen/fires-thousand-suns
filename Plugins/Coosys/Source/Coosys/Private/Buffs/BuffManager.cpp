
#include "Buffs/BuffManager.h"

constexpr int32 UNREAL_ENUM_MAX_MEMBER_COUNT = 256;

UBuffManager::UBuffManager() {
	PrimaryComponentTick.bCanEverTick = false;
}

void UBuffManager::BeginPlay() {
	Super::BeginPlay();
}

void UBuffManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) {
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void	UBuffManager::AddBuff(ABuff* Buff) {
	auto previousBuff = this->GetBuffByClass(Buff->GetClass(), true);
	if (!previousBuff) {
		this->_buffs.Add(Buff);
		//UE_LOG(LogTemp, Warning, TEXT("[%s] Adding new buff: %s | class name: %s"), __FUNCTIONW__, *Buff->GetName(), *Buff->GetClass()->GetName());
	} else {
		//UE_LOG(LogTemp, Warning, TEXT("[%s] Destroying existing buff: %s | class name: %s"), __FUNCTIONW__, *previousBuff->GetName(), *previousBuff->GetClass()->GetName());
		previousBuff->Destroy(); // ie replace/refresh

		// merging with one of these:
		this->_buffs.Add(Buff);
		// this->Absorb(Buff);
		// this->Stack(Buff); // list ?
		/*
			a buff can be stronger than another one but expire sooner
			we need to stack them, and display only the strongest at the current time
			use overloading of operator> : Buff1 > Buff2 to compare them
			can be tricky if Buff1 and Buff2 dont have the same duration, eg bigger buff with shorter duration
				- need to recheck active buffs when one expires
		*/
	}
	this->OnBuffAdded.Broadcast(Buff);
}

void	UBuffManager::RemoveBuff(ABuff* Buff) {
	int32 rem = this->_buffs.RemoveSwap(Buff);
	//ABuff* previousBuff = this->GetBuffByClass(Buff->GetClass(), true);
	if (!rem) {
		// will happen if AddBuff() replaced an existing buff in GetBuffByClass()
	} else {
		// unmerging with one of these:
		// this->Absorb(Buff); // noneed, original buff was absorbed and a special EndPlay/destruction should have been called
		// this->UnStack(Buff); // list ?
	}
}

ABuff* UBuffManager::GetBuffByClass(TSubclassOf<ABuff> BuffClass, bool bRemoveFromArray) {
	/*
		// FIX: bad design, _buffs could contain multiple buffs of the same class. Only the first one would be returned.
		Currently, it is not the case, but it could change in the future.

		GetAllBuffsByClass()
		this->_buffs.RemoveAll([](ABuff* buff) {
			return buff && buff->IsA(BuffClass);
		});
	*/

	for (ABuff* buff : this->_buffs) {
		if (buff && buff->IsA(BuffClass)) {
			if (bRemoveFromArray) {
				//UE_LOG(LogTemp, Warning, TEXT("[%s] Removing buff: %s | class name: %s"), __FUNCTIONW__, *buff->GetName(), *buff->GetClass()->GetName());
				this->_buffs.RemoveSwap(buff);
			}
			return buff;
		}
	}
	return nullptr;
}
