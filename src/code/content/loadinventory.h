// The content library's object store (names from the RTTI: content::LoadObject, content::LoadInventory and its nested
// content::LoadInventory::DynamicCaster<T>). A LoadInventory keeps reference-counted LoadObjects by name; the game
// object system keeps every game object in one (0x112836F4) that it adds to the root inventory (0x11283818). The
// classes live in another unit (0x105FE690 - 0x10603xxx); only what the engine's users need is reconstructed, the
// member names are guesses.
#ifndef CONTENT_LOADINVENTORY_H
#define CONTENT_LOADINVENTORY_H

#include "code/content/metatype.h"
#include "code/core/criticalsection.h"
#include "code/core/memory/imemoryallocator.h"
#include "code/core/name.h"

namespace content
{
	typedef core::Name<core::CaseSensitiveKey> ObjectName;

	class LoadObject : public core::IRefCount
	{
	public:
		LoadObject()
		{
			refCount = 0;
		}

		// 0x105FE690 / 0x105FE720: the class's allocation forwards to operator new[] / delete[]
		static void* operator new(unsigned int size);
		// 0x105FE6C0: from the heap the second argument names
		static void* operator new(unsigned int size, int heap);
		static void operator delete(void* block);

		// The vftable (RTTI: 5 slots; slot 2 is the deleting destructor)
		virtual void AddRef();
		virtual void Release();
		virtual void Slot3(int unused);
		// True when the object may be released (meaning guessed from the game objects)
		virtual bool IsReady();

		// The reference count (AddRef / Release are interlocked)
		volatile int refCount;
	};

	// content::MetaLoadObject (RTTI: 7 slots, the reflected load objects' base)
	class MetaLoadObject : public LoadObject
	{
	public:
		virtual bool Slot5();
		// Takes the name the object is kept under (meaning guessed from the game objects)
		virtual void SetName(const ObjectName& name);
	};

	// The lock of every inventory (a critical section, 0x11276950)
	extern unsigned char gInventoryLock[24];
	// 0x10601BB0 / 0x10601BC0: make and delete the lock (names guessed)
	void InitInventoryLock();
	void DeleteInventoryLock();

	class LoadInventory : public LoadObject
	{
	public:
		// The name table (0x28 bytes): count slots of objects and their names; a removed slot points at deleted
		struct Table
		{
			unsigned int count;
			int unknown4;
			int unknown8;
			bool unknownC;
			int unknown10;
			int unknown14;
			int unknown18;
			core::IRefCount** objects;
			ObjectName* names;
			int deleted;

			// 0x10602850: empties the table (name guess)
			void Clear();
			// 0x10602E60: called when unknown8 grows past unknown10 (meaning unknown)
			void Unknown10602E60();

			// The name of object, or the empty name
			ObjectName GetName(LoadObject* object)
			{
				for (unsigned int i = 0; i < count; i++)
				{
					if (objects[i] == object)
					{
						return names[i];
					}
				}
				return ObjectName();
			}
		};

		// Walks the objects of an inventory, holding a reference to it and optionally the inventory lock
		class Iterator
		{
		public:
			// Holding the lock
			explicit Iterator(LoadInventory* newInventory)
			{
				table = newInventory->table;
				inventory = newInventory;
				lock = true;
				newInventory->AddRef();
				core::CriticalSectionEnter(gInventoryLock);
			}
			Iterator(LoadInventory* newInventory, bool newLock)
			{
				table = newInventory->table;
				index = 0;
				inventory = newInventory;
				lock = newLock;
				inventory->AddRef();
				if (lock)
				{
					core::CriticalSectionEnter(gInventoryLock);
				}
			}
			~Iterator()
			{
				if (lock)
				{
					core::CriticalSectionLeave(gInventoryLock);
				}
				inventory->Release();
			}

			// The next used slot's object, null at the end (the engine's calls go to a copy at 0x102D22C0)
			core::IRefCount* NextObject()
			{
				Table* t = table;
				unsigned int i = index;
				do
				{
					i++;
				}
				while (i < t->count && (t->objects[i] == 0 || t->objects[i] == (core::IRefCount*)&t->deleted));
				index = i;
				return i >= t->count ? 0 : t->objects[i];
			}
			// The first / next object that is a T
			template<class T> T* First()
			{
				index = -1;
				core::IRefCount* object = NextObject();
				if (dynamic_cast<T*>(object) != 0)
				{
					return static_cast<T*>(object);
				}
				return Next<T>();
			}
			template<class T> T* Next()
			{
				core::IRefCount* object = NextObject();
				while (object != 0 && dynamic_cast<T*>(object) == 0)
				{
					object = NextObject();
				}
				return static_cast<T*>(object);
			}

			Table* table;
			unsigned int index;
			LoadInventory* inventory;
			bool lock;
		};

		// The filter of a lookup: answers the object as T, or null (one virtual slot)
		class DynamicCasterBase
		{
		public:
			virtual core::IRefCount* Cast(core::IRefCount* object) = 0;
		};

		template<class T> class DynamicCaster : public DynamicCasterBase
		{
		public:
			virtual core::IRefCount* Cast(core::IRefCount* object)
			{
				return dynamic_cast<T*>(object);
			}
		};

		// 0x106033D0: capacity is the size of the name table (a power of two)
		explicit LoadInventory(unsigned int capacity);

		// The vftable (RTTI: 8 slots; 0 / 1 are 0x105FE740 / 0x105FE750)
		virtual void AddRef();
		virtual void Release();
		// Slot 5: the object of name that the caster accepts, searching the inventories inside too when recursive;
		// slot 7: only this inventory (meanings guessed)
		virtual LoadObject* FindObject(DynamicCasterBase* caster, const ObjectName& name, bool recursive);
		virtual void Slot6();
		virtual LoadObject* GetObject(DynamicCasterBase* caster, const ObjectName& name);

		ObjectName GetName(LoadObject* object)
		{
			return table->GetName(object);
		}
		template<class T> T* Find(const ObjectName& name)
		{
			DynamicCaster<T> caster;
			return (T*)FindObject(&caster, name, true);
		}
		template<class T> T* Get(const ObjectName& name)
		{
			DynamicCaster<T> caster;
			return static_cast<T*>(GetObject(&caster, name));
		}
		// 0x108C0E60 / 0x108C0EA0: the object of this name as a T, searching the inventories inside too (the flag
		// the name is built with is unknown)
		template<class T> T* Find(const char* name)
		{
			DynamicCaster<T> caster;
			return (T*)FindObject(&caster, ObjectName(name, 1), true);
		}

		// 0x106032F0 / 0x10603560: adds an object under a name / takes it out again
		void Add(const ObjectName& name, LoadObject* object);
		bool Remove(LoadObject* object, bool unknown);
		// 0x106036C0: takes the object out of the slot of name (lock: take the inventory lock)
		void Remove(const ObjectName& name, LoadObject* object, bool lock);
		// 0x10601C30 / 0x106031D0 (meaning unknown; the setter takes the lock and copies the flag into the table)
		bool GetUnknown8();
		// 0x10602DF0: empties the name table (under the inventory lock; meaning guessed)
		void Clear();
		void SetUnknown8(bool value);
		// 0x10601BD0: puts object at +0x10 under the inventory lock, releasing the one there (name guessed)
		void SetUnknown10(core::IRefCount* object);

		bool unknown8;
		bool unknown9;
		Table* table;
		unsigned char unknown10[0x24 - 0x10];

	public:
		void Unknown10601C40(unsigned char a0);
	};

	// The root inventory (0x11283818)
	extern LoadInventory* gRootInventory;

	// The meta type of a member that refers to an inventory object the caster accepts (0x105FEC50). A value is the
	// pointer to the object, counted; the member names are guesses.
	class ReferenceMetaType : public MetaType
	{
	public:
		ReferenceMetaType(LoadInventory::DynamicCasterBase* caster, const char* code);

		virtual void Slot0();
		virtual void Slot1();
		virtual void Slot2();
		virtual void Slot3();
		virtual void Slot4();
		virtual void Slot6();
		virtual void Slot7();
		virtual void Slot8();
		virtual void Slot9();
		virtual void Slot10();
		virtual void Slot11();

		// The object behind a value (slot 12) and the value's new object (slot 13; the name only matters to the
		// named kind, which keeps it as well)
		virtual LoadObject* Get(const void* object);
		virtual void Set(void* object, LoadObject* value, const ObjectName* name);

		// The slots as the engine's code takes them (see VectorMetaType); a is the inventory the names are looked up in
		// 0x105FF200 (slot 0) / 0x105FF100 (slot 1)
		bool ReadText(TextReadStream* reader, void* object, int a, int b);
		void ReadBinary(ReadContext* context, void* object, int a, int b);
		// 0x105FF290 (slot 2) / 0x105FF180 (slot 3) / 0x105FEF00 (slot 11)
		void WriteText(TextWriter* writer, const void* object, int a);
		void WriteBinary(WriteContext* context, const void* object, int a);
		void WriteBinaryShort(WriteContext* context, const void* object);
		// 0x105FEC70 (slot 4): reads the name of each side that has one, writes the common name as text when they
		// are equal and else the names under their names
		bool Compare(ReadContext* first, const char* firstName, ReadContext* second, const char* secondName,
			int unused, TextWriter* log);
		// 0x105FEE50 (slot 6) / 0x105FF2D0 (slot 7) / 0x105FF310 (slot 8) / 0x105FEED0 (slot 9: always 1) / 0x105FEEE0
		// (slot 10)
		void* Create();
		void Destroy(void* object);
		void Copy(void* destination, const void* source, int a);
		int Unknown9(int a, int b);
		void Describe(MemberEntry** cursor, void* object, int unused);
		// 0x105FEE10: the name of the object a value refers to; the engine reports that it cannot know it
		const char* GetObjectName(const void* object);

		LoadInventory::DynamicCasterBase* caster;

	public:
		void Unknown105FF2C0(int a0, int a1);
	};

	// Reads and writes a reference member through accessors (RTTI: 2 slots)
	struct ReferenceMetaTypeGetSetter
	{
	public:
		virtual LoadObject* Get(const void* object) = 0;
		virtual void Set(void* object, LoadObject* value) = 0;
	};

	// A reference member reached through accessors (0x105FEF80)
	class ReferenceMetaTypeGetSet : public ReferenceMetaType
	{
	public:
		ReferenceMetaTypeGetSet(LoadInventory::DynamicCasterBase* caster, ReferenceMetaTypeGetSetter* getSetter,
			const char* code);

		// 0x105FEFB0 / 0x105FEFE0: the member's own accessors when the value is not the meta system's
		virtual LoadObject* Get(const void* object);
		virtual void Set(void* object, LoadObject* value, const ObjectName* name);

		ReferenceMetaTypeGetSetter* getSetter;
	};

	// A reference that keeps its name as well: a value of the meta system is the pointer and the name (RTTI: 3 slots)
	struct NamedReferenceMetaTypeGetSetter
	{
	public:
		virtual const ObjectName* GetName(const void* object) = 0;
		virtual LoadObject* GetObject(const void* object) = 0;
		virtual void Set(void* object, LoadObject* value, const ObjectName* name) = 0;
	};

	// The value of the meta system for a named reference (16 bytes, 8 aligned)
	struct NamedReferenceValue
	{
		NamedReferenceValue()
		{
		}

		LoadObject* object;
		int unknown4;
		ObjectName name;
	};

	// A named reference member reached through accessors (0x105FF030)
	class NamedReferenceMetaTypeGetSet : public ReferenceMetaType
	{
	public:
		NamedReferenceMetaTypeGetSet(LoadInventory::DynamicCasterBase* caster, NamedReferenceMetaTypeGetSetter* getSetter,
			const char* code);

		// Slots 2, 3, 6, 7 and 8 are the named kind's own: the text and binary writers write the name the value holds
		virtual void Slot2();
		virtual void Slot3();
		virtual void Slot6();
		virtual void Slot7();
		virtual void Slot8();
		virtual LoadObject* Get(const void* object);
		virtual void Set(void* object, LoadObject* value, const ObjectName* name);
		// Slot 14
		virtual const ObjectName* GetName(const void* object);

		// 0x105FF460 (slot 2) / 0x105FF3D0 (slot 3)
		void WriteText(TextWriter* writer, const void* object, int a);
		void WriteBinary(WriteContext* context, const void* object, int a);
		// 0x105FF4A0 (slot 6) / 0x105FF520 (slot 7) / 0x105FF060 (slot 8)
		void* Create();
		void Destroy(void* object);
		void Copy(void* destination, const void* source, int a);

		NamedReferenceMetaTypeGetSetter* getSetter;
	};

	// The meta type of a reference to a T member of class C
	template<class C, class T> ReferenceMetaType* GetReferenceMetaType(const char* code)
	{
		static LoadInventory::DynamicCaster<T> sCaster;
		static ReferenceMetaType sType(&sCaster, code);
		return &sType;
	}

	// The same for a class that reflects several references to one type: one instance per member (Id tells them apart; the
	// reconstruction counts them), so each keeps a caster and a meta type of its own
	template<class C, class T, int Id> ReferenceMetaType* GetMemberReferenceMetaType(const char* code)
	{
		static LoadInventory::DynamicCaster<T> sCaster;
		static ReferenceMetaType sType(&sCaster, code);
		return &sType;
	}
}

// A reference member of class C reached through a getter and a setter (RTTI: global namespace)
template<class C, class T> class ReferenceMemberGetSetter : public content::ReferenceMetaTypeGetSetter
{
public:
	typedef T* (C::*Getter)() const;
	typedef void (C::*Setter)(T*);

	ReferenceMemberGetSetter(Getter newGetter, Setter newSetter)
	{
		getter = newGetter;
		setter = newSetter;
	}

	virtual content::LoadObject* Get(const void* object)
	{
		return (content::LoadObject*)(((const C*)object)->*getter)();
	}
	virtual void Set(void* object, content::LoadObject* value)
	{
		(((C*)object)->*setter)((T*)value);
	}

	Getter getter;
	Setter setter;
};

namespace content
{
	template<class C, class T> ReferenceMetaType* GetReferenceMemberMetaType(T* (C::*getter)() const,
		void (C::*setter)(T*), const char* code)
	{
		static ReferenceMemberGetSetter<C, T> sGetSetter(getter, setter);
		static LoadInventory::DynamicCaster<T> sCaster;
		static ReferenceMetaTypeGetSet sType(&sCaster, &sGetSetter, code);
		return &sType;
	}

	// The same for a class that reflects several members of one type through accessors (Id tells them apart)
	template<class C, class T, int Id> ReferenceMetaType* GetReferenceMemberMetaTypeAt(T* (C::*getter)() const,
		void (C::*setter)(T*), const char* code)
	{
		static ReferenceMemberGetSetter<C, T> sGetSetter(getter, setter);
		static LoadInventory::DynamicCaster<T> sCaster;
		static ReferenceMetaTypeGetSet sType(&sCaster, &sGetSetter, code);
		return &sType;
	}

	// The same with an identifier, for a class that reflects several members of one type
	template<class C, class T, int Id> ReferenceMetaType* GetReferenceMemberMetaType(T* (C::*getter)() const,
		void (C::*setter)(T*), const char* code)
	{
		static ReferenceMemberGetSetter<C, T> sGetSetter(getter, setter);
		static LoadInventory::DynamicCaster<T> sCaster;
		static ReferenceMetaTypeGetSet sType(&sCaster, &sGetSetter, code);
		return &sType;
	}
}

#endif
