// core::BitField<T>: a set of flags in one integer (class and method names are guesses; no name survives). The
// members are defined outside the class, so they are not inlined (/Ob1) and every unit that uses one keeps a COMDAT
// copy: 0x10433D70 / 0x10433D90 (unsigned int constructor and ClearAll), 0x101E0520 / 0x10444290 (unsigned short
// Set / Clear), 0x106DEA40 (unsigned int Test) and 0x106DEBE0 (unsigned short Set(bit, value)) are such copies.
#ifndef CORE_BITFIELD_H
#define CORE_BITFIELD_H

namespace core
{
	template<class T> class BitField
	{
	public:
		BitField();
		// Inline (no kept copy): a temporary passed by value is constructed in the argument's place
		BitField(const BitField& other)
		{
			mBits = other.mBits;
		}
		void ClearAll();
		void Set(T bit);
		void Clear(T bit);
		bool Test(T bit) const;
		void Set(T bit, bool value);
		// The flags as a word (0x10747F00) and how many are set (0x10747F10)
		T GetBits() const;
		int CountSet() const;
		// 0x10747EF0: takes the flags of another set (out of line, unlike the copy constructor)
		BitField& Assign(const BitField& other);

		// The users that set flags in place or a mask in
		void SetMask(T mask)
		{
			mBits |= mask;
		}
		// The users that read a flag in place shift the word (shr / test)
		bool IsSet(int bit) const
		{
			return ((mBits >> bit) & 1) != 0;
		}

		T mBits;
	};

	template<class T> BitField<T>::BitField()
	{
		mBits = 0;
	}

	template<class T> void BitField<T>::ClearAll()
	{
		mBits = 0;
	}

	template<class T> void BitField<T>::Set(T bit)
	{
		T mask = 1;
		mask <<= bit;
		mBits |= mask;
	}

	template<class T> void BitField<T>::Clear(T bit)
	{
		T mask = 1;
		mask <<= bit;
		mBits &= ~mask;
	}

	template<class T> BitField<T>& BitField<T>::Assign(const BitField& other)
	{
		mBits = other.mBits;
		return *this;
	}

	template<class T> T BitField<T>::GetBits() const
	{
		return mBits;
	}

	// Four bits per step: the word and its copies shifted by one, two and three
	template<class T> int BitField<T>::CountSet() const
	{
		T bits = mBits;
		T bits1 = bits >> 1;
		T bits2 = bits >> 2;
		T bits3 = bits >> 3;
		int count = 0;
		while (bits != 0)
		{
			count += (bits & 1) + (bits1 & 1) + (bits2 & 1) + (bits3 & 1);
			bits >>= 4;
			bits1 >>= 4;
			bits2 >>= 4;
			bits3 >>= 4;
		}
		return count;
	}

	template<class T> bool BitField<T>::Test(T bit) const
	{
		T mask = 1;
		mask <<= bit;
		return (mask & mBits) != 0;
	}

	template<class T> void BitField<T>::Set(T bit, bool value)
	{
		if (value)
		{
			Set(bit);
		}
		else
		{
			Clear(bit);
		}
	}
}

#endif
