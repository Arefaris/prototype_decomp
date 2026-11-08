// om::Name<Key>: the 64-bit key of a name (RTTI names om::Name<struct om::CaseSensitive64BitKey>); the objects that
// hold one are laid out for 8-byte alignment.
#ifndef OM_NAME_H
#define OM_NAME_H

namespace om
{
	struct CaseSensitive64BitKey
	{
	};

	// The keys of the names that are compared without regard to case, and of the 32-bit names (RTTI only so far)
	struct CaseInsensitive64BitKey
	{
	};
	struct CaseSensitive32BitKey
	{
	};

	template<class Key> class Name
	{
	public:
		Name() :
			key(0)
		{
		}
		explicit Name(unsigned __int64 newKey) :
			key(newKey)
		{
		}
		Name(const Name& other)
		{
			key = other.key;
		}
		Name& operator=(const Name& other)
		{
			key = other.key;
			return *this;
		}

		unsigned __int64 key;
	};

	typedef Name<CaseSensitive64BitKey> ClassName;
}

#endif
