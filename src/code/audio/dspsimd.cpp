// The vector helpers of the audio DSP code (the unit around 0x105E4C40 - 0x105EAC70; names guessed): four-wide
// operations on SSE registers that the engine keeps out of line, and the loops that apply them to blocks of floats.
#include <xmmintrin.h>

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
}
