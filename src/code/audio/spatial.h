// The 3D sound panner and distance law of the audio library (0x105F9DA0 and 0x105FA680; unit/file name guesses).
// The panner turns a voice's source and listener state into the gains of the seven full-range speakers of the 7.1
// ring (C 0, L/R +-26, Ls/Rs +-100, Lb/Rb +-152.5 degrees) with an equal-power law between neighbouring speakers,
// spreads by the vertical component (every gain becomes g * (1 - v/7) + v/7), writes the distance and the pitch
// ratio of the doppler (345 m/s, clamped 0.5-1.5), and the distance law sets the direct and reverb gains.
#ifndef AUDIO_SPATIAL_H
#define AUDIO_SPATIAL_H

namespace audio
{
	// The fields of the panner's state (the first 0x1e floats of the engine's spatial voice): positions A and B,
	// their velocities, the listener's axes and the voice's parameters. The layout is the one the code reads;
	// the names are guesses except where the use is plain.
	struct SpatialState
	{
		float positionA[3];   // +0x00 (source)
		float velocityA[3];   // +0x0C? read as [3..5] below ([0x0C..0x14]): velocity A
		float positionB[3];   // +0x18 ([6..8]): listener
		float up[3];          // +0x24 ([9..0xB]): listener up axis
		float forward[3];     // +0x30 ([0xC..0xE]): listener forward axis
		float velocityB[3];   // +0x3C ([0xF..0x11]): velocity B
		float doppler;        // +0x48 ([0x12]): the patch's doppler factor
		float unknown50[8];   // +0x4C ([0x13..0x1A])
		bool spatial;         // +0x6C ([0x1B]): cleared at the end
		float distance;       // +0x70 ([0x1C]): distance between the two positions
		float dopplerRatio;   // +0x74 ([0x1D]): playback rate ratio
	};

	// 0x105F9DA0: places the voice in the listener's frame, writes the seven speaker gains (through the panning
	// helper the engine inlines here), the distance and the doppler ratio
	void UpdatePanningAndDoppler(SpatialState* state, float* speakerGains);

	// The distance-law fields (the engine's voice at +0x70..+0x8C or a scratch copy): [0] distance, [1] min,
	// [2] max, [3] unknown, [4] reverb send, [5] direct gain, [6] reverb gain, [7] flag cleared
	struct DistanceState
	{
		float distance;
		float minDistance;
		float maxDistance;
		float unknownC;
		float reverbSend;
		float directGain;
		float reverbGain;
		bool unknownFlag;
	};

	// 0x105FA680: direct = 0.01 ^ ((d - min) / (max - min)), reverb = reverbSend * (1 - t * factor) clamped to
	// [0, reverbSend], both zero beyond max; full up to min
	void UpdateDistanceGains(DistanceState* state, float reverbDistanceFactor);
}

#endif
