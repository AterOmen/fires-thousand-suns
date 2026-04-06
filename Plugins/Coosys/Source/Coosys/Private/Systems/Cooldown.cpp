#include "Systems/Cooldown.h"
#include "Kismet/GameplayStatics.h"

UCooldown::UCooldown() {}
UCooldown::UCooldown(UObject* WorldObject) : World(WorldObject) {}

bool	UCooldown::TryUse() {
	this->_Update();
	if (this->_availableUses > 0) {
		this->Use();
		return true;
	} else {
		return false;
	}
}

void	UCooldown::Use() {
	this->_Update();
	if (this->_availableUses == this->_maxUses) {
		this->_lastUse = this->_SafeGetTimeSeconds();
	}
	this->_availableUses = std::max(0, this->_availableUses - 1); // should go negative if forced ?
}

void	UCooldown::Reset() {
	this->_availableUses = this->_maxUses;
	this->_lastUse = RESET_VALUE;
}


void	UCooldown::_Update() {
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

bool	UCooldown::IsReady() {
	this->_Update();
	return (this->_availableUses > 0);
}

// seconds
double	UCooldown::Remaining() {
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
double	UCooldown::RemainingRelative() {
	if (this->_duration == 0.0) {
		return 0.0;
	} else {
		//auto remaininRel = this->Remaining() / this->_duration;
		//UE_LOG(LogTemp, Log, TEXT("[%s] Remaining Relative = %lf / %lf = %lf"), __FUNCTIONW__, this->Remaining(), this->_duration, remaininRel);
		return (this->Remaining() / this->_duration);
	}
}

int32	UCooldown::GetAvailableUses() {
	this->_Update();
	return this->_availableUses;
}

int32	UCooldown::GetMaxUses() const {
	return this->_maxUses;
}
void	UCooldown::SetMaxUses(const int32 Uses) {
	this->_maxUses = std::max(0, Uses);
	if (this->_availableUses > this->_maxUses) {
		this->_availableUses = this->_maxUses;
	}
}

void	UCooldown::SetDuration(const double Duration) {
	this->_baseDuration = std::max(0.0, Duration);
	this->_duration = this->_baseDuration;
}


// double	UCooldown::GetBaseDuration() const { return this->_baseDuration; }
double	UCooldown::GetDuration() const {
	return this->_duration;
}

FString	UCooldown::ToString() {
	this->_Update();
	return FString::Printf(TEXT("%d/%d "),
		this->_availableUses, this->_maxUses).Append(FString::SanitizeFloat(this->Remaining())
		);
}

double	UCooldown::_SafeGetTimeSeconds() const {
	if (!this->World) {
		UE_LOG(LogTemp, Error, TEXT("[%s] World is nullptr!"), __FUNCTIONW__);
		return -2;
	} else {
		return UGameplayStatics::GetTimeSeconds(this->World);
	}
}

void	UCooldown::ApplyRecoverySpeed(double Speed) {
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
		if (this->_lastUse != RESET_VALUE) {
			this->_lastUse = now - (now - this->_lastUse) / revertSpeed;
		}
	}

	if (this->_lastUse != RESET_VALUE) {
		this->_lastUse = now - (now - this->_lastUse) / Speed;
	}
	this->_duration = this->_baseDuration / Speed;

	this->_lastRecoverySpeed = Speed;
	this->_Update();
}
