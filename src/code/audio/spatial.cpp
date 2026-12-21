// The 3D sound panner and distance law (0x105F9DA0, 0x105FA680; unit/file name guesses). The engine keeps the
// constants as statics: 1/7 = 0.14285715 (spread), 345 m/s (speed of sound, 344.99 caps), 0.5/1.5 (doppler clamp),
// 0.036363635 = 1/27.5, 0.01904762 = 1/52.5, 0.013513514 = 1/74 and 0.03846154 = 1/26 degrees (the speaker
// sectors), 152.5, 100 and 26 degrees, 1e-5 (near-zero distance), 360 degrees.
#include "code/audio/spatial.h"

#include <math.h>

namespace audio
{
	namespace
	{
		static const float SPEED_OF_SOUND = 345.0f;
		static const float SPREAD_FRACTION = 1.0f / 7.0f;
		static const float EPSILON = 1e-5f;

		float Clamp01(float value)
		{
			if (value < 0.0f)
				return 0.0f;
			if (value > 1.0f)
				return 1.0f;
			return value;
		}

		float ClampSymmetric(float value)
		{
			if (value < -1.0f)
				return -1.0f;
			if (value > 1.0f)
				return 1.0f;
			return value;
		}

		// Equal-power gains of two neighbouring speakers of the ring (0x105F9D40): x is the position across the
		// sector, -1..1; the first speaker gets sqrt(0.5 - 0.5x), the second sqrt(0.5 + 0.5x)
		void EqualPowerPair(float x, float& first, float& second)
		{
			first = sqrtf(0.5f - 0.5f * x);
			second = sqrtf(0.5f + 0.5f * x);
		}
	}

	// FUNCTION: ENGINE 0x105F9DA0
	// NONMATCHING: the engine inlines the vector helpers and the seven speaker writes into this function; the body
	// below is the same arithmetic and order. The speaker ring sits in the horizontal plane of the listener's
	// frame (C 0, L/R 26, Ls/Rs 100, Lb/Rb 152.5 degrees); speakerGains[0..6] receive C, L, R, Ls, Rs, Lb, Rb
	// (LFE stays 0). The azimuth is normalised to 0..360 degrees and mapped to the sector, whose x runs from -1 to 1.
#ifdef NONMATCHING
	void UpdatePanningAndDoppler(SpatialState* state, float* speakerGains)
	{
		const float dx = state->positionB[0] - state->positionA[0];
		const float dy = state->positionB[1] - state->positionA[1];
		const float dz = state->positionB[2] - state->positionA[2];
		const float length = sqrtf(dx * dx + dy * dy + dz * dz);

		// The vertical part: |cosine to the listener's up axis|, clamped to 0..1; every speaker gain becomes
		// g * (1 - v/7) + v/7 afterwards
		float vertical = 0.0f;
		if (length > EPSILON)
			vertical = fabsf((state->up[0] * dx + state->up[1] * dy + state->up[2] * dz) / length);
		vertical = Clamp01(vertical);

		// Remove the up component to get the horizontal direction of the source in the listener's frame; its
		// projection onto the listener's forward/side axes gives the azimuth
		const float upProjection = state->up[0] * dx + state->up[1] * dy + state->up[2] * dz;
		const float hx = dx - state->up[0] * (upProjection / length);
		const float hy = dy - state->up[1] * (upProjection / length);
		const float hz = dz - state->up[2] * (upProjection / length);
		const float horizontal = sqrtf(hx * hx + hy * hy + hz * hz);
		float forwardComponent = 0.0f;
		float sideComponent = 0.0f;
		if (horizontal > EPSILON)
		{
			forwardComponent = (state->forward[0] * hx + state->forward[1] * hy + state->forward[2] * hz) / horizontal;
			sideComponent = (state->forward[1] * state->up[2] - state->forward[2] * state->up[1]) * hx
				+ (state->forward[2] * state->up[0] - state->forward[0] * state->up[2]) * hy
				+ (state->forward[0] * state->up[1] - state->forward[1] * state->up[0]) * hz;
			sideComponent /= horizontal;
		}
		float azimuth = 0.0f;
		if (horizontal > EPSILON && (fabsf(forwardComponent) > EPSILON || fabsf(sideComponent) > EPSILON))
		{
			// degrees in [0, 360): atan2(side, forward), forward is 0 degrees, left is negative
			const float pi = 3.14159265358979323846f;
			azimuth = atan2f(sideComponent, forwardComponent) * (180.0f / pi);
			if (azimuth < 0.0f)
				azimuth += 360.0f;
		}

		float gains[7] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
		// The ring's sectors and speaker order: C is the centre (0); L/R at +-26; Ls/Rs at +-100; Lb/Rb at +-152.5
		if (length <= EPSILON)
			gains[0] = 1.0f; // at the listener: straight ahead; straight up/down has no horizontal base gain
		else if (horizontal > EPSILON)
		{
			// Signed angle -180..180 (positive = right of straight ahead)
			const float angle = azimuth > 180.0f ? azimuth - 360.0f : azimuth;
			const float absAngle = fabsf(angle);
			if (absAngle <= 26.0f)
			{
				// C (0) <-> L/R (26): x runs -1..1 across the sector (x = angle/26*2 - 1)
				const float x = ClampSymmetric(absAngle / 26.0f * 2.0f - 1.0f);
				EqualPowerPair(x, gains[0], gains[angle >= 0.0f ? 2 : 1]);
			}
			else if (absAngle <= 100.0f)
			{
				const float x = ClampSymmetric((absAngle - 26.0f) / 74.0f * 2.0f - 1.0f);
				EqualPowerPair(x, gains[angle >= 0.0f ? 2 : 1], gains[angle >= 0.0f ? 4 : 3]);
			}
			else if (absAngle <= 152.5f)
			{
				const float x = ClampSymmetric((absAngle - 100.0f) / 52.5f * 2.0f - 1.0f);
				EqualPowerPair(x, gains[angle >= 0.0f ? 4 : 3], gains[angle >= 0.0f ? 6 : 5]);
			}
			else
			{
				// From Lb/Rb (152.5) to the middle behind the listener (180): half a sector, x runs -1..0
				const float x = ClampSymmetric((absAngle - 180.0f) / 27.5f);
				EqualPowerPair(x, gains[angle >= 0.0f ? 6 : 5], gains[angle >= 0.0f ? 5 : 6]);
			}
		}
		const float spread = vertical * SPREAD_FRACTION;
		const float remaining = 1.0f - spread;
		for (int speaker = 0; speaker < 7; ++speaker)
			speakerGains[speaker] = gains[speaker] * remaining + spread;

		state->distance = length;

		// Doppler: radial speed of the difference of the two velocities along the source-listener line, times the
		// patch's doppler factor; approaching raises the pitch (345 / (345 - u)), receding lowers it
		// ((345 + u) / 345); |u| capped just below 345 and the ratio to [0.5, 1.5]
		const float relativeX = state->velocityB[0] - state->velocityA[0];
		const float relativeY = state->velocityB[1] - state->velocityA[1];
		const float relativeZ = state->velocityB[2] - state->velocityA[2];
		float radial = 0.0f;
		if (length > EPSILON)
			radial = (relativeX * dx + relativeY * dy + relativeZ * dz) / length * -1.0f;
		float ratio = radial * state->doppler;
		if (ratio <= 0.0f)
		{
			if (ratio == 0.0f)
			{
				state->dopplerRatio = 1.0f;
				state->spatial = false;
				return;
			}
			if (ratio <= -344.99f)
				ratio = -344.99f;
			state->dopplerRatio = 1.0f / (SPEED_OF_SOUND / (ratio + SPEED_OF_SOUND));
		}
		else
		{
			if (ratio >= 344.99f)
				ratio = 344.99f;
			state->dopplerRatio = SPEED_OF_SOUND / (SPEED_OF_SOUND - ratio);
		}
		if (state->dopplerRatio < 0.5f)
			state->dopplerRatio = 0.5f;
		else if (state->dopplerRatio > 1.5f)
			state->dopplerRatio = 1.5f;
		state->spatial = false;
	}
#endif

	// FUNCTION: ENGINE 0x105FA680
	// NONMATCHING: not mapped in symbols.txt
#ifdef NONMATCHING
	void UpdateDistanceGains(DistanceState* state, float reverbDistanceFactor)
	{
		float direct = 0.0f;
		float reverb = 0.0f;
		if (state->maxDistance >= state->minDistance)
		{
			if (state->distance < state->maxDistance)
			{
				if (state->distance < state->minDistance)
				{
					direct = 1.0f;
					reverb = state->reverbSend;
				}
				else
				{
					const float t = (state->distance - state->minDistance) / (state->maxDistance - state->minDistance);
					direct = powf(0.01f, t);
					float t2 = 1.0f - ((state->maxDistance - state->distance) / (state->maxDistance - state->minDistance)) * reverbDistanceFactor;
					t2 *= state->reverbSend;
					if (t2 < 0.0f)
						t2 = 0.0f;
					else if (t2 > state->reverbSend)
						t2 = state->reverbSend;
					reverb = t2;
				}
			}
		}
		state->directGain = direct;
		state->reverbGain = reverb;
		state->unknownFlag = false;
	}
#endif
}
