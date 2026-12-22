// The base of the node types of the mgraph library (0x10AD1180, 0x10AD1840 - 0x10AD18A0).
#include "code/om/treeinsert.h"
#include "code/om/treesearch.h"
#include "code/mgraph/nodes.h"

namespace engine
{
	// 0x11327740: the registry of the node types (another unit defines it)
	extern om::TreeHead gTreeHeadObject10;
}

namespace mgraph
{
	// FUNCTION: ENGINE 0x10AD10E0
	void UnregisterNodeType(NodeTypeBase* nodeType)
	{
		om::TreeNode* node;
		if (nodeType != 0)
		{
			node = &nodeType->treeNode;
		}
		else
		{
			node = 0;
		}
		engine::gTreeHeadObject10.Erase(node);
	}

	// FUNCTION: ENGINE 0x10AD1460
	void RegisterNodeType(NodeTypeBase* nodeType)
	{
		engine::gTreeHeadObject10.InsertNodeTypeKey(nodeType);
	}

	// FUNCTION: ENGINE 0x10AD1860
	NodeTypeBase::NodeTypeBase(const unsigned int& newFlags, const om::ClassName& newName) :
		instanceCount(0),
		name(newName),
		flags(newFlags)
	{
		RegisterNodeType(this);
	}

	// FUNCTION: ENGINE 0x10AD1840
	NodeTypeBase::~NodeTypeBase()
	{
		UnregisterNodeType(this);
	}

	// FUNCTION: ENGINE 0x10AD1180
	// NONMATCHING: the engine saves ebx, esi and edi before the first lookup and shares the exits (22.2 %)
#ifdef NONMATCHING
	NodeTypeBase* FindNodeType(const type_info& type)
	{
		om::TreeNode* node = engine::gTreeHeadObject10.First();
		NodeTypeBase* nodeType = node != 0 ? reinterpret_cast<NodeTypeBase*>(reinterpret_cast<char*>(node) - 0x1C) : 0;
		while (nodeType != 0)
		{
			const type_info* nodeTypeInfo = nodeType->GetMetaType()->type;
			if (*nodeTypeInfo == type)
			{
				break;
			}
			node = engine::gTreeHeadObject10.Next(&nodeType->treeNode);
			nodeType = node != 0 ? reinterpret_cast<NodeTypeBase*>(reinterpret_cast<char*>(node) - 0x1C) : 0;
		}
		return nodeType;
	}
#endif

	// FUNCTION: ENGINE 0x10AD10A0
	int CompareNodeTypeName(const unsigned __int64* key, const NodeTypeBase* nodeType)
	{
		const unsigned __int64& mine = *key;
		const unsigned __int64& other = nodeType->name.key;
		if (mine < other)
		{
			return -1;
		}
		if (mine > other)
		{
			return 1;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x10AD2E90
	int ComparePinDataTypeName(const unsigned __int64* key, const PinDataTypeBase* dataType)
	{
		const unsigned __int64& mine = *key;
		const unsigned __int64& other = dataType->name.key;
		if (mine < other)
		{
			return -1;
		}
		if (mine > other)
		{
			return 1;
		}
		return 0;
	}
	// FUNCTION: ENGINE 0x10AD0480
	const char* Unknown10AD0480()
	{
		return "";
	}

}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10AD18A0

namespace
{
	// How the objects of this registry are found from their tree nodes and ordered
	struct NodeTypeByName
	{
		typedef mgraph::NodeTypeBase Object;
		static om::TreeNode* NodeOf(Object* object)
		{
			return &object->treeNode;
		}
		static Object* ObjectOf(om::TreeNode* node)
		{
			return node != 0 ? reinterpret_cast<Object*>(reinterpret_cast<char*>(node) - 0x1C) : 0;
		}
		static int Compare(Object* object, Object* other)
		{
			return om::CompareNames(object->name, other->name);
		}
		static int CompareAtLeaf(Object* object, Object* other)
		{
			return om::CompareNames(object->name, other->name);
		}
	};
}

// FUNCTION: ENGINE 0x10AD1290
bool om::TreeHead::InsertNodeTypeKey(void* object)
{
	OM_INSERT_INTO_TREE(NodeTypeByName, static_cast<mgraph::NodeTypeBase*>(object))
}
