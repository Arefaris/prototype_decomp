// The float arrays of the particle generators (unit around 0x10740000 - 0x10748800; the file name is a guess, the
// unit also holds the generators). Names are guesses.
#include <string.h>

#include "code/core/heap.h"
#include "code/pure3d/effects/particledata.h"

namespace pure3d
{
	extern const float gUnsetValue;

	// FUNCTION: ENGINE 0x10742680
	// NONMATCHING: the engine stores the address of the masks in edi after the sixth member store and the last two member stores after it, ours before the first store (70.9 %)
#ifdef NONMATCHING
	ParticleArray::ParticleArray() : unknown0(0), unknown4(0), unknown8(0), unknownC(0), unknown10(0), unknown14(0),
		unknown18(0), unknown1C(0), begin(0), end(0), block(0)
	{
	}
#endif

	// FUNCTION: ENGINE 0x107485C0
	void ParticleArray::Free()
	{
		if (block != 0)
		{
			core::FreeAligned(block);
			block = 0;
		}
		unknown0 = 0;
		unknown4 = 0;
		unknown8 = 0;
		unknownC = 0;
		unknown10 = 0;
		unknown14 = 0;
		unknown18 = 0;
		unknown1C = 0;
		begin = 0;
		end = 0;
	}

	// FUNCTION: ENGINE 0x10748980
	void ParticleArray::MultiplyAdd(const ParticleArray& a, const ParticleArray& b, const ParticleArray& c)
	{
		float* destination = begin;
		const float* y = a.begin;
		const float* x = b.begin;
		const float* z = c.begin;
		float* limit = end;
		for (; destination < limit; destination += 4)
		{
			destination[0] = x[0] * y[0] + z[0];
			destination[1] = x[1] * y[1] + z[1];
			destination[2] = x[2] * y[2] + z[2];
			destination[3] = x[3] * y[3] + z[3];
			x += 4;
			y += 4;
			z += 4;
		}
	}

	// FUNCTION: ENGINE 0x10748460
	ParticleSlotTable::ParticleSlotTable()
	{
		memset(slots0, 0xFF, sizeof(slots0));
		memset(slots1, 0xFF, sizeof(slots1));
		memset(slots2, 0xFF, sizeof(slots2));
		memset(slots3, 0xFF, sizeof(slots3));
	}

	// FUNCTION: ENGINE 0x10748500
	unsigned int ParticleSlotTable::GetSlot(const int& region, int kind)
	{
		unsigned int slot = 0xFF;
		switch (region)
		{
		case 0:
			return slots0[kind];
		case 1:
			return slots1[kind];
		case 2:
			return slots2[kind];
		case 3:
			slot = slots3[kind];
		}
		return slot;
	}

}

namespace core
{
	// FUNCTION: ENGINE 0x10747F10
	template<> int BitField<unsigned int>::CountSet() const
	{
		unsigned int bit0 = mBits;
		unsigned int bit1 = bit0 >> 1;
		unsigned int bit2 = bit0 >> 2;
		unsigned int bit3 = bit0 >> 3;
		int count = 0;
		while (bit0 != 0)
		{
			count = ((bit3 & 1) + (bit2 & 1) + (bit1 & 1)) + ((bit0 & 1) + count);
			bit0 >>= 4;
			bit1 >>= 4;
			bit2 >>= 4;
			bit3 >>= 4;
		}
		return count;
	}
}

namespace pure3d
{
	// FUNCTION: ENGINE 0x10748150
	unsigned int ParticleSlotTable::GetSlot0(int kind)
	{
		return slots0[kind];
	}

	// FUNCTION: ENGINE 0x10748160
	unsigned int ParticleSlotTable::GetSlot1(int kind)
	{
		return slots1[kind];
	}

	// FUNCTION: ENGINE 0x10748170
	unsigned int ParticleSlotTable::GetSlot2(int kind)
	{
		return slots2[kind];
	}

	// FUNCTION: ENGINE 0x10748180
	unsigned int ParticleSlotTable::GetSlot3(int kind)
	{
		return slots3[kind];
	}

	// FUNCTION: ENGINE 0x1074AA20
	// NONMATCHING: the engine does not unroll the loop over the three kinds of the last region (54.1 %)
#ifdef NONMATCHING
	void ParticleSlotTable::Build(const ParticleMasks& masks)
	{
		unsigned int mask0 = masks.bits0.GetBits();
		unsigned int mask2 = masks.bits2.GetBits();
		unsigned int mask3 = masks.bits3.GetBits();
		unsigned int next0 = 0;
		unsigned int next2 = 0;
		unsigned int next3 = 0;
		unsigned int bit = 1;
		for (unsigned int i = 0; i < 13; i++)
		{
			slots0[i] = (mask0 & bit) != 0 ? next0++ : 0xFF;
			bit *= 2;
		}
		bit = 1;
		for (unsigned int i = 0; i < 26; i++)
		{
			slots2[i] = (mask2 & bit) != 0 ? next2++ : 0xFF;
			bit *= 2;
		}
		bit = 1;
		for (unsigned int i = 0; i < 3; i++)
		{
			slots3[i] = (mask3 & bit) != 0 ? next3++ : 0xFF;
			bit *= 2;
		}
		this->masks = masks;
	}
#endif

	// FUNCTION: ENGINE 0x10748600
	// NONMATCHING: the engine's register choice follows from BitField::CountSet's body, which stays declared only (93.5 %)
#ifdef NONMATCHING
	unsigned int ParticleArray::GetBlockSize(const ParticleMasks& masks)
	{
		int count = masks.bits3.CountSet();
		count += masks.bits1.CountSet();
		count = masks.bits2.CountSet() + count * 4;
		count += masks.bits0.CountSet() * 3;
		return (count * 8 + 0xF) & 0xFFFFFFF0;
	}
#endif

	// FUNCTION: ENGINE 0x10748640
	// NONMATCHING: the engine counts the bits of the first mask before the others (43 %)
#ifdef NONMATCHING
	void ParticleArray::SetBlock(const ParticleMasks& masks, void* memory, unsigned int size)
	{
		this->masks = masks;
		char* start = (char*)memory;
		int count0 = this->masks.bits0.CountSet();
		int count1 = this->masks.bits1.CountSet();
		int count2 = this->masks.bits2.CountSet();
		int count3 = this->masks.bits3.CountSet();
		unknown4 = (ParticleRange3*)(start + count0 * 0x18);
		unknown8 = (ParticleRange4*)unknown4;
		unknownC = (ParticleRange4*)((char*)unknown8 + count1 * 0x20);
		unknown10 = (ParticleRange1*)unknownC;
		unknown14 = (ParticleRange1*)((char*)unknown10 + count2 * 8);
		unknown18 = (ParticleWordRange4*)unknown14;
		unknown1C = (ParticleWordRange4*)((char*)unknown18 + count3 * 0x20);
		unknown0 = (ParticleRange3*)start;
		begin = (float*)start;
		end = (float*)(start + size);
		memset(memory, 0, size);
	}
#endif

	// FUNCTION: ENGINE 0x1074AB30
	void ParticleArray::Allocate(const ParticleMasks& masks)
	{
		unsigned int size = GetBlockSize(masks);
		block = core::HeapAllocAligned(core::GetCurrentHeap(), size, 0x10);
		SetBlock(masks, block, size);
	}

	// FUNCTION: ENGINE 0x10748190
	float* ParticleArray::GetFirst1(int index)
	{
		return unknown8[index].first;
	}

	// FUNCTION: ENGINE 0x107481A0
	float* ParticleArray::GetSecond1(int index)
	{
		return unknown8[index].second;
	}

	// FUNCTION: ENGINE 0x107481E0
	unsigned int* ParticleArray::GetFirst3(int index)
	{
		return unknown18[index].first.words;
	}

	// FUNCTION: ENGINE 0x107481F0
	unsigned int* ParticleArray::GetSecond3(int index)
	{
		return unknown18[index].second.words;
	}

	// FUNCTION: ENGINE 0x107481C0
	float ParticleArray::GetFirst2(int index)
	{
		return unknown10[index].first;
	}

	// FUNCTION: ENGINE 0x107481D0
	float ParticleArray::GetSecond2(int index)
	{
		return unknown10[index].second;
	}

	// FUNCTION: ENGINE 0x10748210
	void ParticleArray::SetFirst0(int index, const float* value)
	{
		ParticleRange3& range = unknown0[index];
		range.first[0] = value[0];
		range.first[1] = value[1];
		range.first[2] = value[2];
	}

	// FUNCTION: ENGINE 0x10748240
	void ParticleArray::SetSecond0(int index, const float* value)
	{
		float* destination = unknown0[index].second;
		destination[0] = value[0];
		destination[1] = value[1];
		destination[2] = value[2];
	}

	// FUNCTION: ENGINE 0x10748270
	void ParticleArray::SetFirst1(int index, const float* value)
	{
		ParticleRange4& range = unknown8[index];
		range.first[0] = value[0];
		range.first[1] = value[1];
		range.first[2] = value[2];
		range.first[3] = value[3];
	}

	// FUNCTION: ENGINE 0x107482A0
	void ParticleArray::SetSecond1(int index, const float* value)
	{
		float* destination = unknown8[index].second;
		destination[0] = value[0];
		destination[1] = value[1];
		destination[2] = value[2];
		destination[3] = value[3];
	}

	// FUNCTION: ENGINE 0x107482D0
	void ParticleArray::SetFirst2(int index, const float* value)
	{
		unknown10[index].first = *value;
	}

	// FUNCTION: ENGINE 0x107482F0
	void ParticleArray::SetSecond2(int index, const float* value)
	{
		unknown10[index].second = *value;
	}

	// FUNCTION: ENGINE 0x10748310
	void ParticleArray::SetFirst3(int index, const unsigned int* value)
	{
		ParticleWordRange4& range = unknown18[index];
		range.first.words[0] = value[0];
		range.first.words[1] = value[1];
		range.first.words[2] = value[2];
		range.first.words[3] = value[3];
	}

	// FUNCTION: ENGINE 0x10748340
	void ParticleArray::SetSecond3(int index, const unsigned int* value)
	{
		unsigned int* destination = unknown18[index].second.words;
		destination[0] = value[0];
		destination[1] = value[1];
		destination[2] = value[2];
		destination[3] = value[3];
	}

	// FUNCTION: ENGINE 0x10748B90
	// NONMATCHING: the engine loads the end pointer before the begin pointer (30.6 %)
#ifdef NONMATCHING
	void ParticleArray::CopyValues(const ParticleArray& other)
	{
		unsigned int size = (end - begin) * sizeof(float);
		memcpy(begin, other.begin, size);
	}
#endif

	// FUNCTION: ENGINE 0x10748BC0
	void ParticleArray::Fill(float value)
	{
		float* p = begin;
		float* limit = end;
		for (; p < limit; p += 4)
		{
			p[0] = value;
			p[1] = value;
			p[2] = value;
			p[3] = value;
		}
	}

	// FUNCTION: ENGINE 0x107426D0
	ParticleAttributes::ParticleAttributes() : apply(false)
	{
	}

	// FUNCTION: ENGINE 0x10740E10
	ParticleAttributes::~ParticleAttributes()
	{
	}

	// FUNCTION: ENGINE 0x10748BF0
	void ParticleAttributes::ResetValues()
	{
		unknown3C.Fill(gUnsetValue);
		unknown78.Fill(gUnsetValue);
		scale.Fill(1.0f);
		offset.Fill(0.0f);
	}

	// FUNCTION: ENGINE 0x107490B0
	void ParticleAttributes::ApplyValues()
	{
		if (apply)
		{
			values.MultiplyAdd(values, scale, offset);
		}
	}

	// FUNCTION: ENGINE 0x10748C40
	bool ParticleAttributes::GetRange0(int kind, float* out)
	{
		unsigned int slot = slots.slots0[kind];
		if (slot != 0xFF)
		{
			const ParticleRange3& range = values.unknown0[slot];
			out[0] = range.first[0];
			out[1] = range.first[1];
			out[2] = range.first[2];
			out[3] = range.second[0];
			out[4] = range.second[1];
			out[5] = range.second[2];
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10748C90
	bool ParticleAttributes::GetDefault1(int kind, float* out)
	{
		unsigned int slot = slots.slots1[kind];
		if (slot == 0xFF)
		{
			out[0] = values.unknown8[slot].first[0];
			out[1] = values.unknown8[slot].first[1];
			out[2] = values.unknown8[slot].first[2];
			out[3] = values.unknown8[slot].first[3];
			out[4] = values.unknown8[slot].second[0];
			out[5] = values.unknown8[slot].second[1];
			out[6] = values.unknown8[slot].second[2];
			out[7] = values.unknown8[slot].second[3];
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10748D00
	bool ParticleAttributes::GetRange2(int kind, float* out)
	{
		unsigned int slot = slots.slots2[kind];
		if (slot != 0xFF)
		{
			const ParticleRange1& range = values.unknown10[slot];
			out[0] = range.first;
			out[1] = range.second;
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10748D40
	bool ParticleAttributes::GetRange3(int kind, ParticleWordRange4* out)
	{
		unsigned int slot = slots.slots3[kind];
		if (slot != 0xFF)
		{
			out->first = values.unknown18[slot].first;
			out->second = values.unknown18[slot].second;
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10748DB0
	// NONMATCHING: the engine copies the cases for the second values to the shared copy after the cases for the first (43.6 %)
#ifdef NONMATCHING
	bool ParticleAttributes::GetRange0Part(int kind, int part, float* out)
	{
		unsigned int slot = slots.slots0[kind];
		if (slot == 0xFF)
		{
			return false;
		}
		const ParticleRange3* base;
		const float* source;
		switch (part)
		{
		case 0:
			base = values.unknown0;
			break;
		case 1:
			source = values.unknown0[slot].second;
			goto copy;
		case 2:
			base = unknown3C.unknown0;
			break;
		case 3:
			source = unknown3C.unknown0[slot].second;
			goto copy;
		case 4:
			base = unknown78.unknown0;
			break;
		case 5:
			source = unknown78.unknown0[slot].second;
			goto copy;
		default:
			return false;
		}
		source = base[slot].first;
	copy:
		out[0] = source[0];
		out[1] = source[1];
		out[2] = source[2];
		return true;
	}
#endif

	// FUNCTION: ENGINE 0x10748F30
	bool ParticleAttributes::GetRange2Part(int kind, int part, float* out)
	{
		unsigned int slot = slots.slots2[kind];
		if (slot != 0xFF)
		{
			switch (part)
			{
			case 0:
				*out = values.unknown10[slot].first;
				return true;
			case 1:
				*out = values.unknown10[slot].second;
				return true;
			case 2:
				*out = unknown3C.unknown10[slot].first;
				return true;
			case 3:
				*out = unknown3C.unknown10[slot].second;
				return true;
			case 4:
				*out = unknown78.unknown10[slot].first;
				return true;
			case 5:
				*out = unknown78.unknown10[slot].second;
			}
		}
		return true;
	}

	// FUNCTION: ENGINE 0x10748FE0
	// NONMATCHING: one case keeps the offset in edx where the engine reuses ecx (99 %)
#ifdef NONMATCHING
	bool ParticleAttributes::GetRange3Part(int kind, int part, ParticleWord4* out)
	{
		unsigned int slot = slots.slots3[kind];
		if (slot != 0xFF)
		{
			const ParticleWord4* source;
			switch (part)
			{
			case 0:
				source = &values.unknown18[slot].first;
				break;
			case 1:
				source = &values.unknown18[slot].second;
				break;
			case 2:
				source = &unknown3C.unknown18[slot].first;
				break;
			case 3:
				source = &unknown3C.unknown18[slot].second;
				break;
			case 4:
				*out = unknown78.unknown18[slot].first;
				return true;
			case 5:
				source = &unknown78.unknown18[slot].second;
				break;
			default:
				return true;
			}
			*out = *source;
		}
		return true;
	}
#endif

	// FUNCTION: ENGINE 0x1074D140
	ParticleCurveSet::~ParticleCurveSet()
	{
		lists.Clear();
		if (block != 0)
		{
			core::FreeAligned(block);
		}
	}

	// FUNCTION: ENGINE 0x1074A980
	ParticleGeneratorData::ParticleGeneratorData(unsigned int unused) : arrays(0)
	{
	}

	// FUNCTION: ENGINE 0x1074D1E0
	ParticleGeneratorData::~ParticleGeneratorData()
	{
		if (arrays != 0)
		{
			delete arrays;
		}
		arrays = 0;
	}

	// FUNCTION: ENGINE 0x10740D70
	void Unknown10740D70()
	{
	}

	// FUNCTION: ENGINE 0x10740D80
	void Unknown10740D80()
	{
	}

	// FUNCTION: ENGINE 0x1074A9A0
	void Unknown1074A9A0()
	{
	}

	// FUNCTION: ENGINE 0x1074A9B0
	void Unknown1074A9B0()
	{
	}

	// FUNCTION: ENGINE 0x1074A9C0
	void Unknown1074A9C0()
	{
	}

	// FUNCTION: ENGINE 0x1074A9D0
	void Unknown1074A9D0()
	{
	}

	// FUNCTION: ENGINE 0x10747C60
	int Unknown10747C60()
	{
		return 13;
	}

	// FUNCTION: ENGINE 0x10747CB0
	int Unknown10747CB0()
	{
		return 1;
	}

	// FUNCTION: ENGINE 0x10747D00
	int Unknown10747D00()
	{
		return 26;
	}

	// FUNCTION: ENGINE 0x10747D50
	int Unknown10747D50()
	{
		return 3;
	}

	// FUNCTION: ENGINE 0x10748120
	void Unknown10748120()
	{
	}

	// FUNCTION: ENGINE 0x10748130
	void Unknown10748130()
	{
	}

	// FUNCTION: ENGINE 0x10748140
	void Unknown10748140()
	{
	}

	// FUNCTION: ENGINE 0x100C0F00 @ public: virtual void * __thiscall pure3d::RefCounted::`scalar deleting destructor'(unsigned int)
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10740D40
// FUNCTION: ENGINE 0x1074BFC0
// FUNCTION: ENGINE 0x1074C090
// FUNCTION: ENGINE 0x1074D1C0
// FUNCTION: ENGINE 0x1074D220

// Copies the unit emits of inline functions, template members and compiler-generated functions
// FUNCTION: ENGINE 0x102E8920
