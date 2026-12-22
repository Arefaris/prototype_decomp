// The data types of the particle update code of pure3d (code/pure3d/effects/src/particles.cpp): the float arrays the
// generators keep their attributes in, the tables that say where each attribute of a particle block starts, the
// update data a system state is advanced with, and the channel wrappers a state animates its parameters with.
// Layouts follow what the update code reads; names are guesses unless the RTTI gives them.
#ifndef PURE3D_EFFECTS_PARTICLEDATA_H
#define PURE3D_EFFECTS_PARTICLEDATA_H

#include <new>

#include "code/core/bitfield.h"
#include "code/core/name.h"
#include "code/math/vector.h"
#include "code/pure3d/channel.h"
#include "code/pure3d/effects/multiarray.h"
#include "code/pure3d/entity.h"

namespace pure3d
{
	class ParticleUpdateData;

	// The frame a particle shows, the frame it fades to and the blend between the two (12 bytes per particle)
	struct ParticleFrameBlend
	{
		float from;
		float to;
		float blend;
	};

	// The elements of the four regions of a particle array: two three-component values (13 kinds), two four-component
	// values (one kind, and three kinds), two floats (26 kinds). Names are guesses.
	struct ParticleRange3
	{
		float first[3];
		float second[3];
	};

	struct ParticleRange4
	{
		float first[4];
		float second[4];
	};

	struct ParticleRange1
	{
		float first;
		float second;
	};

	// The fourth region copies its values as words
	struct ParticleWord4
	{
		unsigned int words[4];
	};

	struct ParticleWordRange4
	{
		ParticleWord4 first;
		ParticleWord4 second;
	};

	// Which kinds of attribute a particle array holds (one mask per region, 0x10 bytes; the name is a guess)
	struct ParticleMasks
	{
		ParticleMasks()
		{
		}

		ParticleMasks& operator=(const ParticleMasks& other)
		{
			bits0.Assign(other.bits0);
			bits1.Assign(other.bits1);
			bits2.Assign(other.bits2);
			bits3.Assign(other.bits3);
			return *this;
		}

		core::BitField<unsigned int> bits0;
		core::BitField<unsigned int> bits1;
		core::BitField<unsigned int> bits2;
		core::BitField<unsigned int> bits3;
	};

	// Where in the array an attribute kind lives: one byte per kind and region, 0xFF for a kind the array does not hold
	// (0x3C bytes; the masks of the array it was made for follow the slots; the name is a guess)
	class ParticleSlotTable
	{
	public:
		// 0x10748460
		ParticleSlotTable();
		// 0x10748500: the slot of the kind (0 - 3 say the region) in the region
		unsigned int GetSlot(const int& region, int kind);
		// 0x10748150 / 0x10748160 / 0x10748170 / 0x10748180: the slot of a kind in each of the regions
		unsigned int GetSlot0(int kind);
		unsigned int GetSlot1(int kind);
		unsigned int GetSlot2(int kind);
		unsigned int GetSlot3(int kind);
		// 0x1074AA20: numbers the kinds the masks hold in the order of their bits
		void Build(const ParticleMasks& masks);

		unsigned char slots0[13];
		unsigned char slots1[1];
		unsigned char slots2[26];
		unsigned char slots3[3];
		unsigned char unknown2B[1];
		ParticleMasks masks;
	};

	// An array of floats in groups of four (the generators' attribute curves): `begin` and `end` bound the values,
	// `block` is the aligned allocation behind them (0x3C bytes; the constructor is 0x10742680). The block holds four
	// regions one after the other, `unknown0` ... `unknown1C` bound them (pairs of begin and end)
	class ParticleArray
	{
	public:
		// 0x10742680: empty arrays
		ParticleArray();
		~ParticleArray()
		{
			Free();
		}
		// 0x107485C0: frees the block and forgets the arrays
		void Free();
		// 0x10748980: this = b * a + c element by element (the three arrays have the length of this one)
		void MultiplyAdd(const ParticleArray& a, const ParticleArray& b, const ParticleArray& c);

		// 0x10748600: the size of the block for the kinds the masks hold
		static unsigned int GetBlockSize(const ParticleMasks& masks);
		// 0x10748640: takes the masks and cuts the block of that size into the regions
		void SetBlock(const ParticleMasks& masks, void* memory, unsigned int size);
		// 0x1074AB30: allocates the block for the masks and cuts it
		void Allocate(const ParticleMasks& masks);

		// 0x10748190 / 0x107481A0 (region 1), 0x107481E0 / 0x107481F0 (region 3): the two values of an element
		float* GetFirst1(int index);
		float* GetSecond1(int index);
		unsigned int* GetFirst3(int index);
		unsigned int* GetSecond3(int index);
		// 0x107481C0 / 0x107481D0 (region 2)
		float GetFirst2(int index);
		float GetSecond2(int index);
		// 0x10748210 / 0x10748240 (region 0), 0x10748270 / 0x107482A0 (region 1), 0x107482D0 / 0x107482F0 (region 2),
		// 0x10748310 / 0x10748340 (region 3)
		void SetFirst0(int index, const float* value);
		void SetSecond0(int index, const float* value);
		void SetFirst1(int index, const float* value);
		void SetSecond1(int index, const float* value);
		void SetFirst2(int index, const float* value);
		void SetSecond2(int index, const float* value);
		// 0x10748B90: takes the values of another array of the same length
		void CopyValues(const ParticleArray& other);
		// 0x10748BC0: every value becomes the number
		void Fill(float value);
		void SetFirst3(int index, const unsigned int* value);
		void SetSecond3(int index, const unsigned int* value);

		ParticleRange3* unknown0;
		ParticleRange3* unknown4;
		ParticleRange4* unknown8;
		ParticleRange4* unknownC;
		ParticleRange1* unknown10;
		ParticleRange1* unknown14;
		ParticleWordRange4* unknown18;
		ParticleWordRange4* unknown1C;
		float* begin;
		float* end;
		ParticleMasks masks;
		void* block;
	};

	// The values a generator evaluates for the current time (0x16C bytes, a member of the generator at +0xD4): the
	// array of the current key and the arrays that scale and offset it
	class ParticleAttributes
	{
	public:
		// 0x107426D0
		ParticleAttributes();
		// 0x10740E10
		~ParticleAttributes();
		// 0x1079CE80 (called with the update data, which it does not read): applies the scale and offset arrays
		// to the current values when the flag is set
		void Apply(ParticleUpdateData* data);
		// 0x10748BF0: gives the arrays after the first their starting values
		void ResetValues();
		// 0x107490B0: the same without the argument
		void ApplyValues();
		// 0x10748C40 / 0x10748D00: the values of a kind in the first / third region (6 / 2 floats)
		bool GetRange0(int kind, float* out);
		bool GetRange2(int kind, float* out);
		// 0x10748D40: the values of a kind in the fourth region (8 words)
		bool GetRange3(int kind, ParticleWordRange4* out);
		// 0x10748C90: the values the second region keeps for a kind the array does not hold (8 floats)
		bool GetDefault1(int kind, float* out);
		// 0x10748DB0 / 0x10748F30 / 0x10748FE0: one of the six values (the first and second of the key array, the
		// scale array and the offset array, in that order) of a kind in the first / third / fourth region
		bool GetRange0Part(int kind, int part, float* out);
		bool GetRange2Part(int kind, int part, float* out);
		bool GetRange3Part(int kind, int part, ParticleWord4* out);

		ParticleArray values;
		ParticleArray unknown3C;
		ParticleArray unknown78;
		ParticleArray scale;
		ParticleArray offset;
		ParticleSlotTable slots;
		bool apply;

		// Store one value of a kind: in the first region (0x1074AC00), in the third (0x1074AD80) and one of the four
		// words of the fourth (0x1074AE70); the parameter names the engine function (names guessed)
		template <int Function>
		void SetPart(unsigned int kind, int part, const void* value);
	};

	// What a system state is advanced with (RTTI pure3d::ParticleUpdateData): the time of the frame, the time step
	// and the position the particles are emitted relative to
	class ParticleUpdateData : public RefCounted
	{
	public:
		unsigned char unknown8[4];
		float time;
		unsigned char unknown10[4];
		float deltaTime;
		unsigned char unknown18[0x24];
		math::Vector position;
	};

	// RTTI pure3d::ParticleData (one slot, the destructor): the attributes of the particles of a state; the state keeps one
	// at +0xE4
	class ParticleData
	{
	public:
		// 0x1070CC70
		ParticleData();
		// 0x1070CC90 (the deleting destructor 0x1070CCB0)
		virtual ~ParticleData();

		particles::AttributeData<57> attributes;
	};

	// Where the attributes of a block of particles start in the block (8 bytes per attribute: the offset, and a
	// value that the update code does not read)
	struct ParticleAttributeTable
	{
		struct Entry
		{
			int offset;
			int unknown4;
		};

		Entry entries[64];
	};

	// The wrappers a state keeps its animated parameters in (RTTI pure3d::RefCountedBoolChannel and the like)
	class RefCountedBoolChannel : public RefCounted
	{
	public:
		BoolChannel* channel;
	};

	class RefCountedFloat1Channel : public RefCounted
	{
	public:
		Float1Channel* channel;
	};

	class RefCountedVectorChannel : public RefCounted
	{
	public:
		VectorChannel* channel;
	};

	class RefCountedRotationChannel : public RefCounted
	{
	public:
		RotationChannel* channel;
	};

	// The arrays a list of generator curves is made of (0x8C bytes; the destructor is 0x1074D140, the deleting one
	// 0x1074D1C0; the name and the layout are guesses): a list of arrays that frees them with itself, a few words, one more
	// array and the block behind the curves
	class ParticleCurveSet
	{
	public:
		// A growable list of arrays that gives the arrays up with itself (the engine's list inlines both functions)
		struct ArrayList
		{
			~ArrayList()
			{
				if (begin != 0)
				{
					ParticleArray* last = end;
					for (ParticleArray* current = begin; current != last; current++)
					{
						current->Free();
					}
					operator delete[](begin);
				}
			}

			void Clear()
			{
				ParticleArray* last = end;
				for (ParticleArray* current = begin; current != last; current++)
				{
					current->Free();
				}
				if (begin != 0)
				{
					operator delete[](begin);
				}
				begin = 0;
				end = 0;
			}

			ParticleArray* begin;
			ParticleArray* end;
		};

		~ParticleCurveSet();

		ArrayList lists;
		unsigned char unknown8[0x44];
		ParticleArray array;
		void* block;
	};

	// What a generator reads its curves from (RTTI pure3d::ParticleGeneratorData): the arrays behind the pointer at +8
	class ParticleGeneratorData : public RefCounted
	{
	public:
		// 0x1074A980 (the argument is not read)
		explicit ParticleGeneratorData(unsigned int unused);
		// 0x1074D1E0 (the deleting destructor is 0x1074D220)
		virtual ~ParticleGeneratorData();

		ParticleCurveSet* arrays;
	};
}

#endif
