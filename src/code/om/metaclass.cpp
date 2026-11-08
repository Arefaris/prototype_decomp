// The om library's class reflection base (0x105C0C60 - 0x105C0DE0): the constructor that enters the description in the
// registries of the classes, and the destructor that takes it out and deletes the attributes, methods and properties.
#include "code/om/metaattrib.h"
#include "code/om/metaclass.h"
#include "code/om/metamethod.h"
#include "code/om/metaproperty.h"

namespace engine
{
	// 0x112767DC / 0x112767F0: the registries of the class descriptions by name and by type_info
	extern om::TreeHead gTreeHeadObject3;
	extern om::TreeHead gTreeHeadObject4;
}

namespace om
{
	// The object that has its tree node 8 bytes into it
	template<class T> static __forceinline T* ObjectOfNode(TreeNode* node)
	{
		T* result;
		if (node != 0)
		{
			result = reinterpret_cast<T*>(reinterpret_cast<char*>(node) - 8);
		}
		else
		{
			result = 0;
		}
		return result;
	}

	// The order of two names: before, equal, behind
	static __forceinline int CompareNames(const ClassName& first, const ClassName& second)
	{
		if (first.key < second.key)
		{
			return -1;
		}
		if (first.key > second.key)
		{
			return 1;
		}
		return 0;
	}

	template<class T> T* TreeHead::FindByClassName(const ClassName* name)
	{
		TreeNode* found = root;
		while (found != &nil)
		{
			T* other = ObjectOfNode<T>(found);
			int difference = CompareNames(*name, other->name);
			if (difference < 0)
			{
				found = found->left;
			}
			else if (difference > 0)
			{
				found = found->right;
			}
			else
			{
				TreeNode* before = Previous(found);
				while (before != 0)
				{
					T* earlier = ObjectOfNode<T>(before);
					if (CompareNames(*name, earlier->name) != 0)
					{
						break;
					}
					found = before;
					before = Previous(before);
				}
				return ObjectOfNode<T>(found);
			}
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C07E0
	template MetaAttribBase* TreeHead::FindByClassName<MetaAttribBase>(const ClassName*);
	// FUNCTION: ENGINE 0x105C0890
	template MetaMethodBase* TreeHead::FindByClassName<MetaMethodBase>(const ClassName*);
	// FUNCTION: ENGINE 0x105C0940
	template MetaPropertyBase* TreeHead::FindByClassName<MetaPropertyBase>(const ClassName*);

	// FUNCTION: ENGINE 0x105C0CD0
	MetaAttribBase* MetaClassBase::FindAttribute(const ClassName* name)
	{
		MetaAttribBase* result = attributes.FindByClassName<MetaAttribBase>(name);
		if (result == 0 && parent != 0)
		{
			result = parent->FindAttribute(name);
		}
		return result;
	}

	// FUNCTION: ENGINE 0x105C0D00
	MetaMethodBase* MetaClassBase::FindMethod(const ClassName* name)
	{
		MetaMethodBase* result = methods.FindByClassName<MetaMethodBase>(name);
		if (result == 0 && parent != 0)
		{
			result = parent->FindMethod(name);
		}
		return result;
	}

	// FUNCTION: ENGINE 0x105C0D30
	MetaPropertyBase* MetaClassBase::FindProperty(const ClassName* name)
	{
		MetaPropertyBase* result = properties.FindByClassName<MetaPropertyBase>(name);
		if (result == 0 && parent != 0)
		{
			result = parent->FindProperty(name);
		}
		return result;
	}

#ifdef NONMATCHING
	template<class T> void TreeHead::DeleteAll()
	{
		for (;;)
		{
			TreeNode* node = First();
			T* description = node != 0 ? reinterpret_cast<T*>(reinterpret_cast<char*>(node) - 8) : 0;
			if (description == 0)
			{
				break;
			}
			Erase(&description->node);
			delete description;
		}
	}
#endif

	// FUNCTION: ENGINE 0x105C0750
	// NONMATCHING: the engine loads the vftable through eax, ours through edx (93.8 %)
#ifdef NONMATCHING
	template void TreeHead::DeleteAll<MetaAttribBase>();
#endif
	// FUNCTION: ENGINE 0x105C07B0
	// NONMATCHING: the engine loads the vftable through eax, ours through edx (93.8 %)
#ifdef NONMATCHING
	template void TreeHead::DeleteAll<MetaPropertyBase>();
#endif
	// FUNCTION: ENGINE 0x105C0780
	// NONMATCHING: the engine loads the vftable through eax, ours through edx (93.8 %)
#ifdef NONMATCHING
	template void TreeHead::DeleteAll<MetaMethodBase>();
#endif

	// FUNCTION: ENGINE 0x105C0D60
	MetaClassBase* FindMetaClassByName(const ClassName& name)
	{
		return engine::gTreeHeadObject3.FindMetaClassByName(&name);
	}

	// FUNCTION: ENGINE 0x105C0D80
	MetaClassBase::MetaClassBase(const ClassName& newName, const type_info* newType, MetaClassBase* newParent) :
		MetaTypeBase(newName, newType),
		parent(newParent)
	{
		engine::gTreeHeadObject3.InsertMetaClassByName(this);
		engine::gTreeHeadObject4.InsertMetaClassByType(this);
	}

	// FUNCTION: ENGINE 0x105C0C60
	// NONMATCHING: the engine keeps the node of the second registry in eax, ours in ecx (98.1 %)
#ifdef NONMATCHING
	MetaClassBase::~MetaClassBase()
	{
		engine::gTreeHeadObject3.Erase(&nodeByNameRegistry);
		engine::gTreeHeadObject4.Erase(&nodeByTypeRegistry);
		attributes.DeleteAll<MetaAttribBase>();
		properties.DeleteAll<MetaPropertyBase>();
		methods.DeleteAll<MetaMethodBase>();
	}
#endif
}
