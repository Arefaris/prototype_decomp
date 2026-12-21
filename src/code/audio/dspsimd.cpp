// The vector helpers of the audio DSP code (the unit around 0x105E4C40 - 0x105EAC70; names guessed): four-wide
// operations on SSE registers that the engine keeps out of line, and the loops that apply them to blocks of floats.
#include <math.h>
#include <xmmintrin.h>

namespace audio
{
	extern const float gZero;
}

namespace dsp
{
	// FUNCTION: ENGINE 0x105E4C40
	__m128 SplatFloat(const float* value)
	{
		return _mm_set1_ps(*value);
	}

	// FUNCTION: ENGINE 0x105E4C60
	__m128 LoadVector(const float* source)
	{
		return _mm_load_ps(source);
	}

	// FUNCTION: ENGINE 0x105E4C70
	__m128 AddVectors(const __m128& a, const __m128& b)
	{
		return _mm_add_ps(a, b);
	}

	// FUNCTION: ENGINE 0x105E4C90
	__m128 MultiplyVectors(const __m128& a, const __m128& b)
	{
		return _mm_mul_ps(a, b);
	}

	// FUNCTION: ENGINE 0x105E4CB0
	void StoreVector(__m128* destination, const __m128& value)
	{
		_mm_store_ps((float*)destination, value);
	}

	// FUNCTION: ENGINE 0x105E8580
	__m128 MultiplyAddVectors(const __m128& a, const __m128& b, const __m128& c)
	{
		return _mm_add_ps(_mm_mul_ps(a, b), c);
	}

	// FUNCTION: ENGINE 0x105E9930
	void AddBlock(float* destination, const float* source, unsigned int count)
	{
		for (unsigned int i = 0; i < count; i += 4)
		{
			__m128 a = _mm_load_ps(source + i);
			__m128 b = _mm_load_ps(destination + i);
			_mm_store_ps(destination + i, _mm_add_ps(a, b));
		}
	}

	// FUNCTION: ENGINE 0x105E9970
	void ScaleBlock(float* destination, float scale, unsigned int count)
	{
		__m128 factor = _mm_set1_ps(scale);
		for (unsigned int i = 0; i < count; i += 4)
		{
			_mm_store_ps(destination + i, _mm_mul_ps(_mm_load_ps(destination + i), factor));
		}
	}

	// FUNCTION: ENGINE 0x105E99B0
	void ScaleBlockTo(const float* source, float* destination, float scale, unsigned int count)
	{
		__m128 factor = _mm_set1_ps(scale);
		for (unsigned int i = 0; i < count; i += 4)
		{
			_mm_store_ps(destination + i, _mm_mul_ps(_mm_load_ps(source + i), factor));
		}
	}

	// FUNCTION: ENGINE 0x105EA640
	void MultiplyBlock(float* destination, const float* source, unsigned int count)
	{
		for (unsigned int i = 0; i < count; i += 4)
		{
			__m128 a = _mm_load_ps(source + i);
			__m128 b = _mm_load_ps(destination + i);
			_mm_store_ps(destination + i, _mm_mul_ps(a, b));
		}
	}

	// FUNCTION: ENGINE 0x105EAC30
	void OffsetBlock(float* destination, float offset, unsigned int count)
	{
		__m128 value = _mm_set1_ps(offset);
		for (unsigned int i = 0; i < count; i += 4)
		{
			_mm_store_ps(destination + i, _mm_add_ps(_mm_load_ps(destination + i), value));
		}
	}

	// FUNCTION: ENGINE 0x105EA680
	float Absolute(float value)
	{
		return fabsf(value);
	}

	// FUNCTION: ENGINE 0x105EA690
	float SelectIfNotLess(float first, float second, float whenNotLess, float whenLess)
	{
		return (second - first >= audio::gZero) ? whenNotLess : whenLess;
	}

	// FUNCTION: ENGINE 0x105EA6D0
	float SelectIfLess(float first, float second, float whenLess, float whenNotLess)
	{
		return (second - first >= audio::gZero) ? whenNotLess : whenLess;
	}

	// FUNCTION: ENGINE 0x105EB080
	unsigned short SwapBytes(unsigned short value)
	{
		unsigned int low = (unsigned char)value << 8;
		unsigned int high = value >> 8;
		return (unsigned short)(low | high);
	}

	// FUNCTION: ENGINE 0x105EB0A0
	int MaskSelect(int mask, int first, int second)
	{
		return (mask & first) | (~mask & second);
	}

	// FUNCTION: ENGINE 0x105EB0C0
	int GreaterMask(int first, int second)
	{
		return (second - first) >> 31;
	}

	static __forceinline int InlineMaskSelect(int mask, int first, int second)
	{
		return (mask & first) | (~mask & second);
	}

	static __forceinline int InlineGreaterMask(int first, int second)
	{
		return (second - first) >> 31;
	}

	// FUNCTION: ENGINE 0x105EB0D0
	int ClampMasked(int value, int low, int high)
	{
		int upper = InlineMaskSelect(InlineGreaterMask(high, value), value, high);
		return InlineMaskSelect(InlineGreaterMask(upper, low), upper, low);
	}

	// The IMA ADPCM tables of the engine (the step sizes and the index adjustment of each code)
	extern const int gAdpcmStepSizes[89];
	extern const int gAdpcmIndexAdjustments[16];

	// FUNCTION: ENGINE 0x105EB110
	int DecodeAdpcmNibble(unsigned int nibble, int* stepIndex, int* sample)
	{
		int step = gAdpcmStepSizes[*stepIndex];
		int difference = (InlineMaskSelect(InlineGreaterMask(nibble & 1, 0), step >> 2, 0)
			+ InlineMaskSelect(InlineGreaterMask(nibble & 2, 0), step >> 1, 0)
			+ InlineMaskSelect(InlineGreaterMask(nibble & 4, 0), step, 0)) + (step >> 3);
		int signMask = InlineGreaterMask(nibble & 8, 0);
		difference = InlineMaskSelect(signMask, -difference, difference);
		int value = difference + *sample;
		value = InlineMaskSelect(InlineGreaterMask(0x7FFF, value), value, 0x7FFF);
		value = InlineMaskSelect(InlineGreaterMask(value, -0x8000), value, -0x8000);
		*sample = value;
		int index = gAdpcmIndexAdjustments[nibble] + *stepIndex;
		index = InlineMaskSelect(InlineGreaterMask(0x58, index), index, 0x58);
		*stepIndex = InlineMaskSelect(InlineGreaterMask(index, 0), index, 0);
		return *sample;
	}

	// FUNCTION: ENGINE 0x105E9A10
	void Unknown105E9A10()
	{
	}

	// FUNCTION: ENGINE 0x105E9A20
	void Unknown105E9A20()
	{
	}

	// FUNCTION: ENGINE 0x105EAC80
	void Unknown105EAC80()
	{
	}

	// FUNCTION: ENGINE 0x105EACA0
	void Unknown105EACA0()
	{
	}

	struct Unknown105E9210
	{
		void Unknown105E9210Method(unsigned int* pair);

		unsigned int value;  // 0
	};

	// FUNCTION: ENGINE 0x105E9210
	void Unknown105E9210::Unknown105E9210Method(unsigned int* pair)
	{
		pair[0] = value & 0xFFF;
		pair[1] = 0;
	}
}

#ifdef NONMATCHING
namespace audio
{
	// The level meter of a channel block (0x105E85B0): the root of the mean square of 256 floats (32 groups of 8)
	// DRAFT: ENGINE 0x105E85B0
	// NONMATCHING: not mapped in symbols.txt
	void ComputeChannelLevel(const float* block, float* level)
	{
		float sum = 0.0f;
		for (int group = 0; group < 32; group++)
		{
			for (int i = 0; i < 8; i++)
			{
				float value = block[group * 8 + i];
				sum += value * value;
			}
		}
		// 0.00390625 = 1 / 256
		*level = sqrtf(sum * 0.00390625f);
	}

	// The state of a voice's fade (the engine's fields at +0x50..+0x68): mode (1 fade in, 2 fade out), fade in
	// and out in milliseconds, the sample rate, an unused float and the current gain; the byte at +0x18 is set
	// when the fade has run its course (one block after reaching the end)
	struct FadeState
	{
		int mode;
		float fadeInMs;
		float fadeOutMs;
		float sampleRate;
		float unknown10;
		float gain;
		bool done;
	};

	// DRAFT: ENGINE 0x105E8650
	// NONMATCHING: not mapped in symbols.txt
	void AdvanceFade(FadeState* fade)
	{
		// 512 = the block length, 0.001 = milliseconds to seconds
		float step = 1.0f;
		float limit = 1.0f;
		bool keep;
		bool atEnd;
		if (fade->mode == 1)
		{
			if (fade->fadeInMs > 0.0f)
				step = 512.0f / (fade->fadeInMs * 0.001f * fade->sampleRate);
			step = step + fade->gain;
			atEnd = step == 1.0f;
			keep = step < 1.0f;
			limit = 1.0f;
		}
		else if (fade->mode == 2)
		{
			limit = 0.0f;
			if (fade->fadeOutMs > 0.0f)
				step = 512.0f / (fade->fadeOutMs * 0.001f * fade->sampleRate);
			step = fade->gain - step;
			atEnd = step == 0.0f;
			keep = 0.0f < step;
		}
		else
		{
			fade->done = true;
			return;
		}
		fade->gain = step;
		if (keep || atEnd)
			return;
		fade->gain = limit;
		fade->done = true;
	}
}
#endif
