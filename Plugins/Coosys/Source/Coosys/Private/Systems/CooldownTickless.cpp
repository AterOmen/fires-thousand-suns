#include "Systems/CooldownTickless.h"
#include "Kismet/GameplayStatics.h"

UCooldownTickless::UCooldownTickless() {}
UCooldownTickless::UCooldownTickless(UObject* WorldObject) : World(WorldObject) {}

bool	UCooldownTickless::TryUse() {
	this->_Update();
	if (this->_availableUses > 0) {
		this->Use();
		return true;
	} else {
		return false;
	}
}

void	UCooldownTickless::Use() {
	this->_Update();
	if (this->_availableUses == this->_maxUses) {
		this->_lastUse = this->_SafeGetTimeSeconds();
	}
	this->_availableUses = std::max(0, this->_availableUses - 1); // should go negative if forced ?
}

void	UCooldownTickless::Reset() {
	this->_availableUses = this->_maxUses;
	this->_lastUse = RESET_VALUE_TICKLESS;
}


void	UCooldownTickless::_Update() {
	if (this->_availableUses < this->_maxUses) {
		double timeSeconds = this->_SafeGetTimeSeconds();
		if (this->_duration == 0.0) {
			this->_availableUses = this->_maxUses;
			this->_lastUse = timeSeconds;
		} else {
			double availableUsesToAdd = (timeSeconds - this->_lastUse) / this->_duration; // could overflow if duration is really small...
			if ((int32)availableUsesToAdd >= 1) {
				this->_availableUses = std::min(this->_maxUses, this->_availableUses + (int32)availableUsesToAdd);
				this->_lastUse = timeSeconds;
			}
		}
	}
}

bool	UCooldownTickless::IsReady() {
	this->_Update();
	return (this->_availableUses > 0);
}

// seconds
double	UCooldownTickless::Remaining() {
	this->_Update();
	if (this->_availableUses < this->_maxUses) {
		return std::max(0.0, this->_duration - (this->_SafeGetTimeSeconds() - this->_lastUse));
	} else if (this->_maxUses == 0) {
		return this->_duration; // no uses, so always on cooldown. Used for cast times to trigger animations.
	} else {
		return 0.0;
	}
}

// percent normalized [0:1]
double	UCooldownTickless::RemainingRelative() {
	if (this->_duration == 0.0) {
		return 0.0;
	} else {
		return (this->Remaining() / this->_duration);
	}
}

int32	UCooldownTickless::GetAvailableUses() {
	this->_Update();
	return this->_availableUses;
}

int32	UCooldownTickless::GetMaxUses() const {
	return this->_maxUses;
}
void	UCooldownTickless::SetMaxUses(const int32 Uses) {
	this->_maxUses = std::max(0, Uses);
	if (this->_availableUses > this->_maxUses) {
		this->_availableUses = this->_maxUses;
	}
}

void	UCooldownTickless::SetDuration(const double Duration) {
	this->_duration = std::max(0.0, Duration);
}

double	UCooldownTickless::GetDuration() const {
	return this->_duration;
}

FString	UCooldownTickless::ToString() {
	this->_Update();
	return FString::Printf(TEXT("%d/%d "),
		this->_availableUses, this->_maxUses).Append(FString::SanitizeFloat(this->Remaining())
		);
}

double	UCooldownTickless::_SafeGetTimeSeconds() const {
	if (!this->World) {
		UE_LOG(LogTemp, Error, TEXT("[%s] World is nullptr!"), __FUNCTIONW__);
		return -2;
	} else {
		return UGameplayStatics::GetTimeSeconds(this->World);
	}
}

void	UCooldownTickless::ApplyRecoverySpeed(double Speed) {
	Speed = std::max(0.0, Speed);
	if (Speed == 0.0) {
		UE_LOG(LogTemp, Warning, TEXT("[%s] Speed is 0, meaning cooldown will never recover, infinite duration."), __FUNCTIONW__);
		this->_duration = INFINITY;
		this->_lastRecoverySpeed = -1.0;
		return;
	}

	/*
		-------R---------N---------P------
		------------C----N----P-----------  100% increased
		--C--------------N-------------P--  ~33% reduction
		auto timeSinceLastUse = now - this->_lastUse;
		timeSinceLastUse /= Speed;
		this->_lastUse = now - timeSinceLastUse;
		OR
		this->_lastUse = now - (now - this->_lastUse) / Speed;
	*/

	UE_LOG(LogTemp, Log, TEXT("[%s] Applying Speed: %f"), __FUNCTIONW__, Speed);
	auto now = this->_SafeGetTimeSeconds();

	if (this->_lastRecoverySpeed > 0.0) {
		// revert last speed, so that we can apply the new speed correctly
		auto revertSpeed = 1.0 / this->_lastRecoverySpeed;
		if (this->_lastUse != RESET_VALUE_TICKLESS) {
			this->_lastUse = now - (now - this->_lastUse) / revertSpeed;
		}
	}

	if (this->_lastUse != RESET_VALUE_TICKLESS) {
		this->_lastUse = now - (now - this->_lastUse) / Speed;
	}
	this->_duration = this->_baseDuration / Speed;

	this->_lastRecoverySpeed = Speed;
	this->_Update();
}
