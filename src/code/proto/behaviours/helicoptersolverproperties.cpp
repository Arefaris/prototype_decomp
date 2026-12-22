#include "code/proto/behaviours/helicoptersolverproperties.h"
#include "code/content/vectormetatype.h"
#include "code/core/refptr.h"
#include "code/engine/driving/carattributes.h"
#include "code/ravenphysics/massproperties.h"

namespace engine
{
	namespace driving
	{
		// 0x10D94F78 (symbols.txt): 0.0f in the pooled constants
		extern const float gZero;
	}
}

namespace ravenphysics
{
	// 0x10D977E4 (symbols.txt): 1000.0f in the pooled constants (name guess)
	extern const float gDefaultMaxForce;
}

namespace proto
{
#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)
#define PROTO_RAW_OFFSET(type, member) \
	((int)&((type*)0)->member)
#define PROTO_NAME_OFFSET(type, member) 	content::MemberOffset((core::Name<core::CaseSensitiveKey>*)&((type*)0)->member, (int)&((type*)0)->member)

	typedef HelicopterSolverGenericProperties Generic;
	typedef HelicopterSolverProperties Solver;

	// FUNCTION: ENGINE 0x1031E3E0
	Generic::CameraParams::CameraParams()
	{
		maxElevationAngle = 0.0f;
		minElevationAngle = 0.0f;
		elevationVelocity = 0.0f;
		rollPercentage = 0.0f;
		rollTime = 0.0f;
		heightOffset = 0.0f;
	}

	// FUNCTION: ENGINE 0x1031E410
	void Generic::CameraParams::SetMaxElevationAngleDegrees(float degrees)
	{
		maxElevationAngle = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031E430
	float Generic::CameraParams::GetMaxElevationAngleDegrees() const
	{
		return maxElevationAngle * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031E440
	float Generic::CameraParams::GetMaxElevationAngle() const
	{
		return maxElevationAngle;
	}

	// FUNCTION: ENGINE 0x1031E450
	void Generic::CameraParams::SetMinElevationAngleDegrees(float degrees)
	{
		minElevationAngle = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031E470
	float Generic::CameraParams::GetMinElevationAngleDegrees() const
	{
		return minElevationAngle * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031E480
	float Generic::CameraParams::GetMinElevationAngle() const
	{
		return minElevationAngle;
	}

	// FUNCTION: ENGINE 0x1031E490
	void Generic::CameraParams::SetElevationVelocityDegrees(float degrees)
	{
		elevationVelocity = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031E4B0
	float Generic::CameraParams::GetElevationVelocityDegrees() const
	{
		return elevationVelocity * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031E4C0
	float Generic::CameraParams::GetElevationVelocity() const
	{
		return elevationVelocity;
	}

	// FUNCTION: ENGINE 0x1031E4D0
	float Generic::CameraParams::GetRollPercentage() const
	{
		return rollPercentage;
	}

	// FUNCTION: ENGINE 0x1031E4E0
	float Generic::CameraParams::GetRollTime() const
	{
		return rollTime;
	}

	// FUNCTION: ENGINE 0x1031E4F0
	float Generic::CameraParams::GetHeightOffset() const
	{
		return heightOffset;
	}

	// FUNCTION: ENGINE 0x1031E500
	Generic::EffectsParams::EffectsParams()
	{
		float one = engine::driving::gOne;
		float fifty = gFifty;
		washEffectFrequency = one;
		bloodtoxSpawnFrequency = one;
		maxWashEffectHeight = fifty;
		rotorCollisionEffectFrequency = 0.0f;
		offsetForRaycast = 0.0f;
	}

	// FUNCTION: ENGINE 0x1031E550
	float Generic::EffectsParams::GetWashEffectFrequency() const
	{
		return washEffectFrequency;
	}

	// FUNCTION: ENGINE 0x1031E560
	float Generic::EffectsParams::GetMaxWashEffectHeight() const
	{
		return maxWashEffectHeight;
	}

	// FUNCTION: ENGINE 0x1031E570
	float Generic::EffectsParams::GetBloodtoxSpawnFrequency() const
	{
		return bloodtoxSpawnFrequency;
	}

	// FUNCTION: ENGINE 0x1031E580
	float Generic::EffectsParams::GetRotorCollisionEffectFrequency() const
	{
		return rotorCollisionEffectFrequency;
	}

	// FUNCTION: ENGINE 0x1031E590
	float Generic::EffectsParams::GetOffsetForRaycast() const
	{
		return offsetForRaycast;
	}

	// FUNCTION: ENGINE 0x1031E5A0
	bool Generic::GetIsJet() const
	{
		return isJet;
	}

	// FUNCTION: ENGINE 0x1031E5B0
	// NONMATCHING: the compiler puts the counter's increment before the last store of the vector, 80 %
#ifdef NONMATCHING
	void Generic::SetCenterOfMass(const math::Vector* position)
	{
		centerOfMass.x = position->x;
		centerOfMass.y = position->y;
		centerOfMass.z = position->z;
		centerOfMassVersion++;
	}
#endif

	// FUNCTION: ENGINE 0x1031E5F0
	const math::Vector* Generic::GetCenterOfMass() const
	{
		return &centerOfMass;
	}

	// FUNCTION: ENGINE 0x1031E600
	int Generic::GetCenterOfMassVersion() const
	{
		return centerOfMassVersion;
	}

	// FUNCTION: ENGINE 0x1031E610
	bool Generic::GetCenterOfMassDraw() const
	{
		return centerOfMassDraw;
	}

	// FUNCTION: ENGINE 0x1031E620
	float Generic::GetForwardDeadzoneSizeAtMaxStrafe() const
	{
		return forwardDeadzoneSizeAtMaxStrafe;
	}

	// FUNCTION: ENGINE 0x1031E630
	float Generic::GetStrafeDeadzoneSizeAtMaxForward() const
	{
		return strafeDeadzoneSizeAtMaxForward;
	}

	// FUNCTION: ENGINE 0x1031E640
	void Generic::SetInertiaScaleXX(float scale)
	{
		inertiaScaleVersion++;
		inertiaScale.xx = scale;
	}

	// FUNCTION: ENGINE 0x1031E660
	void Generic::SetInertiaScaleYY(float scale)
	{
		inertiaScaleVersion++;
		inertiaScale.yy = scale;
	}

	// FUNCTION: ENGINE 0x1031E680
	void Generic::SetInertiaScaleZZ(float scale)
	{
		inertiaScaleVersion++;
		inertiaScale.zz = scale;
	}

	// FUNCTION: ENGINE 0x1031E6A0
	void Generic::SetInertiaScaleXY(float scale)
	{
		inertiaScaleVersion++;
		inertiaScale.xy = scale;
	}

	// FUNCTION: ENGINE 0x1031E6C0
	void Generic::SetInertiaScaleXZ(float scale)
	{
		inertiaScaleVersion++;
		inertiaScale.xz = scale;
	}

	// FUNCTION: ENGINE 0x1031E6E0
	void Generic::SetInertiaScaleYZ(float scale)
	{
		inertiaScaleVersion++;
		inertiaScale.yz = scale;
	}

	// FUNCTION: ENGINE 0x1031E700
	float Generic::GetInertiaScaleXX() const
	{
		return inertiaScale.xx;
	}

	// FUNCTION: ENGINE 0x1031E710
	float Generic::GetInertiaScaleYY() const
	{
		return inertiaScale.yy;
	}

	// FUNCTION: ENGINE 0x1031E720
	float Generic::GetInertiaScaleZZ() const
	{
		return inertiaScale.zz;
	}

	// FUNCTION: ENGINE 0x1031E730
	float Generic::GetInertiaScaleXY() const
	{
		return inertiaScale.xy;
	}

	// FUNCTION: ENGINE 0x1031E740
	float Generic::GetInertiaScaleXZ() const
	{
		return inertiaScale.xz;
	}

	// FUNCTION: ENGINE 0x1031E750
	float Generic::GetInertiaScaleYZ() const
	{
		return inertiaScale.yz;
	}

	// FUNCTION: ENGINE 0x1031E760
	const math::SymmetricMatrix* Generic::GetInertiaScales() const
	{
		return &inertiaScale;
	}

	// FUNCTION: ENGINE 0x1031E770
	int Generic::GetInertiaScaleVersion() const
	{
		return inertiaScaleVersion;
	}

	// FUNCTION: ENGINE 0x1031E780
	ravenphysics::MassProperties* Generic::GetRestingMassProperties() const
	{
		return restingMassProperties;
	}

	// FUNCTION: ENGINE 0x1031E790
	Generic::HealthParams::HealthParams()
	{
		damagePerSpeed = 0.0f;
		rotorDamageTimeTillZeroHealth = 4.0f;
	}

	// FUNCTION: ENGINE 0x1031E7B0
	void Generic::HealthParams::SetDamagePerKph(float damagePerKph)
	{
		damagePerSpeed = damagePerKph * 0.27777779f;
	}

	// FUNCTION: ENGINE 0x1031E7D0
	float Generic::HealthParams::GetDamagePerKph() const
	{
		return damagePerSpeed * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031E7E0
	float Generic::HealthParams::GetDamagePerSpeed() const
	{
		return damagePerSpeed;
	}

	// FUNCTION: ENGINE 0x1031E7F0
	float Generic::HealthParams::GetRotorDamageTimeTillZeroHealth() const
	{
		return rotorDamageTimeTillZeroHealth;
	}

	// FUNCTION: ENGINE 0x1031E800
	Generic::PowerParams::PowerParams()
	{
		powerUpTime = 0.0f;
		powerDownTime = 0.0f;
		holdLastIntentionTime = 0.0f;
		timeOnGroundForPhysicsOff = engine::driving::gHalf;
		timeInAirToClearTimeOnGround = 0.1f;
		timeOnGroundForPowerDown = gTen;
	}

	// FUNCTION: ENGINE 0x1031E850
	float Generic::PowerParams::GetPowerUpTime() const
	{
		return powerUpTime;
	}

	// FUNCTION: ENGINE 0x1031E860
	float Generic::PowerParams::GetPowerDownTime() const
	{
		return powerDownTime;
	}

	// FUNCTION: ENGINE 0x1031E870
	float Generic::PowerParams::GetHoldLastIntentionTime() const
	{
		return holdLastIntentionTime;
	}

	// FUNCTION: ENGINE 0x1031E880
	float Generic::PowerParams::GetTimeOnGroundForPhysicsOff() const
	{
		return timeOnGroundForPhysicsOff;
	}

	// FUNCTION: ENGINE 0x1031E890
	float Generic::PowerParams::GetTimeInAirToClearTimeOnGround() const
	{
		return timeInAirToClearTimeOnGround;
	}

	// FUNCTION: ENGINE 0x1031E8A0
	float Generic::PowerParams::GetTimeOnGroundForPowerDown() const
	{
		return timeOnGroundForPowerDown;
	}

	// FUNCTION: ENGINE 0x1031E8B0
	Generic::RotorParams::RotorParams()
	{
		maxPitchAngle = 0.0f;
		timeToMaxPitch = 0.0f;
		maxRollAngle = 0.0f;
		timeToMaxRoll = 0.0f;
		invertPitch = false;
		invertRoll = false;
	}

	// FUNCTION: ENGINE 0x1031E8E0
	void Generic::RotorParams::SetMaxPitchAngleDegrees(float degrees)
	{
		maxPitchAngle = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031E900
	float Generic::RotorParams::GetMaxPitchAngleDegrees() const
	{
		return maxPitchAngle * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031E910
	float Generic::RotorParams::GetMaxPitchAngle() const
	{
		return maxPitchAngle;
	}

	// FUNCTION: ENGINE 0x1031E920
	float Generic::RotorParams::GetTimeToMaxPitch() const
	{
		return timeToMaxPitch;
	}

	// FUNCTION: ENGINE 0x1031E930
	void Generic::RotorParams::SetMaxRollAngleDegrees(float degrees)
	{
		maxRollAngle = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031E950
	float Generic::RotorParams::GetMaxRollAngleDegrees() const
	{
		return maxRollAngle * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031E960
	float Generic::RotorParams::GetMaxRollAngle() const
	{
		return maxRollAngle;
	}

	// FUNCTION: ENGINE 0x1031E970
	float Generic::RotorParams::GetTimeToMaxRoll() const
	{
		return timeToMaxRoll;
	}

	// FUNCTION: ENGINE 0x1031E980
	bool Generic::RotorParams::GetInvertPitch() const
	{
		return invertPitch;
	}

	// FUNCTION: ENGINE 0x1031E990
	bool Generic::RotorParams::GetInvertRoll() const
	{
		return invertRoll;
	}

	// FUNCTION: ENGINE 0x1031E9A0
	const core::Name<core::CaseSensitiveKey>* Generic::SoundParams::GetPatchName() const
	{
		return &patchName;
	}

	// FUNCTION: ENGINE 0x1031E9B0
	const core::Name<core::CaseSensitiveKey>* Generic::SoundParams::GetStartupTriggerName() const
	{
		return &startupTriggerName;
	}

	// FUNCTION: ENGINE 0x1031E9C0
	const core::Name<core::CaseSensitiveKey>* Generic::SoundParams::GetThrottleControlName() const
	{
		return &throttleControlName;
	}

	// FUNCTION: ENGINE 0x1031E9D0
	const core::Name<core::CaseSensitiveKey>* Generic::SoundParams::GetVelocityControlName() const
	{
		return &velocityControlName;
	}

	// FUNCTION: ENGINE 0x1031E9E0
	const core::Name<core::CaseSensitiveKey>* Generic::SoundParams::GetWindDownTriggerName() const
	{
		return &windDownTriggerName;
	}

	// FUNCTION: ENGINE 0x1031E9F0
	Solver::AIParams::AIParams()
	{
		useDrag = true;
		intentionSpeed = false;
	}

	// FUNCTION: ENGINE 0x1031EA00
	bool Solver::AIParams::GetUseDrag() const
	{
		return useDrag;
	}

	// FUNCTION: ENGINE 0x1031EA10
	bool Solver::AIParams::GetIntentionSpeed() const
	{
		return intentionSpeed;
	}

	// FUNCTION: ENGINE 0x1031EA20
	Solver::HoverParams::HoverParams()
	{
		float half = engine::driving::gHalf;
		float one = engine::driving::gOne;
		throttleForHover = half;
		throttleHoverDeadzoneNoTarget = half;
		throttleHoverDeadzoneTarget = half;
		throttleForHoverPS3 = half;
		throttleHoverDeadzoneNoTargetPS3 = half;
		throttleHoverDeadzoneTargetPS3 = half;
		hoverOffsetAtMaxForwardSpeed = 0.0f;
		hoverOffsetAtMaxForwardAcceleration = 0.0f;
		hoverHeight = 0.0f;
		hoverForce = 0.0f;
		heightForHorizontalControl = one;
		driftAmount.x = 0.0f;
		driftAmount.y = 0.0f;
		driftAmount.z = 0.0f;
		timeToDriftMax = 0.0f;
		timeToDriftMin = 0.0f;
		timeToStartDrift = choreo::gMinusOne;
	}

	// FUNCTION: ENGINE 0x1031EAB0
	float Solver::HoverParams::GetThrottleForHover() const
	{
		return throttleForHover;
	}

	// FUNCTION: ENGINE 0x1031EAC0
	float Solver::HoverParams::GetHoverOffsetAtMaxForwardSpeed() const
	{
		return hoverOffsetAtMaxForwardSpeed;
	}

	// FUNCTION: ENGINE 0x1031EAD0
	float Solver::HoverParams::GetHoverOffsetAtMaxForwardAcceleration() const
	{
		return hoverOffsetAtMaxForwardAcceleration;
	}

	// FUNCTION: ENGINE 0x1031EAE0
	float Solver::HoverParams::GetHoverHeight() const
	{
		return hoverHeight;
	}

	// FUNCTION: ENGINE 0x1031EAF0
	float Solver::HoverParams::GetHoverForce() const
	{
		return hoverForce;
	}

	// FUNCTION: ENGINE 0x1031EB00
	float Solver::HoverParams::GetHeightForHorizontalControl() const
	{
		return heightForHorizontalControl;
	}

	// FUNCTION: ENGINE 0x1031EB10
	const math::Vector* Solver::HoverParams::GetDriftAmount() const
	{
		return &driftAmount;
	}

	// FUNCTION: ENGINE 0x1031EB20
	float Solver::HoverParams::GetTimeToDriftMax() const
	{
		return timeToDriftMax;
	}

	// FUNCTION: ENGINE 0x1031EB30
	float Solver::HoverParams::GetTimeToDriftMin() const
	{
		return timeToDriftMin;
	}

	// FUNCTION: ENGINE 0x1031EB40
	float Solver::HoverParams::GetTimeToStartDrift() const
	{
		return timeToStartDrift;
	}

	// FUNCTION: ENGINE 0x1031EB50
	Solver::LateralAxisLinearParams::LateralAxisLinearParams()
	{
		maxLateralAcceleration = engine::driving::gThirty;
		maxLateralSpeed = 13.888889f;
		dragCoefficient = choreo::gMinusOne;
		lowspeedDragMaxVelocity = 0.0f;
		lowSpeedDragTimeToStopFromMaxVelocity = 0.0f;
		maxInputForLowspeedDrag = 0.0f;
		lowspeedDrag = 0.0f;
	}

	// FUNCTION: ENGINE 0x1031EBA0
	float Solver::LateralAxisLinearParams::GetMaxLateralAcceleration() const
	{
		return maxLateralAcceleration;
	}

	// FUNCTION: ENGINE 0x1031EBB0
	float Solver::LateralAxisLinearParams::GetMaxLateralSpeedKph() const
	{
		return maxLateralSpeed * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031EBC0
	float Solver::LateralAxisLinearParams::ScaleMaxLateralSpeed(float scale) const
	{
		return maxLateralSpeed * scale;
	}

	// FUNCTION: ENGINE 0x1031EBD0
	float Solver::LateralAxisLinearParams::GetLowspeedDragMaxVelocityKph() const
	{
		return lowspeedDragMaxVelocity * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031EBE0
	float Solver::LateralAxisLinearParams::GetLowspeedDragMaxVelocity() const
	{
		return lowspeedDragMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031EBF0
	float Solver::LateralAxisLinearParams::GetLowSpeedDragTimeToStopFromMaxVelocity() const
	{
		return lowSpeedDragTimeToStopFromMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031EC00
	float Solver::LateralAxisLinearParams::GetMaxInputForLowspeedDrag() const
	{
		return maxInputForLowspeedDrag;
	}

	// FUNCTION: ENGINE 0x1031EC10
	float Solver::LateralAxisLinearParams::GetDragCoefficient() const
	{
		return dragCoefficient;
	}

	// FUNCTION: ENGINE 0x1031EC20
	float Solver::LateralAxisLinearParams::GetLowspeedDrag() const
	{
		return lowspeedDrag;
	}

	// FUNCTION: ENGINE 0x1031EC30
	float Solver::LateralAxisLinearParams::ScaleMaxLateralSpeedAgain(float scale) const
	{
		return maxLateralSpeed * scale;
	}

	// FUNCTION: ENGINE 0x1031EC40
	Solver::LateralAxisAngularParams::LateralAxisAngularParams()
	{
		maxRollAcceleration = 1.0471976f;
		maxRollAngle = 0.5235988f;
	}

	// FUNCTION: ENGINE 0x1031EC70
	void Solver::LateralAxisAngularParams::SetMaxRollAccelerationDegrees(float degrees)
	{
		maxRollAcceleration = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031EC90
	float Solver::LateralAxisAngularParams::GetMaxRollAccelerationDegrees() const
	{
		return maxRollAcceleration * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031ECA0
	float Solver::LateralAxisAngularParams::GetMaxRollAcceleration() const
	{
		return maxRollAcceleration;
	}

	// FUNCTION: ENGINE 0x1031ECB0
	void Solver::LateralAxisAngularParams::SetMaxRollAngleDegrees(float degrees)
	{
		maxRollAngle = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031ECD0
	float Solver::LateralAxisAngularParams::GetMaxRollAngleDegrees() const
	{
		return maxRollAngle * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031ECE0
	float Solver::LateralAxisAngularParams::GetMaxRollAngle() const
	{
		return maxRollAngle;
	}

	// FUNCTION: ENGINE 0x1031ECF0
	Solver::LongitudinalAxisLinearParams::LongitudinalAxisLinearParams()
	{
		maxForwardAcceleration = 60.0f;
		maxBackwardAcceleration = engine::driving::gThirty;
		maxForwardSpeed = 55.555557f;
		maxBackwardSpeed = 13.888889f;
		float minusOne = choreo::gMinusOne;
		forwardDragCoefficient = minusOne;
		backwardDragCoefficient = minusOne;
		lowspeedDragMaxVelocity = 0.0f;
		lowSpeedDragTimeToStopFromMaxVelocity = 0.0f;
		maxInputForLowspeedDrag = 0.0f;
	}

	// FUNCTION: ENGINE 0x1031ED60
	float Solver::LongitudinalAxisLinearParams::GetMaxSpeedForDirection(float direction) const
	{
		if (engine::driving::gZero < direction)
		{
			return maxForwardSpeed * direction;
		}
		return maxBackwardSpeed * direction;
	}

	// FUNCTION: ENGINE 0x1031ED90
	float Solver::LongitudinalAxisLinearParams::GetMaxForwardSpeedKph() const
	{
		return maxForwardSpeed * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031EDA0
	float Solver::LongitudinalAxisLinearParams::ScaleMaxForwardSpeed(float scale) const
	{
		return maxForwardSpeed * scale;
	}

	// FUNCTION: ENGINE 0x1031EDB0
	float Solver::LongitudinalAxisLinearParams::GetMaxBackwardSpeedKph() const
	{
		return maxBackwardSpeed * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031EDC0
	float Solver::LongitudinalAxisLinearParams::ScaleMaxBackwardSpeed(float scale) const
	{
		return maxBackwardSpeed * scale;
	}

	// FUNCTION: ENGINE 0x1031EDD0
	float Solver::LongitudinalAxisLinearParams::GetMaxForwardAcceleration() const
	{
		return maxForwardAcceleration;
	}

	// FUNCTION: ENGINE 0x1031EDE0
	float Solver::LongitudinalAxisLinearParams::GetMaxBackwardAcceleration() const
	{
		return maxBackwardAcceleration;
	}

	// FUNCTION: ENGINE 0x1031EDF0
	float Solver::LongitudinalAxisLinearParams::GetLowspeedDragMaxVelocityKph() const
	{
		return lowspeedDragMaxVelocity * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031EE00
	float Solver::LongitudinalAxisLinearParams::GetLowspeedDragMaxVelocity() const
	{
		return lowspeedDragMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031EE10
	float Solver::LongitudinalAxisLinearParams::GetLowSpeedDragTimeToStopFromMaxVelocity() const
	{
		return lowSpeedDragTimeToStopFromMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031EE20
	float Solver::LongitudinalAxisLinearParams::GetMaxInputForLowspeedDrag() const
	{
		return maxInputForLowspeedDrag;
	}

	// FUNCTION: ENGINE 0x1031EE30
	float Solver::LongitudinalAxisLinearParams::GetForwardDragCoefficient() const
	{
		return forwardDragCoefficient;
	}

	// FUNCTION: ENGINE 0x1031EE40
	float Solver::LongitudinalAxisLinearParams::GetBackwardDragCoefficient() const
	{
		return backwardDragCoefficient;
	}

	// FUNCTION: ENGINE 0x1031EE50
	float Solver::LongitudinalAxisLinearParams::GetLowspeedDrag() const
	{
		return lowspeedDrag;
	}

	// FUNCTION: ENGINE 0x1031EE60
	Solver::LongitudinalAxisAngularParams::LongitudinalAxisAngularParams()
	{
		maxPitchAcceleration = 1.0471976f;
		maxPitchSpeed = 1.5707964f;
		maxAccelerationForwardPitch = 0.7853982f;
		maxVelocityForwardPitch = 0.7853982f;
		maxAccelerationBackwardPitch = 0.5235988f;
		maxVelocityBackwardPitch = 0.5235988f;
		float one = engine::driving::gOne;
		forwardPitchVelocityFactor = one;
		forwardPitchAccelerationFactor = one;
	}

	// FUNCTION: ENGINE 0x1031EED0
	float Solver::LongitudinalAxisAngularParams::ScaleMaxPitchSpeed(float scale) const
	{
		return maxPitchSpeed * scale;
	}

	// FUNCTION: ENGINE 0x1031EEE0
	void Solver::LongitudinalAxisAngularParams::SetMaxPitchAccelerationDegrees(float degrees)
	{
		maxPitchAcceleration = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031EF00
	float Solver::LongitudinalAxisAngularParams::GetMaxPitchAccelerationDegrees() const
	{
		return maxPitchAcceleration * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031EF10
	float Solver::LongitudinalAxisAngularParams::GetMaxPitchAcceleration() const
	{
		return maxPitchAcceleration;
	}

	// FUNCTION: ENGINE 0x1031EF20
	void Solver::LongitudinalAxisAngularParams::SetMaxPitchSpeedDegrees(float degrees)
	{
		maxPitchSpeed = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031EF40
	float Solver::LongitudinalAxisAngularParams::GetMaxPitchSpeedDegrees() const
	{
		return maxPitchSpeed * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031EF50
	float Solver::LongitudinalAxisAngularParams::GetMaxPitchSpeed() const
	{
		return maxPitchSpeed;
	}

	// FUNCTION: ENGINE 0x1031EF60
	void Solver::LongitudinalAxisAngularParams::SetMaxAccelerationForwardPitchDegrees(float degrees)
	{
		maxAccelerationForwardPitch = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031EF80
	float Solver::LongitudinalAxisAngularParams::GetMaxAccelerationForwardPitchDegrees() const
	{
		return maxAccelerationForwardPitch * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031EF90
	float Solver::LongitudinalAxisAngularParams::GetMaxAccelerationForwardPitch() const
	{
		return maxAccelerationForwardPitch;
	}

	// FUNCTION: ENGINE 0x1031EFA0
	void Solver::LongitudinalAxisAngularParams::SetMaxVelocityForwardPitchDegrees(float degrees)
	{
		maxVelocityForwardPitch = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031EFC0
	float Solver::LongitudinalAxisAngularParams::GetMaxVelocityForwardPitchDegrees() const
	{
		return maxVelocityForwardPitch * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031EFD0
	float Solver::LongitudinalAxisAngularParams::GetMaxVelocityForwardPitch() const
	{
		return maxVelocityForwardPitch;
	}

	// FUNCTION: ENGINE 0x1031EFE0
	void Solver::LongitudinalAxisAngularParams::SetMaxAccelerationBackwardPitchDegrees(float degrees)
	{
		maxAccelerationBackwardPitch = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031F000
	float Solver::LongitudinalAxisAngularParams::GetMaxAccelerationBackwardPitchDegrees() const
	{
		return maxAccelerationBackwardPitch * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031F010
	float Solver::LongitudinalAxisAngularParams::GetMaxAccelerationBackwardPitch() const
	{
		return maxAccelerationBackwardPitch;
	}

	// FUNCTION: ENGINE 0x1031F020
	void Solver::LongitudinalAxisAngularParams::SetMaxVelocityBackwardPitchDegrees(float degrees)
	{
		maxVelocityBackwardPitch = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031F040
	float Solver::LongitudinalAxisAngularParams::GetMaxVelocityBackwardPitchDegrees() const
	{
		return maxVelocityBackwardPitch * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031F050
	float Solver::LongitudinalAxisAngularParams::GetMaxVelocityBackwardPitch() const
	{
		return maxVelocityBackwardPitch;
	}

	// FUNCTION: ENGINE 0x1031F060
	float Solver::LongitudinalAxisAngularParams::GetForwardPitchAccelerationFactor() const
	{
		return forwardPitchAccelerationFactor;
	}

	// FUNCTION: ENGINE 0x1031F070
	float Solver::LongitudinalAxisAngularParams::GetForwardPitchVelocityFactor() const
	{
		return forwardPitchVelocityFactor;
	}

	// FUNCTION: ENGINE 0x1031F080
	Solver::VerticalAxisParams::VerticalAxisParams()
	{
		float thirty = engine::driving::gThirty;
		float maxTilt = 1.39626348f;
		maxUpAcceleration = thirty;
		maxUpAccelerationWithPitch = thirty;
		maxDownAcceleration = thirty;
		maxDownAccelerationWithPitch = thirty;
		maxUpVelocity = 8.333334f;
		maxDownVelocity = 8.333334f;
		maxDownVelocityWithPitch = 8.333334f;
		float minusOne = choreo::gMinusOne;
		upDragCoefficient = minusOne;
		downDragCoefficient = minusOne;
		downWithPitchDragCoefficient = minusOne;
		maxHeight = ravenphysics::gDefaultMaxForce;
		dragCoefficientMaxHeight = 0.0f;
		lowspeedDragMaxVelocity = 0.0f;
		lowSpeedDragTimeToStopFromMaxVelocity = 0.0f;
		maxInputForLowspeedDrag = 0.0f;
		lowspeedDrag = 0.0f;
		maxTiltFromVertical = maxTilt;
		maxAutomaticDownwardAcceleration = 0.0f;
	}

	// FUNCTION: ENGINE 0x1031F130
	float Solver::VerticalAxisParams::GetMaxUpSpeedForDirection(float direction) const
	{
		if (engine::driving::gZero < direction)
		{
			return maxUpVelocity * direction;
		}
		return maxDownVelocity * direction;
	}

	// FUNCTION: ENGINE 0x1031F160
	float Solver::VerticalAxisParams::GetMaxUpAcceleration() const
	{
		return maxUpAcceleration;
	}

	// FUNCTION: ENGINE 0x1031F170
	void Solver::VerticalAxisParams::SetMaxUpAccelerationWithPitch(float acceleration)
	{
		maxUpAccelerationWithPitch = acceleration;
	}

	// FUNCTION: ENGINE 0x1031F190
	float Solver::VerticalAxisParams::GetMaxUpAccelerationWithPitch() const
	{
		return maxUpAccelerationWithPitch;
	}

	// FUNCTION: ENGINE 0x1031F1A0
	float Solver::VerticalAxisParams::GetMaxDownAcceleration() const
	{
		return maxDownAcceleration;
	}

	// FUNCTION: ENGINE 0x1031F1B0
	void Solver::VerticalAxisParams::SetMaxDownAccelerationWithPitch(float acceleration)
	{
		maxDownAccelerationWithPitch = acceleration;
	}

	// FUNCTION: ENGINE 0x1031F1D0
	float Solver::VerticalAxisParams::GetMaxDownAccelerationWithPitch() const
	{
		return maxDownAccelerationWithPitch;
	}

	// FUNCTION: ENGINE 0x1031F1E0
	float Solver::VerticalAxisParams::GetMaxUpVelocityKph() const
	{
		return maxUpVelocity * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031F1F0
	float Solver::VerticalAxisParams::ScaleMaxUpVelocity(float scale) const
	{
		return maxUpVelocity * scale;
	}

	// FUNCTION: ENGINE 0x1031F200
	float Solver::VerticalAxisParams::GetMaxDownVelocityKph() const
	{
		return maxDownVelocity * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031F210
	float Solver::VerticalAxisParams::ScaleMaxDownVelocity(float scale) const
	{
		return maxDownVelocity * scale;
	}

	// FUNCTION: ENGINE 0x1031F220
	float Solver::VerticalAxisParams::GetMaxDownVelocityWithPitchKph() const
	{
		return maxDownVelocityWithPitch * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031F230
	float Solver::VerticalAxisParams::GetMaxDownVelocityWithPitch() const
	{
		return maxDownVelocityWithPitch;
	}

	// FUNCTION: ENGINE 0x1031F240
	float Solver::VerticalAxisParams::GetLowspeedDragMaxVelocityKph() const
	{
		return lowspeedDragMaxVelocity * 3.6f;
	}

	// FUNCTION: ENGINE 0x1031F250
	float Solver::VerticalAxisParams::GetLowspeedDragMaxVelocity() const
	{
		return lowspeedDragMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031F260
	float Solver::VerticalAxisParams::GetLowSpeedDragTimeToStopFromMaxVelocity() const
	{
		return lowSpeedDragTimeToStopFromMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031F270
	float Solver::VerticalAxisParams::GetMaxInputForLowspeedDrag() const
	{
		return maxInputForLowspeedDrag;
	}

	// FUNCTION: ENGINE 0x1031F280
	void Solver::VerticalAxisParams::UpdateLowspeedDrag()
	{
		lowspeedDrag = lowspeedDragMaxVelocity / lowSpeedDragTimeToStopFromMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031F2A0
	float Solver::VerticalAxisParams::GetUpDragCoefficient() const
	{
		return upDragCoefficient;
	}

	// FUNCTION: ENGINE 0x1031F2B0
	float Solver::VerticalAxisParams::GetDownDragCoefficient() const
	{
		return downDragCoefficient;
	}

	// FUNCTION: ENGINE 0x1031F2C0
	float Solver::VerticalAxisParams::GetDownWithPitchDragCoefficient() const
	{
		return downWithPitchDragCoefficient;
	}

	// FUNCTION: ENGINE 0x1031F2D0
	float Solver::VerticalAxisParams::GetLowspeedDrag() const
	{
		return lowspeedDrag;
	}

	// FUNCTION: ENGINE 0x1031F2E0
	float Solver::VerticalAxisParams::GetMaxHeight() const
	{
		return maxHeight;
	}

	// FUNCTION: ENGINE 0x1031F2F0
	float Solver::VerticalAxisParams::GetDragCoefficientMaxHeight() const
	{
		return dragCoefficientMaxHeight;
	}

	// FUNCTION: ENGINE 0x1031F300
	float Solver::VerticalAxisParams::GetMaxTiltFromVertical() const
	{
		return maxTiltFromVertical;
	}

	// FUNCTION: ENGINE 0x1031F310
	float Solver::VerticalAxisParams::GetMaxTiltFromVerticalDegrees() const
	{
		return maxTiltFromVertical * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031F320
	void Solver::VerticalAxisParams::SetMaxTiltFromVerticalDegrees(float degrees)
	{
		maxTiltFromVertical = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x1031F340
	float Solver::VerticalAxisParams::GetMaxAutomaticDownwardAcceleration() const
	{
		return maxAutomaticDownwardAcceleration;
	}

	// FUNCTION: ENGINE 0x1031F350
	Solver::YawAxisParams::YawAxisParams()
	{
		float yaw = gPiOverThree;
		float one = engine::driving::gOne;
		maxYawAcceleration = yaw;
		maxVelocity = gPiOverTwo;
		yawAmountAtMaxForwardAndSidewayVelocity = 0.0f;
		lowspeedDragMaxVelocity = 0.0f;
		lowSpeedDragTimeToStopFromMaxVelocity = one;
		maxInputForLowspeedDrag = 0.0f;
		lowspeedDrag = 0.0f;
		dragCoefficient = 0.0f;
	}

	// FUNCTION: ENGINE 0x1031F3B0
	float Solver::YawAxisParams::GetMaxYawAccelerationDegrees() const
	{
		return maxYawAcceleration * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031F3C0
	float Solver::YawAxisParams::GetMaxYawAcceleration() const
	{
		return maxYawAcceleration;
	}

	// FUNCTION: ENGINE 0x1031F3D0
	float Solver::YawAxisParams::GetMaxVelocityDegrees() const
	{
		return maxVelocity * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031F3E0
	float Solver::YawAxisParams::GetMaxVelocity() const
	{
		return maxVelocity;
	}

	// FUNCTION: ENGINE 0x1031F3F0
	void Solver::YawAxisParams::SetYawAmountAtMaxForwardAndSidewayVelocity(float amount)
	{
		if (!(amount >= 0.0f))
		{
			amount = 0.0f;
		}
		if (0.0f <= amount - engine::driving::gOne)
		{
			yawAmountAtMaxForwardAndSidewayVelocity = engine::driving::gOne;
			return;
		}
		yawAmountAtMaxForwardAndSidewayVelocity = amount;
	}

	// FUNCTION: ENGINE 0x1031F440
	float Solver::YawAxisParams::GetYawAmountAtMaxForwardAndSidewayVelocity() const
	{
		return yawAmountAtMaxForwardAndSidewayVelocity;
	}

	// FUNCTION: ENGINE 0x1031F450
	float Solver::YawAxisParams::GetLowspeedDragMaxVelocityDegrees() const
	{
		return lowspeedDragMaxVelocity * 57.295776f;
	}

	// FUNCTION: ENGINE 0x1031F460
	float Solver::YawAxisParams::GetLowspeedDragMaxVelocity() const
	{
		return lowspeedDragMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031F470
	float Solver::YawAxisParams::GetLowSpeedDragTimeToStopFromMaxVelocity() const
	{
		return lowSpeedDragTimeToStopFromMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031F480
	float Solver::YawAxisParams::GetMaxInputForLowspeedDrag() const
	{
		return maxInputForLowspeedDrag;
	}

	// FUNCTION: ENGINE 0x1031F490
	float Solver::YawAxisParams::GetLowspeedDrag() const
	{
		return lowspeedDrag;
	}

	// FUNCTION: ENGINE 0x1031F4A0
	float Solver::YawAxisParams::GetDragCoefficient() const
	{
		return dragCoefficient;
	}

	// FUNCTION: ENGINE 0x103231B0
	content::MemberList* Generic::CameraParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<Generic::CameraParams, float, 0>(
				&Generic::CameraParams::GetMaxElevationAngleDegrees, &Generic::CameraParams::SetMaxElevationAngleDegrees, "p"), 0, "maxElevationAngleDegrees" },
			{ content::GetMemberMetaType<Generic::CameraParams, float, 1>(
				&Generic::CameraParams::GetMinElevationAngleDegrees, &Generic::CameraParams::SetMinElevationAngleDegrees, "p"), 0, "minElevationAngleDegrees" },
			{ content::GetMemberPrimitiveMetaType<Generic::CameraParams, float, 2>("p"),
				PROTO_OFFSET(Generic::CameraParams, elevationVelocity), "elevationVelocity" },
			{ content::GetMemberPrimitiveMetaType<Generic::CameraParams, float, 3>("p"),
				PROTO_OFFSET(Generic::CameraParams, rollPercentage), "rollPercentage" },
			{ content::GetMemberPrimitiveMetaType<Generic::CameraParams, float, 4>("p"),
				PROTO_OFFSET(Generic::CameraParams, rollTime), "rollTime" },
			{ content::GetMemberPrimitiveMetaType<Generic::CameraParams, float, 5>("p"),
				PROTO_OFFSET(Generic::CameraParams, heightOffset), "heightOffset" }
		};
		sList.members = sMembers;
		sList.count = 6;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10320DF0
	content::MemberList* Generic::EffectsParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 0>("p"),
				PROTO_OFFSET(Generic::EffectsParams, washEffectFrequency), "washEffectFrequency" },
			{ content::GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 1>("p"),
				PROTO_OFFSET(Generic::EffectsParams, maxWashEffectHeight), "maxWashEffectHeight" },
			{ content::GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 2>("p"),
				PROTO_OFFSET(Generic::EffectsParams, bloodtoxSpawnFrequency), "bloodtoxSpawnFrequency" },
			{ content::GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 3>("p"),
				PROTO_OFFSET(Generic::EffectsParams, rotorCollisionEffectFrequency), "rotorCollisionEffectFrequency" },
			{ content::GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 4>("p"),
				PROTO_OFFSET(Generic::EffectsParams, offsetForRaycast), "offsetForRaycast" }
		};
		sList.members = sMembers;
		sList.count = 5;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10323350
	content::MemberList* Generic::HealthParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<Generic::HealthParams, float, 0>(
				&Generic::HealthParams::GetDamagePerKph, &Generic::HealthParams::SetDamagePerKph, "p"), 0, "damagePerKph" },
			{ content::GetMemberPrimitiveMetaType<Generic::HealthParams, float, 1>("p"),
				PROTO_OFFSET(Generic::HealthParams, rotorDamageTimeTillZeroHealth), "rotorDamageTimeTillZeroHealth" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10320F60
	content::MemberList* Generic::PowerParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<Generic::PowerParams, float, 0>("p"),
				PROTO_OFFSET(Generic::PowerParams, powerUpTime), "powerUpTime" },
			{ content::GetMemberPrimitiveMetaType<Generic::PowerParams, float, 1>("p"),
				PROTO_OFFSET(Generic::PowerParams, powerDownTime), "powerDownTime" },
			{ content::GetMemberPrimitiveMetaType<Generic::PowerParams, float, 2>("p"),
				PROTO_OFFSET(Generic::PowerParams, holdLastIntentionTime), "holdLastIntentionTime" },
			{ content::GetMemberPrimitiveMetaType<Generic::PowerParams, float, 3>("p"),
				PROTO_OFFSET(Generic::PowerParams, timeOnGroundForPhysicsOff), "timeOnGroundForPhysicsOff" },
			{ content::GetMemberPrimitiveMetaType<Generic::PowerParams, float, 4>("p"),
				PROTO_OFFSET(Generic::PowerParams, timeInAirToClearTimeOnGround), "timeInAirToClearTimeOnGround" },
			{ content::GetMemberPrimitiveMetaType<Generic::PowerParams, float, 5>("p"),
				PROTO_OFFSET(Generic::PowerParams, timeOnGroundForPowerDown), "timeOnGroundForPowerDown" }
		};
		sList.members = sMembers;
		sList.count = 6;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10323420
	content::MemberList* Generic::RotorParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<Generic::RotorParams, float, 0>(
				&Generic::RotorParams::GetMaxPitchAngleDegrees, &Generic::RotorParams::SetMaxPitchAngleDegrees, "p"), 0, "maxPitchAngle" },
			{ content::GetMemberPrimitiveMetaType<Generic::RotorParams, float, 1>("p"),
				PROTO_OFFSET(Generic::RotorParams, timeToMaxPitch), "timeToMaxPitch" },
			{ content::GetMemberMetaType<Generic::RotorParams, float, 2>(
				&Generic::RotorParams::GetMaxRollAngleDegrees, &Generic::RotorParams::SetMaxRollAngleDegrees, "p"), 0, "maxRollAngle" },
			{ content::GetMemberPrimitiveMetaType<Generic::RotorParams, float, 3>("p"),
				PROTO_OFFSET(Generic::RotorParams, timeToMaxRoll), "timeToMaxRoll" },
			{ content::GetMemberPrimitiveMetaType<Generic::RotorParams, bool, 4>("p"),
				PROTO_OFFSET(Generic::RotorParams, invertPitch), "invertPitch" },
			{ content::GetMemberPrimitiveMetaType<Generic::RotorParams, bool, 5>("p"),
				PROTO_OFFSET(Generic::RotorParams, invertRoll), "invertRoll" }
		};
		sList.members = sMembers;
		sList.count = 6;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1031F740
	content::MemberList* Generic::SoundParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberNameMetaType<SoundParams, 0>(true, true, "p"),
				PROTO_NAME_OFFSET(SoundParams, patchName), "patchName" },
			{ content::GetMemberNameMetaType<SoundParams, 1>(true, true, "p"),
				PROTO_NAME_OFFSET(SoundParams, startupTriggerName), "startupTriggerName" },
			{ content::GetMemberNameMetaType<SoundParams, 2>(true, true, "p"),
				PROTO_NAME_OFFSET(SoundParams, throttleControlName), "throttleControlName" },
			{ content::GetMemberNameMetaType<SoundParams, 3>(true, true, "p"),
				PROTO_NAME_OFFSET(SoundParams, velocityControlName), "velocityControlName" },
			{ content::GetMemberNameMetaType<SoundParams, 4>(true, true, "p"),
				PROTO_NAME_OFFSET(SoundParams, windDownTriggerName), "windDownTriggerName" }
		};
		sList.members = sMembers;
		sList.count = 5;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10324450
	content::MemberList* Generic::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetClassMetaType<Generic::CameraParams>(),
				PROTO_OFFSET(Generic, cameraParams), "cameraParams" },
			{ content::GetClassMetaType<Generic::EffectsParams>(),
				PROTO_OFFSET(Generic, effectsParams), "effectsParams" },
			{ content::GetClassMetaType<Generic::HealthParams>(),
				PROTO_OFFSET(Generic, healthParams), "healthParams" },
			{ content::GetClassMetaType<Generic::PowerParams>(),
				PROTO_OFFSET(Generic, powerParams), "powerParams" },
			{ content::GetClassMetaType<Generic::RotorParams>(),
				PROTO_OFFSET(Generic, rotorParams), "rotorParams" },
			{ content::GetClassMetaType<Generic::SoundParams>(),
				PROTO_OFFSET(Generic, soundParams), "soundParams" },
			{ content::GetMemberMetaType<Generic, float, 6>(
				&Generic::GetInertiaScaleXX, &Generic::SetInertiaScaleXX, "p"), 0, "inertiaScaleXX" },
			{ content::GetMemberMetaType<Generic, float, 7>(
				&Generic::GetInertiaScaleYY, &Generic::SetInertiaScaleYY, "p"), 0, "inertiaScaleYY" },
			{ content::GetMemberMetaType<Generic, float, 8>(
				&Generic::GetInertiaScaleZZ, &Generic::SetInertiaScaleZZ, "p"), 0, "inertiaScaleZZ" },
			{ content::GetMemberMetaType<Generic, float, 9>(
				&Generic::GetInertiaScaleXY, &Generic::SetInertiaScaleXY, "p"), 0, "inertiaScaleXY" },
			{ content::GetMemberMetaType<Generic, float, 10>(
				&Generic::GetInertiaScaleXZ, &Generic::SetInertiaScaleXZ, "p"), 0, "inertiaScaleXZ" },
			{ content::GetMemberMetaType<Generic, float, 11>(
				&Generic::GetInertiaScaleYZ, &Generic::SetInertiaScaleYZ, "p"), 0, "inertiaScaleYZ" },
			{ content::GetMemberPrimitiveMetaType<Generic, bool, 12>("p"),
				PROTO_OFFSET(Generic, isJet), "isJet" },
			{ content::GetMemberVectorMetaType<Generic, 13>(
				&Generic::GetCenterOfMass, &Generic::SetCenterOfMass, "p"), 0, "centerOfMass" },
			{ content::GetMemberPrimitiveMetaType<Generic, bool, 14>("p"),
				PROTO_OFFSET(Generic, centerOfMassDraw), "centerOfMassDraw" },
			{ content::GetMemberPrimitiveMetaType<Generic, float, 15>("p"),
				PROTO_OFFSET(Generic, forwardDeadzoneSizeAtMaxStrafe), "forwardDeadzoneSizeAtMaxStrafe" },
			{ content::GetMemberPrimitiveMetaType<Generic, float, 16>("p"),
				PROTO_OFFSET(Generic, strafeDeadzoneSizeAtMaxForward), "strafeDeadzoneSizeAtMaxForward" },
			{ content::GetReferenceMetaType<Generic, ravenphysics::MassProperties>("p"),
				PROTO_OFFSET(Generic, restingMassProperties), "restingMassProperties" }
		};
		sList.members = sMembers;
		sList.count = 18;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10321100
	content::MemberList* Solver::AIParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<Solver::AIParams, bool, 0>("p"),
				PROTO_OFFSET(Solver::AIParams, useDrag), "useDrag" },
			{ content::GetMemberPrimitiveMetaType<Solver::AIParams, bool, 1>("p"),
				PROTO_OFFSET(Solver::AIParams, intentionSpeed), "intentionSpeed" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103211D0
	content::MemberList* Solver::HoverParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 0>("p"),
				PROTO_OFFSET(Solver::HoverParams, hoverOffsetAtMaxForwardSpeed), "hoverOffsetAtMaxForwardSpeed" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 1>("p"),
				PROTO_OFFSET(Solver::HoverParams, hoverOffsetAtMaxForwardAcceleration), "hoverOffsetAtMaxForwardAcceleration" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 2>("p"),
				PROTO_OFFSET(Solver::HoverParams, throttleForHover), "throttleForHover" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 3>("p"),
				PROTO_OFFSET(Solver::HoverParams, throttleHoverDeadzoneNoTarget), "throttleHoverDeadzoneNoTarget" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 4>("p"),
				PROTO_OFFSET(Solver::HoverParams, throttleHoverDeadzoneTarget), "throttleHoverDeadzoneTarget" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 5>("p"),
				PROTO_OFFSET(Solver::HoverParams, throttleForHoverPS3), "throttleForHoverPS3" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 6>("p"),
				PROTO_OFFSET(Solver::HoverParams, throttleHoverDeadzoneNoTargetPS3), "throttleHoverDeadzoneNoTargetPS3" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 7>("p"),
				PROTO_OFFSET(Solver::HoverParams, throttleHoverDeadzoneTargetPS3), "throttleHoverDeadzoneTargetPS3" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 8>("p"),
				PROTO_OFFSET(Solver::HoverParams, hoverHeight), "hoverHeight" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 9>("p"),
				PROTO_OFFSET(Solver::HoverParams, hoverForce), "hoverForce" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 10>("p"),
				PROTO_OFFSET(Solver::HoverParams, heightForHorizontalControl), "heightForHorizontalControl" },
			{ content::GetMemberVectorMetaType<Solver::HoverParams, 11>("p"),
				PROTO_RAW_OFFSET(Solver::HoverParams, driftAmount), "driftAmount" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 12>("p"),
				PROTO_OFFSET(Solver::HoverParams, timeToDriftMax), "timeToDriftMax" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 13>("p"),
				PROTO_OFFSET(Solver::HoverParams, timeToDriftMin), "timeToDriftMin" },
			{ content::GetMemberPrimitiveMetaType<Solver::HoverParams, float, 14>("p"),
				PROTO_OFFSET(Solver::HoverParams, timeToStartDrift), "timeToStartDrift" }
		};
		sList.members = sMembers;
		sList.count = 15;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103235C0
	content::MemberList* Solver::LateralAxisLinearParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<Solver::LateralAxisLinearParams, float, 0>(
				&Solver::LateralAxisLinearParams::GetMaxLateralAcceleration, &Solver::LateralAxisLinearParams::SetMaxLateralAcceleration, "p"), 0, "maxLateralAcceleration_mpss" },
			{ content::GetMemberMetaType<Solver::LateralAxisLinearParams, float, 1>(
				&Solver::LateralAxisLinearParams::GetMaxLateralSpeedKph, &Solver::LateralAxisLinearParams::SetMaxLateralSpeedKph, "p"), 0, "maxLateralSpeed_kph" },
			{ content::GetMemberMetaType<Solver::LateralAxisLinearParams, float, 2>(
				&Solver::LateralAxisLinearParams::GetLowspeedDragMaxVelocityKph, &Solver::LateralAxisLinearParams::SetLowspeedDragMaxVelocityKph, "p"), 0, "lowspeedDragMaxVelocity" },
			{ content::GetMemberMetaType<Solver::LateralAxisLinearParams, float, 3>(
				&Solver::LateralAxisLinearParams::GetLowSpeedDragTimeToStopFromMaxVelocity, &Solver::LateralAxisLinearParams::SetLowSpeedDragTimeToStopFromMaxVelocity, "p"), 0, "lowSpeedDragTimeToStopFromMaxVelocity" },
			{ content::GetMemberPrimitiveMetaType<Solver::LateralAxisLinearParams, float, 4>("p"),
				PROTO_OFFSET(Solver::LateralAxisLinearParams, maxInputForLowspeedDrag), "maxInputForLowspeedDrag" }
		};
		sList.members = sMembers;
		sList.count = 5;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10323730
	content::MemberList* Solver::LateralAxisAngularParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<Solver::LateralAxisAngularParams, float, 0>(
				&Solver::LateralAxisAngularParams::GetMaxRollAccelerationDegrees, &Solver::LateralAxisAngularParams::SetMaxRollAccelerationDegrees, "p"), 0, "maxRollAcceleration_dpss" },
			{ content::GetMemberMetaType<Solver::LateralAxisAngularParams, float, 1>(
				&Solver::LateralAxisAngularParams::GetMaxRollAngleDegrees, &Solver::LateralAxisAngularParams::SetMaxRollAngleDegrees, "p"), 0, "maxRollAngle_d" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10323810
	content::MemberList* Solver::LongitudinalAxisLinearParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<Solver::LongitudinalAxisLinearParams, float, 0>(
				&Solver::LongitudinalAxisLinearParams::GetMaxForwardAcceleration, &Solver::LongitudinalAxisLinearParams::SetMaxForwardAcceleration, "p"), 0, "maxForwardAcceleration_mpss" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisLinearParams, float, 1>(
				&Solver::LongitudinalAxisLinearParams::GetMaxBackwardAcceleration, &Solver::LongitudinalAxisLinearParams::SetMaxBackwardAcceleration, "p"), 0, "maxBackwardAcceleration_mpss" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisLinearParams, float, 2>(
				&Solver::LongitudinalAxisLinearParams::GetMaxForwardSpeedKph, &Solver::LongitudinalAxisLinearParams::SetMaxForwardSpeedKph, "p"), 0, "maxForwardSpeed_kph" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisLinearParams, float, 3>(
				&Solver::LongitudinalAxisLinearParams::GetMaxBackwardSpeedKph, &Solver::LongitudinalAxisLinearParams::SetMaxBackwardSpeedKph, "p"), 0, "maxBackwardSpeed_kph" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisLinearParams, float, 4>(
				&Solver::LongitudinalAxisLinearParams::GetLowspeedDragMaxVelocityKph, &Solver::LongitudinalAxisLinearParams::SetLowspeedDragMaxVelocityKph, "p"), 0, "lowspeedDragMaxVelocity" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisLinearParams, float, 5>(
				&Solver::LongitudinalAxisLinearParams::GetLowSpeedDragTimeToStopFromMaxVelocity, &Solver::LongitudinalAxisLinearParams::SetLowSpeedDragTimeToStopFromMaxVelocity, "p"), 0, "lowSpeedDragTimeToStopFromMaxVelocity" },
			{ content::GetMemberPrimitiveMetaType<Solver::LongitudinalAxisLinearParams, float, 6>("p"),
				PROTO_OFFSET(Solver::LongitudinalAxisLinearParams, maxInputForLowspeedDrag), "maxInputForLowspeedDrag" }
		};
		sList.members = sMembers;
		sList.count = 7;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103239F0
	content::MemberList* Solver::LongitudinalAxisAngularParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<Solver::LongitudinalAxisAngularParams, float, 0>(
				&Solver::LongitudinalAxisAngularParams::GetMaxPitchAccelerationDegrees, &Solver::LongitudinalAxisAngularParams::SetMaxPitchAccelerationDegrees, "p"), 0, "maxPitchAcceleration_dpss" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisAngularParams, float, 1>(
				&Solver::LongitudinalAxisAngularParams::GetMaxPitchSpeedDegrees, &Solver::LongitudinalAxisAngularParams::SetMaxPitchSpeedDegrees, "p"), 0, "maxPitchSpeed_dps" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisAngularParams, float, 2>(
				&Solver::LongitudinalAxisAngularParams::GetMaxAccelerationForwardPitchDegrees, &Solver::LongitudinalAxisAngularParams::SetMaxAccelerationForwardPitchDegrees, "p"), 0, "maxAccelerationForwardPitch_d" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisAngularParams, float, 3>(
				&Solver::LongitudinalAxisAngularParams::GetMaxVelocityForwardPitchDegrees, &Solver::LongitudinalAxisAngularParams::SetMaxVelocityForwardPitchDegrees, "p"), 0, "maxVelocityForwardPitch_d" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisAngularParams, float, 4>(
				&Solver::LongitudinalAxisAngularParams::GetMaxAccelerationBackwardPitchDegrees, &Solver::LongitudinalAxisAngularParams::SetMaxAccelerationBackwardPitchDegrees, "p"), 0, "maxAccelerationBackwardPitch_d" },
			{ content::GetMemberMetaType<Solver::LongitudinalAxisAngularParams, float, 5>(
				&Solver::LongitudinalAxisAngularParams::GetMaxVelocityBackwardPitchDegrees, &Solver::LongitudinalAxisAngularParams::SetMaxVelocityBackwardPitchDegrees, "p"), 0, "maxVelocityBackwardPitch_d" },
			{ content::GetMemberPrimitiveMetaType<Solver::LongitudinalAxisAngularParams, float, 6>("p"),
				PROTO_OFFSET(Solver::LongitudinalAxisAngularParams, forwardPitchVelocityFactor), "forwardPitchVelocityFactor" },
			{ content::GetMemberPrimitiveMetaType<Solver::LongitudinalAxisAngularParams, float, 7>("p"),
				PROTO_OFFSET(Solver::LongitudinalAxisAngularParams, forwardPitchAccelerationFactor), "forwardPitchAccelerationFactor" }
		};
		sList.members = sMembers;
		sList.count = 8;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10323C00
	content::MemberList* Solver::VerticalAxisParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 0>(
				&Solver::VerticalAxisParams::GetMaxUpAcceleration, &Solver::VerticalAxisParams::SetMaxUpAcceleration, "p"), 0, "maxUpAcceleration_mpss" },
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 1>(
				&Solver::VerticalAxisParams::GetMaxUpAccelerationWithPitch, &Solver::VerticalAxisParams::SetMaxUpAccelerationWithPitch, "p"), 0, "maxUpAccelerationWithPitch_mpss" },
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 2>(
				&Solver::VerticalAxisParams::GetMaxDownAcceleration, &Solver::VerticalAxisParams::SetMaxDownAcceleration, "p"), 0, "maxDownAcceleration_mpss" },
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 3>(
				&Solver::VerticalAxisParams::GetMaxDownAccelerationWithPitch, &Solver::VerticalAxisParams::SetMaxDownAccelerationWithPitch, "p"), 0, "maxDownAccelerationWithPitch_mpss" },
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 4>(
				&Solver::VerticalAxisParams::GetMaxUpVelocityKph, &Solver::VerticalAxisParams::SetMaxUpVelocityKph, "p"), 0, "maxUpVelocity_kph" },
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 5>(
				&Solver::VerticalAxisParams::GetMaxDownVelocityKph, &Solver::VerticalAxisParams::SetMaxDownVelocityKph, "p"), 0, "maxDownVelocity_kph" },
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 6>(
				&Solver::VerticalAxisParams::GetMaxDownVelocityWithPitchKph, &Solver::VerticalAxisParams::SetMaxDownVelocityWithPitchKph, "p"), 0, "maxDownVelocityWithPitch_kph" },
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 7>(
				&Solver::VerticalAxisParams::GetLowspeedDragMaxVelocityKph, &Solver::VerticalAxisParams::SetLowspeedDragMaxVelocityKph, "p"), 0, "lowspeedDragMaxVelocity" },
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 8>(
				&Solver::VerticalAxisParams::GetLowSpeedDragTimeToStopFromMaxVelocity, &Solver::VerticalAxisParams::SetLowSpeedDragTimeToStopFromMaxVelocity, "p"), 0, "lowSpeedDragTimeToStopFromMaxVelocity" },
			{ content::GetMemberPrimitiveMetaType<Solver::VerticalAxisParams, float, 9>("p"),
				PROTO_OFFSET(Solver::VerticalAxisParams, maxInputForLowspeedDrag), "maxInputForLowspeedDrag" },
			{ content::GetMemberPrimitiveMetaType<Solver::VerticalAxisParams, float, 10>("p"),
				PROTO_OFFSET(Solver::VerticalAxisParams, maxHeight), "maxHeight" },
			{ content::GetMemberPrimitiveMetaType<Solver::VerticalAxisParams, float, 11>("p"),
				PROTO_OFFSET(Solver::VerticalAxisParams, dragCoefficientMaxHeight), "dragCoefficientMaxHeight" },
			{ content::GetMemberMetaType<Solver::VerticalAxisParams, float, 12>(
				&Solver::VerticalAxisParams::GetMaxTiltFromVerticalDegrees, &Solver::VerticalAxisParams::SetMaxTiltFromVerticalDegrees, "p"), 0, "maxTiltFromVertical" },
			{ content::GetMemberPrimitiveMetaType<Solver::VerticalAxisParams, float, 13>("p"),
				PROTO_OFFSET(Solver::VerticalAxisParams, maxAutomaticDownwardAcceleration), "maxAutomaticDownwardAcceleration" }
		};
		sList.members = sMembers;
		sList.count = 14;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10323F40
	content::MemberList* Solver::YawAxisParams::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<Solver::YawAxisParams, float, 0>(
				&Solver::YawAxisParams::GetMaxYawAccelerationDegrees, &Solver::YawAxisParams::SetMaxYawAccelerationDegrees, "p"), 0, "maxYawAcceleration_dpss" },
			{ content::GetMemberMetaType<Solver::YawAxisParams, float, 1>(
				&Solver::YawAxisParams::GetMaxVelocityDegrees, &Solver::YawAxisParams::SetMaxVelocityDegrees, "p"), 0, "maxVelocity_dps" },
			{ content::GetMemberMetaType<Solver::YawAxisParams, float, 2>(
				&Solver::YawAxisParams::GetYawAmountAtMaxForwardAndSidewayVelocity, &Solver::YawAxisParams::SetYawAmountAtMaxForwardAndSidewayVelocity, "p"), 0, "yawAmountAtMaxForwardAndSidewayVelocity" },
			{ content::GetMemberMetaType<Solver::YawAxisParams, float, 3>(
				&Solver::YawAxisParams::GetLowspeedDragMaxVelocityDegrees, &Solver::YawAxisParams::SetLowspeedDragMaxVelocityDegrees, "p"), 0, "lowspeedDragMaxVelocity" },
			{ content::GetMemberMetaType<Solver::YawAxisParams, float, 4>(
				&Solver::YawAxisParams::GetLowSpeedDragTimeToStopFromMaxVelocity, &Solver::YawAxisParams::SetLowSpeedDragTimeToStopFromMaxVelocity, "p"), 0, "lowSpeedDragTimeToStopFromMaxVelocity" },
			{ content::GetMemberPrimitiveMetaType<Solver::YawAxisParams, float, 5>("p"),
				PROTO_OFFSET(Solver::YawAxisParams, maxInputForLowspeedDrag), "maxInputForLowspeedDrag" }
		};
		sList.members = sMembers;
		sList.count = 6;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10324850
	content::MemberList* Solver::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetClassMetaType<Solver::AIParams>(),
				PROTO_OFFSET(Solver, aiParams), "aiParams" },
			{ content::GetClassMetaType<Solver::HoverParams>(),
				PROTO_OFFSET(Solver, hoverParams), "hoverParams" },
			{ content::GetClassMetaType<Solver::LateralAxisLinearParams>(),
				PROTO_OFFSET(Solver, lateralAxisLinearParams), "lateralAxisLinearParams" },
			{ content::GetClassMetaType<Solver::LateralAxisAngularParams>(),
				PROTO_OFFSET(Solver, lateralAxisAngularParams), "lateralAxisAngularParams" },
			{ content::GetClassMetaType<Solver::LongitudinalAxisLinearParams>(),
				PROTO_OFFSET(Solver, longitudinalAxisLinearParams), "longitudinalAxisLinearParams" },
			{ content::GetClassMetaType<Solver::LongitudinalAxisAngularParams>(),
				PROTO_OFFSET(Solver, longitudinalAxisAngularParams), "longitudinalAxisAngularParams" },
			{ content::GetClassMetaType<Solver::VerticalAxisParams>(),
				PROTO_OFFSET(Solver, verticalAxisParams), "verticalAxisParams" },
			{ content::GetClassMetaType<Solver::YawAxisParams>(),
				PROTO_OFFSET(Solver, yawAxisParams), "yawAxisParams" }
		};
		sList.members = sMembers;
		sList.count = 8;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1031F8C0
	Generic::SoundParams::SoundParams()
	{
	}

	// FUNCTION: ENGINE 0x1031F910
	void Generic::SoundParams::SetStartupTriggerName(const core::Name<core::CaseSensitiveKey>* name)
	{
		startupTriggerName = *name;
	}

	// FUNCTION: ENGINE 0x1031F920
	void Generic::SoundParams::SetThrottleControlName(const core::Name<core::CaseSensitiveKey>* name)
	{
		throttleControlName = *name;
	}

	// FUNCTION: ENGINE 0x1031F930
	void Generic::SoundParams::SetVelocityControlName(const core::Name<core::CaseSensitiveKey>* name)
	{
		velocityControlName = *name;
	}

	// FUNCTION: ENGINE 0x1031F940
	void Generic::SoundParams::SetWindDownTriggerName(const core::Name<core::CaseSensitiveKey>* name)
	{
		windDownTriggerName = *name;
	}

	// FUNCTION: ENGINE 0x1031F720
	void ReleaseMassProperties(ravenphysics::MassProperties*& object)
	{
		if (object != 0)
		{
			object->Release();
			object = 0;
		}
	}

	// FUNCTION: ENGINE 0x1031F960
	Generic::~HelicopterSolverGenericProperties()
	{
		ReleaseMassProperties(restingMassProperties);
	}

	// FUNCTION: ENGINE 0x1031F4B0
	Solver::~HelicopterSolverProperties()
	{
	}

	// FUNCTION: ENGINE 0x1031FC80
	// NONMATCHING: the engine's address computation for the first member sits behind the reference count store, ours before it, 91 %
#ifdef NONMATCHING
	Solver::HelicopterSolverProperties()
	{
	}
#endif

	// FUNCTION: ENGINE 0x1031FAE0
	void Solver::LateralAxisLinearParams::UpdateDerivedValues()
	{
		dragCoefficient = maxLateralAcceleration / (maxLateralSpeed * maxLateralSpeed);
		lowspeedDrag = lowspeedDragMaxVelocity / lowSpeedDragTimeToStopFromMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031FB20
	void Solver::LongitudinalAxisLinearParams::UpdateDerivedValues()
	{
		forwardDragCoefficient = maxForwardAcceleration / (maxForwardSpeed * maxForwardSpeed);
		backwardDragCoefficient = maxBackwardAcceleration / (maxBackwardSpeed * maxBackwardSpeed);
		lowspeedDrag = lowspeedDragMaxVelocity / lowSpeedDragTimeToStopFromMaxVelocity;
	}

	// FUNCTION: ENGINE 0x1031FB80
	void Solver::VerticalAxisParams::SetLowspeedDragMaxVelocityKph(float kph)
	{
		lowspeedDragMaxVelocity = kph * 0.27777779f;
		UpdateLowspeedDrag();
	}

	// FUNCTION: ENGINE 0x1031FBB0
	void Solver::VerticalAxisParams::SetLowSpeedDragTimeToStopFromMaxVelocity(float time)
	{
		lowSpeedDragTimeToStopFromMaxVelocity = time;
		UpdateLowspeedDrag();
	}

	// FUNCTION: ENGINE 0x1031FBD0
	void Solver::VerticalAxisParams::UpdateUpDragCoefficient()
	{
		upDragCoefficient = maxUpAcceleration / (maxUpVelocity * maxUpVelocity);
	}

	// FUNCTION: ENGINE 0x1031FBF0
	void Solver::VerticalAxisParams::UpdateDownDragCoefficients()
	{
		downDragCoefficient = maxDownAcceleration / (maxDownVelocity * maxDownVelocity);
		downWithPitchDragCoefficient = maxDownAccelerationWithPitch / (maxDownVelocityWithPitch * maxDownVelocityWithPitch);
	}

	// FUNCTION: ENGINE 0x1031FC40
	void Solver::YawAxisParams::UpdateDerivedValues()
	{
		lowspeedDrag = lowspeedDragMaxVelocity / lowSpeedDragTimeToStopFromMaxVelocity;
		dragCoefficient = maxYawAcceleration / (maxVelocity * maxVelocity);
	}

	// FUNCTION: ENGINE 0x10321620
	void Solver::LateralAxisLinearParams::SetMaxLateralAcceleration(float value)
	{
		maxLateralAcceleration = value;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x10321640
	void Solver::LateralAxisLinearParams::SetMaxLateralSpeedKph(float value)
	{
		maxLateralSpeed = value * 0.27777779f;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x10321670
	void Solver::LateralAxisLinearParams::SetLowspeedDragMaxVelocityKph(float value)
	{
		lowspeedDragMaxVelocity = value * 0.27777779f;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x103216A0
	void Solver::LateralAxisLinearParams::SetLowSpeedDragTimeToStopFromMaxVelocity(float value)
	{
		lowSpeedDragTimeToStopFromMaxVelocity = value;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x103216F0
	void Solver::LongitudinalAxisLinearParams::SetMaxForwardSpeedKph(float value)
	{
		maxForwardSpeed = value * 0.27777779f;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x10321720
	void Solver::LongitudinalAxisLinearParams::SetMaxBackwardSpeedKph(float value)
	{
		maxBackwardSpeed = value * 0.27777779f;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x10321750
	void Solver::LongitudinalAxisLinearParams::SetMaxForwardAcceleration(float value)
	{
		maxForwardAcceleration = value;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x10321770
	void Solver::LongitudinalAxisLinearParams::SetMaxBackwardAcceleration(float value)
	{
		maxBackwardAcceleration = value;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x10321790
	void Solver::LongitudinalAxisLinearParams::SetLowspeedDragMaxVelocityKph(float value)
	{
		lowspeedDragMaxVelocity = value * 0.27777779f;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x103217C0
	void Solver::LongitudinalAxisLinearParams::SetLowSpeedDragTimeToStopFromMaxVelocity(float value)
	{
		lowSpeedDragTimeToStopFromMaxVelocity = value;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x103217E0
	void Solver::VerticalAxisParams::SetMaxUpAcceleration(float value)
	{
		maxUpAcceleration = value;
		UpdateUpDragCoefficient();
	}

	// FUNCTION: ENGINE 0x10321800
	void Solver::VerticalAxisParams::SetMaxDownAcceleration(float value)
	{
		maxDownAcceleration = value;
		UpdateDownDragCoefficients();
	}

	// FUNCTION: ENGINE 0x10321820
	void Solver::VerticalAxisParams::SetMaxUpVelocityKph(float value)
	{
		maxUpVelocity = value * 0.27777779f;
		UpdateUpDragCoefficient();
	}

	// FUNCTION: ENGINE 0x10321850
	void Solver::VerticalAxisParams::SetMaxDownVelocityKph(float value)
	{
		maxDownVelocity = value * 0.27777779f;
		UpdateDownDragCoefficients();
	}

	// FUNCTION: ENGINE 0x10321880
	void Solver::VerticalAxisParams::SetMaxDownVelocityWithPitchKph(float value)
	{
		maxDownVelocityWithPitch = value * 0.27777779f;
		UpdateDownDragCoefficients();
	}

	// FUNCTION: ENGINE 0x103218B0
	void Solver::YawAxisParams::SetMaxYawAccelerationDegrees(float value)
	{
		maxYawAcceleration = value * 0.017453292f;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x103218D0
	void Solver::YawAxisParams::SetMaxVelocityDegrees(float value)
	{
		maxVelocity = value * 0.017453292f;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x10321900
	void Solver::YawAxisParams::SetLowspeedDragMaxVelocityDegrees(float value)
	{
		lowspeedDragMaxVelocity = value * 0.017453292f;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x10321930
	void Solver::YawAxisParams::SetLowSpeedDragTimeToStopFromMaxVelocity(float value)
	{
		lowSpeedDragTimeToStopFromMaxVelocity = value;
		UpdateDerivedValues();
	}

	// FUNCTION: ENGINE 0x1031E540
	void Unknown1031E540()
	{
	}

	// FUNCTION: ENGINE 0x1031F950
	void Unknown1031F950()
	{
	}
}

// The engine's copies of the offset and class meta type helpers of the groups, and of the meta types of the members
// the groups' reflection reads directly (the reflection of the groups is in the following unit)
namespace content
{
	typedef proto::HelicopterSolverGenericProperties Generic;
	typedef proto::HelicopterSolverProperties Solver;

	template int MemberOffset<Generic::CameraParams>(Generic::CameraParams* member, int offset);
	template int MemberOffset<Generic::EffectsParams>(Generic::EffectsParams* member, int offset);
	template int MemberOffset<Generic::HealthParams>(Generic::HealthParams* member, int offset);
	template int MemberOffset<Generic::PowerParams>(Generic::PowerParams* member, int offset);
	template int MemberOffset<Generic::RotorParams>(Generic::RotorParams* member, int offset);
	template int MemberOffset<Generic::SoundParams>(Generic::SoundParams* member, int offset);
	template int MemberOffset<Solver::AIParams>(Solver::AIParams* member, int offset);
	template int MemberOffset<Solver::HoverParams>(Solver::HoverParams* member, int offset);
	template int MemberOffset<Solver::LateralAxisLinearParams>(Solver::LateralAxisLinearParams* member, int offset);
	template int MemberOffset<Solver::LateralAxisAngularParams>(Solver::LateralAxisAngularParams* member, int offset);
	template int MemberOffset<Solver::LongitudinalAxisLinearParams>(Solver::LongitudinalAxisLinearParams* member, int offset);
	template int MemberOffset<Solver::LongitudinalAxisAngularParams>(Solver::LongitudinalAxisAngularParams* member, int offset);
	template int MemberOffset<Solver::VerticalAxisParams>(Solver::VerticalAxisParams* member, int offset);
	template int MemberOffset<Solver::YawAxisParams>(Solver::YawAxisParams* member, int offset);
	template ClassMetaType* GetClassMetaType<Generic::SoundParams>();
	template ClassMetaType* GetClassMetaType<Generic::CameraParams>();
	template ClassMetaType* GetClassMetaType<Generic::EffectsParams>();
	template ClassMetaType* GetClassMetaType<Generic::HealthParams>();
	template ClassMetaType* GetClassMetaType<Generic::PowerParams>();
	template ClassMetaType* GetClassMetaType<Generic::RotorParams>();
	template ClassMetaType* GetClassMetaType<Solver::AIParams>();
	template ClassMetaType* GetClassMetaType<Solver::HoverParams>();
	template ClassMetaType* GetClassMetaType<Solver::LateralAxisLinearParams>();
	template ClassMetaType* GetClassMetaType<Solver::LateralAxisAngularParams>();
	template ClassMetaType* GetClassMetaType<Solver::LongitudinalAxisLinearParams>();
	template ClassMetaType* GetClassMetaType<Solver::LongitudinalAxisAngularParams>();
	template ClassMetaType* GetClassMetaType<Solver::VerticalAxisParams>();
	template ClassMetaType* GetClassMetaType<Solver::YawAxisParams>();
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::CameraParams, float, 2>(const char* code);
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::CameraParams, float, 3>(const char* code);
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::CameraParams, float, 4>(const char* code);
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::CameraParams, float, 5>(const char* code);
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 0>(const char* code);
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 1>(const char* code);
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 2>(const char* code);
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 3>(const char* code);
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::EffectsParams, float, 4>(const char* code);
	template PrimitiveMetaType<float>* GetMemberPrimitiveMetaType<Generic::HealthParams, float, 1>(const char* code);
}

// The engine's copy of the reflection's caster of the properties
template class content::LoadInventory::DynamicCaster<proto::HelicopterSolverProperties>;

// Kept copies (compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x103215F0
// FUNCTION: ENGINE 0x1031F640
// FUNCTION: ENGINE 0x1031F650
// FUNCTION: ENGINE 0x1031F660
// FUNCTION: ENGINE 0x1031F670
// FUNCTION: ENGINE 0x1031F680
// FUNCTION: ENGINE 0x1031F690
// FUNCTION: ENGINE 0x1031F6A0
// FUNCTION: ENGINE 0x1031F6B0
// FUNCTION: ENGINE 0x1031F6C0
// FUNCTION: ENGINE 0x1031F6D0
// FUNCTION: ENGINE 0x1031F6E0
// FUNCTION: ENGINE 0x1031F6F0
// FUNCTION: ENGINE 0x1031F700
// FUNCTION: ENGINE 0x1031F710
// FUNCTION: ENGINE 0x1031FD30
// FUNCTION: ENGINE 0x1031F4C0
// FUNCTION: ENGINE 0x1031F500
// FUNCTION: ENGINE 0x1031F540
// FUNCTION: ENGINE 0x1031F580
// FUNCTION: ENGINE 0x1031F5C0
// FUNCTION: ENGINE 0x1031FD90
// FUNCTION: ENGINE 0x1031FDD0
// FUNCTION: ENGINE 0x1031FE10
// FUNCTION: ENGINE 0x1031FE50
// FUNCTION: ENGINE 0x1031FE90
// FUNCTION: ENGINE 0x1031FED0
// FUNCTION: ENGINE 0x1031FF10
// FUNCTION: ENGINE 0x1031FF50
// FUNCTION: ENGINE 0x1031FF90
// FUNCTION: ENGINE 0x1031FFD0
// FUNCTION: ENGINE 0x10316B30

// Kept copies of this unit's member getter and setter classes (content/metatype.h)
// FUNCTION: ENGINE 0x10320D50
// FUNCTION: ENGINE 0x10320D70
// FUNCTION: ENGINE 0x103209F0
// FUNCTION: ENGINE 0x10320A10
// FUNCTION: ENGINE 0x10320A50
// FUNCTION: ENGINE 0x10320A70
// FUNCTION: ENGINE 0x10320AB0
// FUNCTION: ENGINE 0x10320AD0
// FUNCTION: ENGINE 0x10320B70
// FUNCTION: ENGINE 0x10320B90
// FUNCTION: ENGINE 0x10320B10
// FUNCTION: ENGINE 0x10320B30
// FUNCTION: ENGINE 0x10320C30
// FUNCTION: ENGINE 0x10320C50
// FUNCTION: ENGINE 0x10320BD0
// FUNCTION: ENGINE 0x10320BF0
// FUNCTION: ENGINE 0x10320C90
// FUNCTION: ENGINE 0x10320CB0
// FUNCTION: ENGINE 0x10320CF0
// FUNCTION: ENGINE 0x10320D10
// FUNCTION: ENGINE 0x10320DB0
// FUNCTION: ENGINE 0x10320DD0
// FUNCTION: ENGINE 0x1031F600
// FUNCTION: ENGINE 0x10320010
// FUNCTION: ENGINE 0x10320050
// FUNCTION: ENGINE 0x10320090
// FUNCTION: ENGINE 0x103200D0
// FUNCTION: ENGINE 0x10320110
// FUNCTION: ENGINE 0x10320150
// FUNCTION: ENGINE 0x10320190
// FUNCTION: ENGINE 0x103201D0
// FUNCTION: ENGINE 0x10320210
// FUNCTION: ENGINE 0x10320250
// FUNCTION: ENGINE 0x10320290
// FUNCTION: ENGINE 0x103202D0
// FUNCTION: ENGINE 0x10320310
// FUNCTION: ENGINE 0x10320350
// FUNCTION: ENGINE 0x10320390
// FUNCTION: ENGINE 0x103203D0
// FUNCTION: ENGINE 0x10320410
// FUNCTION: ENGINE 0x10320450
// FUNCTION: ENGINE 0x10320490
// FUNCTION: ENGINE 0x103204D0
// FUNCTION: ENGINE 0x10320510
// FUNCTION: ENGINE 0x10320550
// FUNCTION: ENGINE 0x10320590
// FUNCTION: ENGINE 0x103205D0
// FUNCTION: ENGINE 0x10320610
// FUNCTION: ENGINE 0x10320650
// FUNCTION: ENGINE 0x10320690
// FUNCTION: ENGINE 0x103206D0
// FUNCTION: ENGINE 0x10320710
// FUNCTION: ENGINE 0x10320750
// FUNCTION: ENGINE 0x10320790
// FUNCTION: ENGINE 0x103207D0
// FUNCTION: ENGINE 0x10320810
// FUNCTION: ENGINE 0x10320850
// FUNCTION: ENGINE 0x10320890
// FUNCTION: ENGINE 0x103208D0
// FUNCTION: ENGINE 0x10320910
// FUNCTION: ENGINE 0x10320950
// FUNCTION: ENGINE 0x10320990
// FUNCTION: ENGINE 0x103209D0
// FUNCTION: ENGINE 0x10320A30
// FUNCTION: ENGINE 0x10320A90
// FUNCTION: ENGINE 0x10320AF0
// FUNCTION: ENGINE 0x10320B50
// FUNCTION: ENGINE 0x10320BB0
// FUNCTION: ENGINE 0x10320C10
// FUNCTION: ENGINE 0x10320C70
// FUNCTION: ENGINE 0x10320CD0
// FUNCTION: ENGINE 0x10320D30
// FUNCTION: ENGINE 0x10320D90
// FUNCTION: ENGINE 0x10321950
// FUNCTION: ENGINE 0x103219B0
// FUNCTION: ENGINE 0x10321A10
// FUNCTION: ENGINE 0x10321A70
// FUNCTION: ENGINE 0x10321AD0
// FUNCTION: ENGINE 0x10321B50
// FUNCTION: ENGINE 0x10321BD0
// FUNCTION: ENGINE 0x10321C50
// FUNCTION: ENGINE 0x10321CD0
// FUNCTION: ENGINE 0x10321D50
// FUNCTION: ENGINE 0x10321DD0
// FUNCTION: ENGINE 0x10321E50
// FUNCTION: ENGINE 0x10321ED0
// FUNCTION: ENGINE 0x10321F50
// FUNCTION: ENGINE 0x10321FD0
// FUNCTION: ENGINE 0x10322050
// FUNCTION: ENGINE 0x103220D0
// FUNCTION: ENGINE 0x10322150
// FUNCTION: ENGINE 0x103221D0
// FUNCTION: ENGINE 0x10322250
// FUNCTION: ENGINE 0x103222D0
// FUNCTION: ENGINE 0x10322350
// FUNCTION: ENGINE 0x103223D0
// FUNCTION: ENGINE 0x10322450
// FUNCTION: ENGINE 0x103224D0
// FUNCTION: ENGINE 0x10322550
// FUNCTION: ENGINE 0x103225D0
// FUNCTION: ENGINE 0x10322650
// FUNCTION: ENGINE 0x103226D0
// FUNCTION: ENGINE 0x10322750
// FUNCTION: ENGINE 0x103227D0
// FUNCTION: ENGINE 0x10322850
// FUNCTION: ENGINE 0x103228D0
// FUNCTION: ENGINE 0x10322950
// FUNCTION: ENGINE 0x103229D0
// FUNCTION: ENGINE 0x10322A50
// FUNCTION: ENGINE 0x10322AD0
// FUNCTION: ENGINE 0x10322B50
// FUNCTION: ENGINE 0x10322BD0
// FUNCTION: ENGINE 0x10322C50
// FUNCTION: ENGINE 0x10322CD0
// FUNCTION: ENGINE 0x10322D50
// FUNCTION: ENGINE 0x10322DD0
// FUNCTION: ENGINE 0x10322E50
// FUNCTION: ENGINE 0x10322ED0
// FUNCTION: ENGINE 0x10322F50
// FUNCTION: ENGINE 0x10322FD0
// FUNCTION: ENGINE 0x10323050
// FUNCTION: ENGINE 0x103230D0
// FUNCTION: ENGINE 0x10323150
// FUNCTION: ENGINE 0x103240F0
// FUNCTION: ENGINE 0x10324150
// FUNCTION: ENGINE 0x103241B0
// FUNCTION: ENGINE 0x10324210
// FUNCTION: ENGINE 0x10324270
// FUNCTION: ENGINE 0x103242D0
// FUNCTION: ENGINE 0x10324330
// FUNCTION: ENGINE 0x10324390
// FUNCTION: ENGINE 0x103243F0
