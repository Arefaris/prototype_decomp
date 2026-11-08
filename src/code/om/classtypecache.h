// The second word the engine keeps per reflected type, next to om::MetaTypeCache<T>::type: the registration of a class,
// the release of its description and the cached-class helpers of that unit look the description up through it (the
// users of the first word are the readers and writers of values). Names guessed.
#ifndef OM_CLASSTYPECACHE_H
#define OM_CLASSTYPECACHE_H

#include "code/om/metaclass.h"
#include "code/om/metatype.h"

namespace om
{
	template<class T> struct ClassTypeCache
	{
		static MetaTypeBase* type;
	};

	// The description of T through that word, looked up once (name guessed)
	template<class T> inline MetaClassBase* GetRegisteredClass()
	{
		MetaTypeBase*& cache = ClassTypeCache<T>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(T));
		}
		return static_cast<MetaClassBase*>(cache);
	}

	// The same, written so that the compiler keeps the description in a register of its own (name guessed)
	template<class T> __forceinline MetaClassBase* GetRegisteredClassInRegister()
	{
		MetaTypeBase* owner = ClassTypeCache<T>::type;
		if (owner == 0)
		{
			ClassTypeCache<T>::type = FindMetaType(typeid(T));
			owner = ClassTypeCache<T>::type;
		}
		return static_cast<MetaClassBase*>(owner);
	}
}

#endif
