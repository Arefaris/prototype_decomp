// engine::GameObject (RTTI: 7 vftable slots, bases content::MetaLoadObject / LoadObject / core::IRefCount; 0x60
// bytes), gameobject.cpp (unit 0x107E05A0 - 0x107E1D20, no assert path; the file name is a guess): named attributes
// (the transform among them), a dynamic attribute list, the behaviour controller and the master table index.
#ifndef ENGINE_GAMEOBJECT_GAMEOBJECT_H
#define ENGINE_GAMEOBJECT_GAMEOBJECT_H

#include "code/container/arraydynamic.h"
#include "code/core/name.h"
#include "code/content/loadinventory.h"
#include "code/content/metatype.h"
#include "code/engine/gameobject/behaviour.h"
#include "code/math/matrix.h"

namespace fight
{
	class Branch;
}

namespace engine
{
	struct Message;
	class ScenarioTreeBehaviour;

	// The dynamic attribute list heap and length (gameobjectsystem.cpp's InitGameObjectSystem sets them)
	extern int gAttributeListHeap;
	extern unsigned int gAttributeListLength;

	// engine::BaseAttribute / engine::Attribute<T> (RTTI names; the GameObject's transform is an
	// Attribute<math::Matrix> found through dynamic_cast)
	class BaseAttribute
	{
	public:
		// 0x1086C900 / 0x1086C940 (the attribute unit)
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		virtual ~BaseAttribute()
		{
		}
	};

	// engine::ConstAttribute<T> (RTTI; one vftable slot, reflected as "Const...Attribute" with the member "value"):
	// the part of an attribute that holds the value; Attribute<T> is the writable kind (the attribute unit,
	// 0x1086C900 - 0x1086DEC0, reflects the types int, float, bool, Vector, Matrix, Name, Pose* and
	// GenericScriptValue)
	template<class T> class ConstAttribute : public BaseAttribute
	{
	public:
		ConstAttribute()
		{
		}
		explicit ConstAttribute(T newValue) :
			value(newValue)
		{
		}
		T* GetPointer()
		{
			return &value;
		}

		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		T value;
	};

	template<class T> class Attribute : public ConstAttribute<T>
	{
	public:
		// Out of line in the attribute's unit (Attribute<math::Matrix>: 0x1028AB90, starts at the identity)
		Attribute();
		// The attribute made with a value (the content library's instance creators inline the default value)
		explicit Attribute(T newValue) :
			ConstAttribute<T>(newValue)
		{
		}

		virtual T& Get();

		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	};

	// A name is laid out at a multiple of 8 (the word after the vftable is left empty)
	template<> class ConstAttribute<core::Name<core::CaseSensitiveKey> > : public BaseAttribute
	{
	public:
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		int unknown4;
		core::Name<core::CaseSensitiveKey> value;
	};

	template<> class Attribute<core::Name<core::CaseSensitiveKey> > : public ConstAttribute<core::Name<core::CaseSensitiveKey> >
	{
	public:
		// The vftable's second slot (the engine's copy is in another unit)
		virtual core::Name<core::CaseSensitiveKey>& Get();

		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	};

	// The construction helpers (gameobject.cpp): the heap a game object is being created in and the object being
	// constructed, kept in thread-local slots (names guessed)
	int GetConstructionHeap();
	void SetConstructionHeap(int heap);
	GameObject* GetConstructingObject();
	void SetConstructingObject(GameObject* object);

	// Write access to an attribute's value (null when the object has no such attribute); the object is told with an
	// AttributeUpdatedMessage when the writer goes away (names guessed)
	template<class T> struct AttributeWriter
	{
		// No attribute: the empty name, no object, no value
		AttributeWriter() : name((const char*)0, 1)
		{
			object = 0;
			value = 0;
		}
		AttributeWriter(T* newValue, const content::ObjectName& newName, GameObject* newObject) : name(newName)
		{
			object = newObject;
			value = newValue;
		}
		~AttributeWriter()
		{
			if (value != 0)
			{
				Notify();
				value = 0;
			}
		}
		// Out of line (AttributeWriter<core::Name>: 0x107E1CD0)
		void Notify();

		content::ObjectName name;
		GameObject* object;
		int unknownC;
		T* value;
		int unknown14;
	};

	// An attribute's value, null when the object has no such attribute (returned in memory: it has a constructor)
	template<class T> struct AttributePtr
	{
		AttributePtr()
		{
		}

		T* value;
	};

	class GameObject : public content::MetaLoadObject
	{
	public:
		// An attribute kept under a name (16 bytes; the copy keeps the last word)
		struct AttributeEntry
		{
			static content::ClassInfo* GetClassInfo();

			static content::MemberList* GetMembers();

			AttributeEntry()
				: key(0, 1)
			{
				attribute = 0;
			}
			AttributeEntry(content::ObjectName newKey, BaseAttribute* newAttribute)
				: key(newKey)
			{
				attribute = newAttribute;
			}
			AttributeEntry(const AttributeEntry& other)
				: key(other.key)
			{
				attribute = other.attribute;
			}
			AttributeEntry& operator=(const AttributeEntry& other)
			{
				key = other.key;
				attribute = other.attribute;
				return *this;
			}

			// The reflected members are "key" and "attribute"
			content::ObjectName key;
			BaseAttribute* attribute;
			int unknownC;
		};

		typedef container::ArrayDynamicHeap<AttributeEntry> AttributeList;

		// The attributes added at run time (allocated from the dynamic attribute heap)
		struct DynamicAttributeList : AttributeList
		{
			static content::ClassInfo* GetClassInfo();
			static content::MemberList* GetMembers();

			DynamicAttributeList()
				: AttributeList(gAttributeListLength, container::AllocatorCoreAligned<16>(gAttributeListHeap))
			{
			}
		};

		GameObject();
		static void* operator new(unsigned int size);

		// The reflection data (the class name is plain "GameObject"; members "attributes", "dynamicAttributes" and
		// "behaviourController")
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// The vftable (RTTI: 7 slots; slot 2 is the deleting destructor, slot 6 MetaLoadObject's)
		virtual void AddRef();
		virtual void Release();
		virtual ~GameObject();
		// Registers the object in the master table and starts its behaviours (name guessed)
		virtual void Slot3(int unused);
		// True when the object may be released: its behaviours are stopped and it is unregistered (guessed)
		virtual bool IsReady();
		virtual bool Slot5();

		bool IsRegistered() const;
		bool TestUpdateMask(unsigned short mask) const
		{
			return (behaviours.updateMask & mask) != 0;
		}

		// Delivers the message when a behaviour listens for its type (through the controller's slot 6 / 5)
		bool SendMessage(Message* message);
		bool PostMessage(Message* message);
		void SetTransform(const math::Matrix& matrix);
		void SetPosition(const math::Vector& position);
		void RegisterBehaviour(Behaviour* behaviour);
		void SetRequestBit(unsigned char bit, bool on);
		void SetBehavioursEnabled(bool enabled);
		BaseAttribute* FindAttribute(const content::ObjectName& name);
		// 0x108ED410 (another unit): writes a matrix attribute the object has and tells the object (name guessed)
		void SetMatrixAttribute(const content::ObjectName& name, const math::Matrix& value);
		// The access to a named attribute of type T (out of line in other units: for core::Name 0x10081FE0 and
		// 0x1006AD60)
		template<class T> AttributeWriter<T> GetAttributeWriter(const content::ObjectName& name);
		template<class T> AttributePtr<T> GetAttributePtr(const content::ObjectName& name);
		// Sets the attribute of that name to value, making it when the object has none (out of line in other units:
		// int 0x102DC220, float 0x105927C0, math::Vector 0x10592640)
		template<class T> Attribute<T>* SetAttribute(const content::ObjectName& name, const T& value, bool unknown);
		// The same, answering the attribute (out of line in other units: math::Matrix 0x1028CE40; name guessed)
		template<class T> Attribute<T>* SetAttributeAndGet(const content::ObjectName& name, const T& value, bool unknown);
		// The same without overwriting an existing attribute's value (out of line in the PropBehaviour's unit: 0x10841490)
		template<class T> Attribute<T>* SetAttributeAndGet(const content::ObjectName& name, const T& value);
		// The value of a named attribute of type T, null when there is none
		template<class T> T* GetAttributeValue(const content::ObjectName& name)
		{
			AttributePtr<T> attribute = GetAttributePtr<T>(name);
			return attribute.value;
		}
		void SetActive(bool active);
		void AddAttribute(content::ObjectName name, BaseAttribute* attribute);
		bool AddDynamicAttribute(content::ObjectName name, BaseAttribute* attribute);
		void RemoveDynamicAttribute(const content::ObjectName& name);
		// 0x10963B90 (another unit): the byte at +0x9C, answering the old value (name guess)
		bool SetUnknown9C(bool value);
		// 0x1082FEE0 (the scenario manager's unit): makes the scenario tree behaviour on a root branch, in the
		// construction heap, and adds it (name guessed)
		ScenarioTreeBehaviour* AddScenarioTreeBehaviour(fight::Branch* root);

		AttributeList attributes;
		DynamicAttributeList* dynamicAttributes;
		Attribute<math::Matrix>* transform;
		BehaviourController behaviours;
		// The master table index, 0xFFFF while unregistered
		unsigned short index;
		// 0: updated in the first pass; n: in the n-th deferred pass (after the objects it depends on; guessed)
		unsigned char updatePass;
		unsigned char unknown5B;
		int unknown5C;
	};
}

#endif
