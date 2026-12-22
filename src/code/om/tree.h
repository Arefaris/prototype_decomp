// The red-black trees the om library keeps its registries in (the nodes sit inside the objects they order).
#ifndef OM_TREE_H
#define OM_TREE_H

#include "code/om/name.h"
#include <typeinfo>

namespace audio
{
	class FileDecoder;
}

namespace om
{
	class DynamicPropertyBase;
	class Entity;
	class EntityTypeBase;
	template<class B> class FactoryBase;
	class MetaClassBase;
	class MetaTypeBase;
	class String;
	struct EnumValue;

	// A node of an intrusive red-black tree (the engine's colors are 0 for black and 1 for red)
	struct TreeNode
	{
		TreeNode* left;
		TreeNode* right;
		TreeNode* parent;
		int color;
	};

	// The head of such a tree: the root and the node that stands for "no node" (0x14 bytes). The operations are the
	// ones of the standard library's red-black tree of that time, over nodes that sit inside the objects they order.
	class TreeHead
	{
	public:
		// 0x105B5D80 / 0x105B5DD0
		TreeHead();
		~TreeHead();
		// 0x105B5DA0
		void Clear();
		// 0x105B5DE0
		bool IsEmpty() const;
		// 0x105B5DF0 / 0x105B5E10: the first and the last node, null when there is none
		TreeNode* First();
		TreeNode* Last();
		// 0x105B5E30 / 0x105B5E80: the node after and before another, null at the ends
		TreeNode* Next(TreeNode* node);
		TreeNode* Previous(TreeNode* node);
		// 0x105B5ED0: the node that many steps from the first one, null when there are not as many
		TreeNode* At(unsigned int index);
		// 0x105B5F10
		unsigned int Count();
		// 0x105B5F40 / 0x105B5F90
		void RotateLeft(TreeNode* node);
		void RotateRight(TreeNode* node);
		// 0x105B5FF0: the node after another, the head's own node at the end
		TreeNode* Successor(TreeNode* node);
		// 0x105B6030: restores the colors after a black node was taken out
		void FixAfterErase(TreeNode* node);
		// 0x105B6180
		bool Contains(TreeNode* node);
		// 0x105B61B0: takes the node out
		void Erase(TreeNode* node);
		// 0x1086FF50: enters an audio sound (engine::AudioSound) into the tree in the order of its name (name guess)
		void InsertAudioSound(void* sound);
		// 0x105B5880: enters an entity under its name (name guessed); false when an entity of that name is there already
		bool InsertEntity(Entity* entity);
		// 0x105B4D40 / 0x105B4F60: enters an entity type under its name, and under its type_info (names guessed)
		bool InsertEntityTypeByName(EntityTypeBase* type);
		bool InsertEntityTypeByType(EntityTypeBase* type);
		// 0x105B54A0: the entity type registered for a type_info (name guessed)
		EntityTypeBase* FindEntityType(const type_info& type);
		// 0x105B53C0: the first entity type registered under a name (name guessed)
		EntityTypeBase* FindEntityTypeByName(const char** name);
		// 0x105B57D0: the first entity of a name (name guessed)
		Entity* FindEntity(const ClassName& name);
		// 0x105B7140 / 0x105B6470: enters a type description under its name, and under its type_info (names guessed)
		bool InsertMetaTypeByName(MetaTypeBase* metaType);
		bool InsertMetaTypeByType(MetaTypeBase* metaType);
		// 0x105B67A0: the type description registered for a type_info (name guessed)
		MetaTypeBase* FindMetaType(const type_info& type);
		// 0x10A9EB50 / 0x10A9F660 / 0x10AA51A0: the factory of the dynamic properties that is registered for a type_info, and
		// enters a factory under its type_info and under its name (names guessed)
		FactoryBase<DynamicPropertyBase>* FindDynamicPropertyFactory(const type_info& type);
		bool InsertDynamicPropertyFactoryByType(FactoryBase<DynamicPropertyBase>* factory);
		bool InsertDynamicPropertyFactoryByName(FactoryBase<DynamicPropertyBase>* factory);
		// 0x105C0AB0 / 0x105C0170: enters a class description under its name, and under its type_info (names guessed)
		bool InsertMetaClassByName(MetaClassBase* metaClass);
		bool InsertMetaClassByType(MetaClassBase* metaClass);
		// 0x105C0440 (name guessed): the class description registered for a type_info
		MetaClassBase* FindMetaClassByType(const type_info& type);
		// 0x105E4210 / 0x105E4430: enters an object that has its tree node at 8 and its name at 0x18; false when
		// an object of that name is there already
		template<class T> bool InsertByName(T* object);
		// 0x105DC3E0 / 0x105DC230: enters an object that has its tree node at 0x1C and its index at 0x10; false when an
		// object of that index is there already
		template<class T> bool InsertByIndex(T* object);
		// 0x105DC960 / 0x105DC9E0: the first object of an index (the nodes at 0x1C, the indices at 0x10)
		template<class T> T* FindByIndex(const int* index);
		// 0x105C0750 (attributes), 0x105C07B0 (properties), 0x105C0780 (methods): takes the objects that have their tree
		// node at 8 out one by one and deletes them
		template<class T> void DeleteAll();
		// 0x10AD1290 (name guess): enters a node type into the registry of the node types: the object's tree node
		// sits at 0x1C and its 64-bit name key at 0x10; false when an object of that key is there already
		bool InsertNodeTypeKey(void* object);
		// 0x10AD3010 (name guess): enters a pin data type into the registry of the pin data types: the object's
		// tree node sits at 0x10 and its 64-bit name key at 0x8; false when an object of that key is there already
		bool InsertPinDataTypeKey(void* object);
		// 0x105C07E0 (attributes), 0x105C0890 (methods), 0x105C0940 (properties): the first object of a name, for the objects
		// that have their tree node at 8 (names guessed)
		template<class T> T* FindByClassName(const ClassName* name);
		// 0x105CE830 (the strips of a mixer): enters an object that has its tree node and its name; false when an object of
		// that name is there already (name guessed)
		template<class T> bool InsertByClassName(T* object);
		// 0x105EB910 / 0x105EBA10 / 0x105EB9E0: for the entries of an enumeration (the value tree holds the first node of
		// the entry, the name tree its second): the first entry of a value, the first entry of a name, and deleting all
		TreeNode* FindFirstByValue(const int* value);
		EnumValue* FindByName(const ClassName* name);
		void DeleteAllEnumValues();
		// 0x105EB6E0 / 0x105EBAC0 (names guessed): enter an entry of an enumeration in the tree by its value and in the tree by its
		// name; false when there is one of that value or name already
		// 0x105C09F0 (name guessed): the class description of a name in the registry of the descriptions
		MetaClassBase* FindMetaClassByName(const ClassName* name);
		bool InsertByValue(EnumValue* entry);
		bool InsertEnumValueByName(EnumValue* entry);
		// 0x105C76A0: enters a decoder of the audio library under its extension; false when one of that extension is there already (name guess)
		bool InsertDecoder(audio::FileDecoder* decoder);

		TreeNode* root;
		TreeNode nil;

	public:
		void Unknown105B5DC0(int a0);
	};
}

#endif
