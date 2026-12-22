// The om library's class reflection base (0x105C0C60 - 0x105C0DE0): the constructor that enters the description in the
// registries of the classes, and the destructor that takes it out and deletes the attributes, methods and properties.
#include "code/om/metaattrib.h"
#include "code/om/metaclass.h"
#include "code/om/metamethod.h"
#include "code/om/metaproperty.h"
#include "code/om/treesearch.h"

namespace engine
{
	// 0x112767DC / 0x112767F0: the registries of the class descriptions by name and by type_info
	extern om::TreeHead gTreeHeadObject3;
	extern om::TreeHead gTreeHeadObject4;
}

namespace om
{
	// The type of the description of the class, behind its second registry's node
	template<class T> static __forceinline T* ObjectOfTypeNode(TreeNode* node)
	{
		return node != 0 ? reinterpret_cast<T*>(reinterpret_cast<char*>(node) - 0x88) : 0;
	}

	static __forceinline int CompareTypes(const type_info& first, const type_info& second)
	{
		if (first.before(second))
		{
			return 1;
		}
		if (second.before(first))
		{
			return -1;
		}
		return 0;
	}

	// The description of the class behind its first registry's node
	template<class T> static __forceinline T* ObjectOfNameNode(TreeNode* node)
	{
		return node != 0 ? reinterpret_cast<T*>(reinterpret_cast<char*>(node) - 0x78) : 0;
	}

	// FUNCTION: ENGINE 0x105C0650
	int CompareNameToClass(const ClassName* name, MetaClassBase* other)
	{
		return CompareNames(*name, other->GetName());
	}

	// FUNCTION: ENGINE 0x105C0AB0
	bool TreeHead::InsertMetaClassByName(MetaClassBase* metaClass)
	{
		TreeNode* inserted = metaClass != 0 ? &metaClass->nodeByNameRegistry : 0;
		TreeNode* parent = &nil;
		TreeNode* current = root;
		if (current != &nil)
		{
			do
			{
				parent = current;
				MetaClassBase* other = ObjectOfNameNode<MetaClassBase>(current);
				const ClassName& newName = metaClass->GetName();
				const ClassName& otherName = other->GetName();
				int difference = CompareNames(newName, otherName);
				if (difference < 0)
				{
					current = current->left;
				}
				else if (difference > 0)
				{
					current = current->right;
				}
				else
				{
					return false;
				}
			}
			while (current != &nil);
		}
		inserted->parent = parent;
		if (parent == &nil)
		{
			root = inserted;
		}
		else
		{
			MetaClassBase* other = ObjectOfNameNode<MetaClassBase>(parent);
			const ClassName* newName = &metaClass->GetName();
			int difference = CompareNameToClass(newName, other);
			if (difference < 0)
			{
				parent->left = inserted;
			}
			else if (difference > 0)
			{
				parent->right = inserted;
			}
			else
			{
				return false;
			}
		}
		inserted->left = &nil;
		inserted->right = &nil;
		inserted->color = 1;
		TreeNode* fixed = inserted;
		while (fixed != root && fixed->parent->color == 1)
		{
			if (fixed->parent == fixed->parent->parent->left)
			{
				TreeNode* uncle = fixed->parent->parent->right;
				if (uncle->color == 1)
				{
					fixed->parent->color = 0;
					uncle->color = 0;
					fixed->parent->parent->color = 1;
					fixed = fixed->parent->parent;
				}
				else
				{
					if (fixed == fixed->parent->right)
					{
						fixed = fixed->parent;
						RotateLeft(fixed);
					}
					fixed->parent->color = 0;
					fixed->parent->parent->color = 1;
					RotateRight(fixed->parent->parent);
				}
			}
			else
			{
				TreeNode* uncle = fixed->parent->parent->left;
				if (uncle->color == 1)
				{
					fixed->parent->color = 0;
					uncle->color = 0;
					fixed->parent->parent->color = 1;
					fixed = fixed->parent->parent;
				}
				else
				{
					if (fixed == fixed->parent->left)
					{
						fixed = fixed->parent;
						RotateRight(fixed);
					}
					fixed->parent->color = 0;
					fixed->parent->parent->color = 1;
					RotateLeft(fixed->parent->parent);
				}
			}
		}
		root->color = 0;
		return true;
	}

	// FUNCTION: ENGINE 0x105C0170
	bool TreeHead::InsertMetaClassByType(MetaClassBase* metaClass)
	{
		TreeNode* inserted = metaClass != 0 ? &metaClass->nodeByTypeRegistry : 0;
		TreeNode* parent = &nil;
		TreeNode* current = root;
		if (current != &nil)
		{
			do
			{
				parent = current;
				MetaClassBase* other = ObjectOfTypeNode<MetaClassBase>(current);
				const type_info& newType = *metaClass->type;
				const type_info& otherType = *other->type;
				int difference = CompareTypes(newType, otherType);
				if (difference < 0)
				{
					current = current->left;
				}
				else if (difference > 0)
				{
					current = current->right;
				}
				else
				{
					return false;
				}
			}
			while (current != &nil);
		}
		inserted->parent = parent;
		if (parent == &nil)
		{
			root = inserted;
		}
		else
		{
			MetaClassBase* other = ObjectOfTypeNode<MetaClassBase>(parent);
			const type_info& newType = *metaClass->type;
			const type_info& otherType = *other->type;
			int difference = CompareTypes(newType, otherType);
			if (difference < 0)
			{
				parent->left = inserted;
			}
			else if (difference > 0)
			{
				parent->right = inserted;
			}
			else
			{
				return false;
			}
		}
		inserted->left = &nil;
		inserted->right = &nil;
		inserted->color = 1;
		TreeNode* fixed = inserted;
		while (fixed != root && fixed->parent->color == 1)
		{
			if (fixed->parent == fixed->parent->parent->left)
			{
				TreeNode* uncle = fixed->parent->parent->right;
				if (uncle->color == 1)
				{
					fixed->parent->color = 0;
					uncle->color = 0;
					fixed->parent->parent->color = 1;
					fixed = fixed->parent->parent;
				}
				else
				{
					if (fixed == fixed->parent->right)
					{
						fixed = fixed->parent;
						RotateLeft(fixed);
					}
					fixed->parent->color = 0;
					fixed->parent->parent->color = 1;
					RotateRight(fixed->parent->parent);
				}
			}
			else
			{
				TreeNode* uncle = fixed->parent->parent->left;
				if (uncle->color == 1)
				{
					fixed->parent->color = 0;
					uncle->color = 0;
					fixed->parent->parent->color = 1;
					fixed = fixed->parent->parent;
				}
				else
				{
					if (fixed == fixed->parent->left)
					{
						fixed = fixed->parent;
						RotateRight(fixed);
					}
					fixed->parent->color = 0;
					fixed->parent->parent->color = 1;
					RotateLeft(fixed->parent->parent);
				}
			}
		}
		root->color = 0;
		return true;
	}

	// FUNCTION: ENGINE 0x105C0440
	MetaClassBase* TreeHead::FindMetaClassByType(const type_info& type)
	{
		TreeNode* found = root;
		while (found != &nil)
		{
			MetaClassBase* other = ObjectOfTypeNode<MetaClassBase>(found);
			int difference = CompareTypes(type, *other->type);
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
					MetaClassBase* earlier = ObjectOfTypeNode<MetaClassBase>(before);
					if (CompareTypes(type, *earlier->type) != 0)
					{
						break;
					}
					found = before;
					before = Previous(before);
				}
				return ObjectOfTypeNode<MetaClassBase>(found);
			}
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C09F0
	MetaClassBase* TreeHead::FindMetaClassByName(const ClassName* name)
	{
		TreeNode* found = root;
		while (found != &nil)
		{
			MetaClassBase* other = ObjectOfNameNode<MetaClassBase>(found);
			int difference = CompareNames(*name, other->GetName());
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
					MetaClassBase* earlier = ObjectOfNameNode<MetaClassBase>(before);
					if (CompareNames(*name, earlier->GetName()) != 0)
					{
						break;
					}
					found = before;
					before = Previous(before);
				}
				return ObjectOfNameNode<MetaClassBase>(found);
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

	// FUNCTION: ENGINE 0x105C0000
	unsigned int MetaClassBase::GetTotalPropertyCount()
	{
		unsigned int inherited = 0;
		if (parent != 0)
		{
			inherited = parent->GetTotalPropertyCount();
		}
		return properties.Count() + inherited;
	}

	// FUNCTION: ENGINE 0x105C0030
	bool MetaClassBase::IsA(MetaClassBase* other)
	{
		MetaClassBase* current = this;
		while (current != 0)
		{
			if (current == other)
			{
				return true;
			}
			current = parent;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x105C0690
	// NONMATCHING: the engine keeps the attribute in esi after the call and forms the next node with lea, ours adds to esi (96.7 %)
#ifdef NONMATCHING
	void MetaClassBase::SetUpAttributes(void* object)
	{
		if (parent != 0)
		{
			parent->SetUpAttributes(object);
		}
		TreeNode* node = attributes.First();
		MetaAttribBase* attribute = ObjectOfNode<MetaAttribBase>(node);
		while (attribute != 0)
		{
			attribute->Slot5(object);
			node = attributes.Next(&attribute->node);
			attribute = ObjectOfNode<MetaAttribBase>(node);
		}
	}
#endif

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

	// FUNCTION: ENGINE 0x105C06F0
	MetaClassBase* FindMetaClassByType(const type_info& type)
	{
		return engine::gTreeHeadObject4.FindMetaClassByType(type);
	}

	// FUNCTION: ENGINE 0x105C0720
	MetaClassBase* GetNextMetaClass(MetaClassBase* current)
	{
		TreeNode* next = engine::gTreeHeadObject3.Next(current != 0 ? &current->nodeByNameRegistry : 0);
		return next != 0 ? reinterpret_cast<MetaClassBase*>(reinterpret_cast<char*>(next) - 0x78) : 0;
	}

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

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x105C0DE0
