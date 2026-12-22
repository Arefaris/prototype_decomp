// The type descriptions of the om library (0x105B62E0, 0x105B6FF0 - 0x105B7320; names guessed): every description is
// entered in two registries, by its name and by its type_info.
#include "code/om/metatype.h"
#include "code/om/tree.h"
#include "code/om/treeinsert.h"
#include "code/om/treesearch.h"
#include <typeinfo>

namespace engine
{
	// 0x11276350 / 0x1127633C: the registries of the type descriptions by name and by type_info (declared by the unit that
	// constructs them)
	extern om::TreeHead gTreeHeadObject;
	extern om::TreeHead gTreeHeadObject2;
}

namespace om
{
	// The description behind its second registry's node, and the order of two types
	static __forceinline MetaTypeBase* MetaTypeOfTypeNode(TreeNode* node)
	{
		return node != 0 ? reinterpret_cast<MetaTypeBase*>(reinterpret_cast<char*>(node) - 0x18) : 0;
	}

	static __forceinline int CompareTypeInfos(const type_info& first, const type_info& second)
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

	// FUNCTION: ENGINE 0x105B6FB0
	int CompareNameToMetaType(const ClassName* name, MetaTypeBase* other)
	{
		return CompareNames(*name, other->GetName());
	}

	// How the descriptions of the two registries are found from their tree nodes and ordered
	struct MetaTypeByName
	{
		typedef MetaTypeBase Object;
		static TreeNode* NodeOf(Object* object)
		{
			return &object->nodeByName;
		}
		static Object* ObjectOf(TreeNode* node)
		{
			return node != 0 ? reinterpret_cast<Object*>(reinterpret_cast<char*>(node) - 8) : 0;
		}
		static int Compare(Object* object, Object* other)
		{
			const ClassName& newName = object->GetName();
			const ClassName& otherName = other->GetName();
			return CompareNames(newName, otherName);
		}
		static int CompareAtLeaf(Object* object, Object* other)
		{
			const ClassName* newName = &object->GetName();
			return CompareNameToMetaType(newName, other);
		}
	};
	struct MetaTypeByType
	{
		typedef MetaTypeBase Object;
		static TreeNode* NodeOf(Object* object)
		{
			return &object->nodeByType;
		}
		static Object* ObjectOf(TreeNode* node)
		{
			return MetaTypeOfTypeNode(node);
		}
		static int Compare(Object* object, Object* other)
		{
			const type_info& newType = *object->type;
			const type_info& otherType = *other->type;
			return CompareTypeInfos(newType, otherType);
		}
		static int CompareAtLeaf(Object* object, Object* other)
		{
			const type_info& newType = *object->type;
			const type_info& otherType = *other->type;
			return CompareTypeInfos(newType, otherType);
		}
	};

	// FUNCTION: ENGINE 0x105B7140
	bool TreeHead::InsertMetaTypeByName(MetaTypeBase* metaType)
	{
		OM_INSERT_INTO_TREE(MetaTypeByName, metaType)
	}

	// FUNCTION: ENGINE 0x105B6470
	bool TreeHead::InsertMetaTypeByType(MetaTypeBase* metaType)
	{
		OM_INSERT_INTO_TREE(MetaTypeByType, metaType)
	}

	// FUNCTION: ENGINE 0x105B62E0
	const ClassName& MetaTypeBase::GetName() const
	{
		return name;
	}

	// FUNCTION: ENGINE 0x105B7320
	MetaTypeBase::MetaTypeBase(const ClassName& newName, const type_info* newType) :
		name(newName),
		type(newType)
	{
		engine::gTreeHeadObject.InsertMetaTypeByName(this);
		engine::gTreeHeadObject2.InsertMetaTypeByType(this);
	}

	// FUNCTION: ENGINE 0x105B7050
	// NONMATCHING: the engine computes the second node's address in eax, ours in ecx (95.6 %)
#ifdef NONMATCHING
	MetaTypeBase::~MetaTypeBase()
	{
		engine::gTreeHeadObject.Erase(&nodeByName);
		engine::gTreeHeadObject2.Erase(&nodeByType);
	}
#endif

	// FUNCTION: ENGINE 0x105B67A0
	MetaTypeBase* TreeHead::FindMetaType(const type_info& type)
	{
		TreeNode* found = root;
		while (found != &nil)
		{
			MetaTypeBase* other = MetaTypeOfTypeNode(found);
			int difference = CompareTypeInfos(type, *other->type);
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
					MetaTypeBase* earlier = MetaTypeOfTypeNode(before);
					if (CompareTypeInfos(type, *earlier->type) != 0)
					{
						break;
					}
					found = before;
					before = Previous(before);
				}
				return MetaTypeOfTypeNode(found);
			}
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105B6FF0
	MetaTypeBase* FindMetaType(const type_info& type)
	{
		return engine::gTreeHeadObject2.FindMetaType(type);
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x105B72F0
