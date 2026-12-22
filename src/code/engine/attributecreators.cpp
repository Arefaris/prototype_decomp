// The content library's instance creators of the plain attributes (the other creators of the unit that registers them
// are in metafactories.cpp, which declares these): each makes an attribute with the default value of its type.
#include "code/content/metafactory.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/system/enginememory.h"
#include "code/core/heap.h"
#include "code/engine/gameobject/gameobjectsystem.h"
#include "code/engine/gameobject/genericscriptvalue.h"
#include "code/math/matrix.h"
#include <new>

namespace pure3d
{
	class Pose;
}

namespace engine
{
	// The values the attributes start with (the engine keeps them in its data: 0x11261111, 0x1125E03C and 0x112750C8)
	extern const bool gDefaultBoolAttribute;
	extern const int gDefaultIntAttribute;
	extern const float gDefaultFloatAttribute;
	extern int gAttributeHeap;

	// An attribute gives out its value (the vftables made here use these copies)
	template<class T> T& Attribute<T>::Get()
	{
		return this->value;
	}

	// FUNCTION: ENGINE 0x10591E60
	void Unknown10591E60()
	{
	}
}

namespace engine
{
	// The constant attributes of the larger types start from a value of their own (both constructors out of line)
	// FUNCTION: ENGINE 0x108DE470
	template<> ConstAttribute<math::Matrix>::ConstAttribute() : value(math::Matrix::IDENTITY)
	{
	}

	// The value the script value attributes start from (name guessed)
	inline const GenericScriptValue& GetDefaultScriptValueAttribute()
	{
		static GenericScriptValue sDefault;
		return sDefault;
	}

	// FUNCTION: ENGINE 0x108E0B30
	template<> ConstAttribute<GenericScriptValue>::ConstAttribute() : value(GetDefaultScriptValueAttribute())
	{
	}

	// The vector the vector attributes start from (name guessed)
	inline const math::Vector& GetDefaultVectorAttribute()
	{
		static math::Vector sDefault;
		return sDefault;
	}

	template<> inline ConstAttribute<math::Vector>::ConstAttribute() : value(GetDefaultVectorAttribute())
	{
	}
}

namespace content
{
	// FUNCTION: ENGINE 0x108E0950
	template<> void* MetaInstanceCreatorImpl<engine::ConstAttribute<math::Matrix>, 1>::Create()
	{
		return new engine::ConstAttribute<math::Matrix>;
	}

	// FUNCTION: ENGINE 0x108E0C30
	template<> void* MetaInstanceCreatorImpl<engine::ConstAttribute<engine::GenericScriptValue>, 1>::Create()
	{
		return new engine::ConstAttribute<engine::GenericScriptValue>;
	}

	// FUNCTION: ENGINE 0x108E0A80
	template<> void* MetaInstanceCreatorImpl<engine::ConstAttribute<math::Vector>, 1>::Create()
	{
		return new engine::ConstAttribute<math::Vector>;
	}

	// FUNCTION: ENGINE 0x108E0A20
	template<> void* MetaInstanceCreatorImpl<engine::Attribute<math::Vector>, 1>::Create()
	{
		return new engine::Attribute<math::Vector>(engine::GetDefaultVectorAttribute());
	}

	// FUNCTION: ENGINE 0x108E07F0
	template<> void* MetaInstanceCreatorImpl<engine::Attribute<bool>, 1>::Create()
	{
		return new engine::Attribute<bool>(engine::gDefaultBoolAttribute);
	}

	// FUNCTION: ENGINE 0x108E0820
	template<> void* MetaInstanceCreatorImpl<engine::ConstAttribute<bool>, 1>::Create()
	{
		engine::ConstAttribute<bool>* attribute = (engine::ConstAttribute<bool>*)operator new(sizeof(engine::ConstAttribute<bool>));
		if (attribute != 0)
		{
			new (attribute) engine::ConstAttribute<bool>;
			attribute->value = engine::gDefaultBoolAttribute;
			return attribute;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x108E0850
	template<> void* MetaInstanceCreatorImpl<engine::Attribute<int>, 1>::Create()
	{
		return new engine::Attribute<int>(engine::gDefaultIntAttribute);
	}

	// FUNCTION: ENGINE 0x108E0880
	template<> void* MetaInstanceCreatorImpl<engine::ConstAttribute<int>, 1>::Create()
	{
		engine::ConstAttribute<int>* attribute = (engine::ConstAttribute<int>*)operator new(sizeof(engine::ConstAttribute<int>));
		if (attribute != 0)
		{
			new (attribute) engine::ConstAttribute<int>;
			attribute->value = engine::gDefaultIntAttribute;
			return attribute;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x108E08B0
	template<> void* MetaInstanceCreatorImpl<engine::Attribute<float>, 1>::Create()
	{
		return new engine::Attribute<float>(engine::gDefaultFloatAttribute);
	}

	// FUNCTION: ENGINE 0x108E08E0
	template<> void* MetaInstanceCreatorImpl<engine::ConstAttribute<float>, 1>::Create()
	{
		engine::ConstAttribute<float>* attribute = (engine::ConstAttribute<float>*)operator new(sizeof(engine::ConstAttribute<float>));
		if (attribute != 0)
		{
			new (attribute) engine::ConstAttribute<float>;
			attribute->value = engine::gDefaultFloatAttribute;
			return attribute;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x108E0930
	template<> void* MetaInstanceCreatorImpl<engine::ConstAttribute<pure3d::Pose*>, 1>::Create()
	{
		engine::ConstAttribute<pure3d::Pose*>* attribute = (engine::ConstAttribute<pure3d::Pose*>*)operator new(sizeof(engine::ConstAttribute<pure3d::Pose*>));
		if (attribute != 0)
		{
			new (attribute) engine::ConstAttribute<pure3d::Pose*>;
			attribute->value = (pure3d::Pose*)0;
			return attribute;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x108E0C10
	template<> void* MetaInstanceCreatorImpl<engine::Attribute<engine::GenericScriptValue>, 1>::Create()
	{
		return new engine::Attribute<engine::GenericScriptValue>;
	}

	// The creators are made with their vftables here too
	template MetaInstanceCreatorImpl<engine::Attribute<engine::GenericScriptValue>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::Attribute<bool>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::ConstAttribute<bool>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::Attribute<int>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::ConstAttribute<int>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::Attribute<float>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::ConstAttribute<float>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::ConstAttribute<pure3d::Pose*>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::ConstAttribute<math::Matrix>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::ConstAttribute<engine::GenericScriptValue>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::ConstAttribute<math::Vector>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
	template MetaInstanceCreatorImpl<engine::Attribute<math::Vector>, 1>::MetaInstanceCreatorImpl(const char*, unsigned short, ClassMetaType*);
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x102DAF00
// FUNCTION: ENGINE 0x102DAF20
// FUNCTION: ENGINE 0x102DB910
// FUNCTION: ENGINE 0x10310490
// FUNCTION: ENGINE 0x103104B0
// FUNCTION: ENGINE 0x10310950
// FUNCTION: ENGINE 0x102DB8F0
// FUNCTION: ENGINE 0x10591F40
// FUNCTION: ENGINE 0x10310970
// FUNCTION: ENGINE 0x10591370
// FUNCTION: ENGINE 0x10591390
// FUNCTION: ENGINE 0x10591F60
// FUNCTION: ENGINE 0x108DB730

namespace engine
{
	// A new attribute holding the value the attributes of its type start with
	template<class T> inline Attribute<T>* NewAttribute()
	{
		return new Attribute<T>();
	}

	template<> inline Attribute<int>* NewAttribute<int>()
	{
		return new Attribute<int>(gDefaultIntAttribute);
	}

	template<> inline Attribute<float>* NewAttribute<float>()
	{
		return new Attribute<float>(gDefaultFloatAttribute);
	}

	template<> inline Attribute<bool>* NewAttribute<bool>()
	{
		return new Attribute<bool>(gDefaultBoolAttribute);
	}

	// The object's attribute of that name, made when it has none: the body of both accessors below (the engine keeps
	// their instances in the units that use them)
#define FIND_OR_ADD_ATTRIBUTE(T, store) \
		Attribute<T>* attribute = (Attribute<T>*)FindAttribute(name); \
		if (attribute == 0) \
		{ \
			if (this == GetConstructingObject()) \
			{ \
				core::HeapScope scope(GetConstructionHeap()); \
				attribute = NewAttribute<T>(); \
				store; \
				AddAttribute(name, attribute); \
			} \
			else \
			{ \
				core::HeapScope scope(gAttributeHeap); \
				attribute = NewAttribute<T>(); \
				store; \
				if (!AddDynamicAttribute(name, attribute)) \
				{ \
					delete attribute; \
					return 0; \
				} \
			} \
		} \
		else if (overwrite) \
		{ \
			store; \
		} \
		return attribute;

	template<class T> Attribute<T>* GameObject::SetAttributeAndGet(const content::ObjectName& name, const T& value,
		bool overwrite)
	{
		FIND_OR_ADD_ATTRIBUTE(T, attribute->Get() = value)
	}

	template<class T> Attribute<T>* GameObject::SetAttribute(const content::ObjectName& name, const T& value,
		bool overwrite)
	{
		FIND_OR_ADD_ATTRIBUTE(T, attribute->Get() = value)
	}

	// FUNCTION: ENGINE 0x102DC220
	template Attribute<int>* GameObject::SetAttributeAndGet<int>(const content::ObjectName&, int const&, bool);
	// FUNCTION: ENGINE 0x1028CE40
	template Attribute<math::Matrix>* GameObject::SetAttributeAndGet<math::Matrix>(const content::ObjectName&,
		math::Matrix const&, bool);
	// FUNCTION: ENGINE 0x105927C0
	template Attribute<float>* GameObject::SetAttribute<float>(const content::ObjectName&, float const&, bool);
	// The vector's value is copied member by member and the script value's by its own method
	// FUNCTION: ENGINE 0x10592640
	template<> Attribute<math::Vector>* GameObject::SetAttribute<math::Vector>(const content::ObjectName& name,
		const math::Vector& value, bool overwrite)
	{
		FIND_OR_ADD_ATTRIBUTE(math::Vector, math::Vector& to = attribute->Get(); to.x = value.x; to.y = value.y; to.z = value.z)
	}

	// FUNCTION: ENGINE 0x10485010
	template<> Attribute<GenericScriptValue>* GameObject::SetAttribute<GenericScriptValue>(
		const content::ObjectName& name, const GenericScriptValue& value, bool overwrite)
	{
		FIND_OR_ADD_ATTRIBUTE(GenericScriptValue, attribute->Get().Assign(value))
	}

	// FUNCTION: ENGINE 0x10310AB0
	template Attribute<bool>* GameObject::SetAttribute<bool>(const content::ObjectName&, bool const&, bool);
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10481CD0
// FUNCTION: ENGINE 0x10591300
// FUNCTION: ENGINE 0x10591ED0
