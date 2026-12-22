// engine::driving::HelicopterIntention: what the controls ask of a helicopter (0x1093ACF0 - 0x1093AE30, in front of
// the helicopter's flight model; no assert path, file name guessed).
#include "code/engine/driving/vehicleintentionbehaviour.h"
#include "code/engine/driving/carattributes.h"
#include "code/math/mathutils.h"

namespace choreo
{
	// -1.0f in the pooled constants (name guess)
	extern const float gMinusOne;
}

namespace engine
{
	namespace driving
	{
		// FUNCTION: ENGINE 0x1093ACD0
		HelicopterIntention::HelicopterIntention()
		{
			pitch = 0.0f;
			roll = 0.0f;
			turn = 0.0f;
		}

		// FUNCTION: ENGINE 0x1093ACF0
		void HelicopterIntention::Reset()
		{
			pitch = 0.0f;
			roll = 0.0f;
			turn = 0.0f;
		}

		// FUNCTION: ENGINE 0x1093AD20
		void HelicopterIntention::SetPitch(float value)
		{
			pitch = math::Clamp(value, choreo::gMinusOne, gOne);
		}

		// FUNCTION: ENGINE 0x1093AD80
		void HelicopterIntention::SetRoll(float value)
		{
			roll = math::Clamp(value, choreo::gMinusOne, gOne);
		}

		// FUNCTION: ENGINE 0x1093ADE0
		void HelicopterIntention::SetTurn(float value)
		{
			turn = math::Clamp(value, choreo::gMinusOne, gOne);
		}
	}
}
