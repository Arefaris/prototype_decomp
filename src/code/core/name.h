// core::Name<Key>: an 8-byte name handle, two 32-bit words (the RTTI names core::Name<struct core::CaseSensitiveKey>;
// core::Hash64 is the engine's string hash, so this is probably its 64-bit result, but the users lay it out with
// 4-byte alignment). Only what the engine's users need so far: it is passed by value through a user-defined copy
// constructor (0x1005E500) and compared with operator== (0x10061F10), both in another unit; the destructor is
// user-declared but empty (its users keep the compiler's "constructed" flag for temporaries without calling anything).
#ifndef CORE_NAME_H
#define CORE_NAME_H

namespace core
{
	struct CaseSensitiveKey
	{
	};

	// A 32-bit case-insensitive name key (RTTI type argument core::CaseInsensitiveKey32, 4 bytes, passed by value; also
	// a key type of core::Name)
	struct CaseInsensitiveKey32
	{
		unsigned int hash;
	};

	template<class Key> class Name
	{
	public:
		unsigned int hash;
		unsigned int index;

		// 0x1005D5E0 (another unit): the 64-bit hash of text (core::Hash64(text, 0)); the second argument is passed as 0
		// by its users and its meaning is unknown
		Name(const char* text, int unknown);
		// 0x1005E520 (another unit): the empty name
		Name();
		Name(const Name& other);
		// 0x1007EE00 (another unit's copy): the name of a 64-bit hash
		explicit Name(const unsigned __int64& newHash);
		~Name()
		{
		}
		bool operator==(const Name& other) const;
		// 0x10061F40 (another unit)
		bool operator!=(const Name& other) const;
		// 0x1047BE40 (another unit): orders by the 64-bit hash
		bool operator<(const Name& other) const;
		// 0x1049C010 (another unit): orders by the 64-bit hash
		bool operator>(const Name& other) const;
		// 0x1027F1A0 (another unit): the text, null when the name has none
		const char* GetText() const;
		// 0x10061ED0 / 0x10061EF0 (another unit)
		Name& operator=(const Name& other);
		bool IsEmpty() const;
		// 0x1007EE20 (another unit's copy): the name as its 64-bit hash
		const unsigned __int64& GetHash() const;
		// 0x1007EE30 (another unit's copy): recompute the hash from text
		void SetText(const char* text);
		// 0x1006A170 (another unit): stores the 64-bit hash (name guess)
		void SetHash(unsigned __int64 newHash);
	};

	// Out of line (templates defined outside the class are not inlined): copies like 0x1007EE00 / 0x1007EE20 exist
	// in the units that use them
	template<class Key> Name<Key>::Name(const unsigned __int64& newHash)
	{
		hash = ((const unsigned int*)&newHash)[0];
		index = ((const unsigned int*)&newHash)[1];
	}

	template<class Key> const unsigned __int64& Name<Key>::GetHash() const
	{
		return *(const unsigned __int64*)this;
	}

	// The 32-bit names (4 bytes; RTTI type argument core::Name<struct core::CaseInsensitiveKey32>)
	template<> class Name<CaseInsensitiveKey32>
	{
	public:
		// 0x1007EE60 (kept copies sit in several units): the empty name
		Name();
		// 0x1007F380 (another unit)
		Name(const CaseInsensitiveKey32& key);
		// 0x1008CC20 (another unit): the 32-bit hash of text, ignoring case; the second argument is passed as 1 by
		// its users and its meaning is unknown
		Name(const char* text, int unknown);
		// 0x10611F30 (another unit)
		Name(const Name& other);
		// User-declared and empty like the other names' (the event classes that hold one have a destructor)
		~Name()
		{
		}
		// 0x1054D960 (another unit)
		bool operator==(const Name& other) const;
		// 0x1007EEA0 (another unit's copy)
		bool operator!=(const Name& other) const;
		// 0x102E8910 (another unit's copy)
		Name& operator=(const Name& other);
		// 0x105FCED0 (another unit): the 32-bit hash of text, ignoring case
		void SetText(const char* text);
		// 0x105AC8B0 (a copy in the fight readers' unit): replaces the hash
		void SetHash(unsigned int newHash);
		// 0x1007EE80 (another unit's copy): the key of the name, which is the name itself
		const CaseInsensitiveKey32& GetKey() const;

		unsigned int hash;
	};

	// Out of line like the generic template's accessors (a specialization's members are not templates, so the
	// compiler is told not to expand it)
	inline __declspec(noinline) const CaseInsensitiveKey32& Name<CaseInsensitiveKey32>::GetKey() const
	{
		return *(const CaseInsensitiveKey32*)this;
	}
}

#endif
