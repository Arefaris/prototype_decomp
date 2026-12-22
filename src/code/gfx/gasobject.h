// The objects of the script of the Scaleform GFx library inside the engine DLL (class names from the RTTI; method and
// member names are guesses, most slots go by their offset in the vftable).
#ifndef GFX_GASOBJECT_H
#define GFX_GASOBJECT_H

#include "code/gfx/gfxascharacter.h"
#include "code/gfx/gfxresourcekey.h"
#include "code/gfx/grenderer.h"

// A string of the script, counted by whoever keeps it
struct GASStringNode
{
	// 0x10A23290: makes the lower case twin used by the old movies' comparisons
	void ResolveLowercase();
	// 0x10A22AD0: gives a node nobody counts back
	void ReleaseNode();
	void Release()
	{
		mRefCount--;
		if (mRefCount == 0)
		{
			ReleaseNode();
		}
	}

	const char* mData;        // 0x00
	void* mUnknown04;         // 0x04
	GASStringNode* mLower;    // 0x08
	int mRefCount;            // 0x0C
	unsigned int mHash;       // 0x10
	unsigned int mSize;       // 0x14
};

// The handle the script passes a string by; it counts the node
struct GASString
{
	~GASString()
	{
		mNode->Release();
	}
	// 0x10A23140 / 0x10A222B0
	void operator=(const char* text);
	int GetLength() const;
	void Init(const GASString& source)
	{
		mNode = source.mNode;
		mNode->mRefCount++;
	}

	GASStringNode* mNode;
};

// The global state of the script (RTTI: GASGlobalContext); only the built in names that are used here
struct GASGlobalContext
{
	unsigned char unknown00[0x10];
	GASString mEmptyString;          // 0x10
	unsigned char unknown14[0xE8 - 0x14];
	GASString mUnknownE8;            // 0xE8
	unsigned char unknownEC[0x11C - 0xEC];
	GASString mPrototype;            // 0x11C
	GASString mUnknown120;           // 0x120
	GASString mConstructorName;      // 0x124
	GASString mConstructorPropName;  // 0x128
	unsigned char unknown12C[0x1D4 - 0x12C];
	GASString mUnknown1D4;           // 0x1D4
	unsigned char unknown1D8[0x238 - 0x1D8];
	GASString mLengthName;           // 0x238
	unsigned char unknown23C[0x290 - 0x23C];
	class GASObject* mUnknown290;    // 0x290
};

// What the script's strings are made with (RTTI: GASStringContext)
struct GASStringContext
{
	// movies of version 7 and later compare names exactly, older ones ignore case
	bool CompareBuiltin(const GASString& builtin, const GASString& name) const
	{
		if (mSWFVersion > 6)
		{
			return builtin.mNode == name.mNode;
		}
		if (!name.mNode->mLower)
		{
			name.mNode->ResolveLowercase();
		}
		return builtin.mNode->mLower == name.mNode->mLower;
	}
	// 0x109C4130: the same against a name written out
	bool CompareConstString(const GASString& name, const char* text) const;

	GASGlobalContext* mGlobal;  // 0x00
	unsigned char mSWFVersion;  // 0x04
};

class GFxMovieRoot;

class GASEnvironment
{
public:
	// 0x109CC030: the movie the script runs in
	GFxMovieRoot* GetMovieRoot() const;

	unsigned char unknown00[0x78];
	GASStringContext mContext; // 0x78
};

// What a function of the script is called with
class GASFnCall
{
public:
	unsigned char unknown00[0x18];
	GASEnvironment* mEnvironment; // 0x18
};

// A value of the script
#pragma pack(push, 4)
class GASObject;
class GASFunctionObject;
class GASFunctionRef;

class GASValue
{
public:
	enum Type
	{
		Undefined = 0,
		Boolean = 2,
		Number = 3,
		Integer = 4,
		String = 5,
		Unset = 10
	};

	// 0x10A271C0 / 0x10A26650
	double ToNumber(GASEnvironment* environment) const;
	bool ToBool(GASEnvironment* environment) const;
	// 0x10A26880
	GASObject* ToObject(GASEnvironment* environment) const;
	// 0x10A26BF0 / 0x10A276A0 / 0x10A26AC0
	GASValue& operator=(const GASValue& value);
	void SetAsFunction(const GASFunctionRef& function);
	// 0x10A279F0: keeps the object (a function object as the function it is)
	void SetAsObject(GASObject* object);
	void DropRefs();
	// 0x10A27120
	GASString ToString(GASEnvironment* environment, int precision) const;
	// 0x10A26760
	GASFunctionRef ToFunction(GASEnvironment* environment) const;
	void SetInt(int value)
	{
		if (mType >= String)
		{
			DropRefs();
		}
		mType = Integer;
		mInt = value;
	}
	void SetBool(bool value)
	{
		DropRefs();
		mType = Boolean;
		mBool = value;
	}

	GASValue()
	{
		mType = Undefined;
	}
	GASValue(bool value)
	{
		mType = Boolean;
		mBool = value;
	}
	GASValue(double value)
	{
		mNumber = value;
		mType = Number;
	}
	GASValue(GASStringNode* value)
	{
		value->mRefCount++;
		mType = String;
		mString = value;
	}
	GASValue(Type type)
	{
		mType = (unsigned char)type;
	}
	static void* operator new(unsigned int size)
	{
		return GMemory::Alloc(size);
	}
	static void operator delete(void* block)
	{
		GMemory::Free(block);
	}
	void SetUndefined()
	{
		DropRefs();
		mType = Undefined;
	}
	~GASValue()
	{
		if (mType >= String)
		{
			DropRefs();
		}
	}

	unsigned char mType;      // 0x00
	unsigned char mPropFlags; // 0x01
	union
	{
		unsigned char mRaw[0x0C];
		int mInt;
		bool mBool;
		double mNumber;
		GASStringNode* mString;
	};
};
#pragma pack(pop)

// A member of an object: the value and its property flags
struct GASMember
{
	GASMember()
	{
		mValue.mPropFlags = 0;
	}

	GASValue mValue; // 0x00
};

// The variables of one call of a function written in ActionScript
class GASLocalFrame : public GRefCountBase<GASLocalFrame>
{
};

// A function of the script and the frame it was made in; the flags say which of the two it does not count
class GASFunctionRef
{
public:
	enum
	{
		WeakLocalFrame = 1,
		WeakFunction = 2
	};

	GASFunctionRef(GASFunctionObject* function, unsigned char flags)
	{
		Init(function, flags);
	}
	GASFunctionRef(const GASFunctionRef& source, unsigned char flags)
	{
		Init(source, flags);
	}
	// 0x10A23690 / 0x10A23B40
	void Init(GASFunctionObject* function, unsigned char flags);
	void Init(const GASFunctionRef& source, unsigned char flags);
	// 0x10A236E0 / 0x10A23B90
	~GASFunctionRef();
	void operator=(const GASFunctionRef& source);
	// 0x10A23770 / 0x10A23800
	void SetLocalFrame(GASLocalFrame* frame, bool weak);
	bool operator!=(const GASFunctionRef& other) const;

	GASFunctionObject* mFunction;  // 0x00
	GASLocalFrame* mLocalFrame;    // 0x04
	unsigned char mFlags;          // 0x08
};

// A pointer to an object that is told when the object goes away (name guessed)
template<class T>
class GWeakPtr
{
public:
	GWeakPtr() : mProxy(0), mObject(0)
	{
	}
	~GWeakPtr()
	{
		if (mProxy)
		{
			mProxy->Release();
		}
	}
	T* Get()
	{
		if (mObject && !mProxy->mAlive)
		{
			if (mProxy)
			{
				mProxy->Release();
			}
			mProxy = 0;
			mObject = 0;
		}
		return mObject;
	}
	__forceinline void Set(T* object)
	{
		mObject = object;
		if (object)
		{
			GWeakProxy* proxy = object->GetWeakProxy();
			if (mProxy)
			{
				mProxy->Release();
			}
			mProxy = proxy;
		}
		else
		{
			if (mProxy)
			{
				mProxy->Release();
			}
			mProxy = 0;
		}
	}

	GWeakProxy* mProxy; // 0x00
	T* mObject;         // 0x04
};

// A growing array (name guessed)
template<class T>
class GArray : public GNewOverrideBase
{
public:
	GArray() : mData(0), mSize(0), mCapacity(0)
	{
	}
	GArray(unsigned int size) : mData(0), mSize(0), mCapacity(0)
	{
		Resize(size);
	}
	~GArray()
	{
		Resize(0);
		if (mData)
		{
			GMemory::Free(mData);
		}
	}
	void Resize(unsigned int size);

	T* mData;            // 0x00
	unsigned int mSize;  // 0x04
	unsigned int mCapacity;
};

// A name looked up without regard to case
struct GASCaseInsensitiveKey
{
	GASCaseInsensitiveKey(const GASString& key) : mKey(&key)
	{
		if (!key.mNode->mLower)
		{
			key.mNode->ResolveLowercase();
		}
	}

	const GASString* mKey;
};

// Whether a name is matched with case
struct GASCaseSensitivity
{
	GASCaseSensitivity(bool caseSensitive) : mCaseSensitive(caseSensitive)
	{
	}

	bool mCaseSensitive;
};

// The hash of an object's members by name (method names are guesses; only its table pointer is kept here)
template<class T>
class GASStringHash
{
public:
	struct Table
	{
		unsigned int mEntryCount;
		unsigned int mSizeMask;
		// followed by the entries
	};
	struct Entry
	{
		int mNextInChain;
		GASString mKey;
		T mValue;
	};
	struct Iterator
	{
		bool IsEnd() const
		{
			return !mHash || !mHash->mTable || mIndex > mHash->mTable->mSizeMask;
		}
		Entry* operator->() const
		{
			return (Entry*)(mHash->mTable + 1) + mIndex;
		}

		const GASStringHash* mHash;
		unsigned int mIndex;
	};
	struct Pair
	{
		const GASString* mKey;
		const T* mValue;
	};

	static void operator delete(void* block)
	{
		GMemory::Free(block);
	}
	// 0x109BF790 / 0x109BFD30
	GASStringHash() : mTable(0)
	{
	}
	~GASStringHash();

	// 0x10A36310 / 0x10A364F0 / 0x10A36CA0 / 0x10A358E0 / 0x10A36E20
	bool Get(const GASString& key, T* value) const;
	bool GetCaseInsensitive(const GASCaseInsensitiveKey& key, T* value) const;
	Iterator Find(const GASString& key, GASCaseSensitivity caseSensitivity) const;
	void Remove(const GASString& key);
	void SetRef(const Pair& pair);
	void Set(const GASString& key, const T& value)
	{
		Pair pair;
		pair.mKey = &key;
		pair.mValue = &value;
		SetRef(pair);
	}

	Table* mTable;
};

template<class T>
GASStringHash<T>::~GASStringHash()
{
	if (mTable)
	{
		for (unsigned int i = 0, sizeMask = mTable->mSizeMask; i <= sizeMask; i++)
		{
			Entry* entry = (Entry*)(mTable + 1) + i;
			if (entry->mNextInChain != -2)
			{
				entry->~Entry();
				entry->mNextInChain = -2;
			}
		}
		GMemory::Free(mTable);
		mTable = 0;
	}
}

// The function called when a watched member changes and what it is given
struct GASWatchpoint
{
	GASFunctionRef mCallback; // 0x00
	GASValue mUserData;       // 0x0C
};

// The base of the script's objects (vftables 0x10E90DDC and 0x10E90D84, six and twenty one slots)
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
public:
	GASObject(GASEnvironment* environment);
	// 0x10A37040: with no prototype yet
	GASObject(GASStringContext* context);
	virtual ~GASObject()
	{
		delete mWatchpoints;
	}

	// slots 1 - 5 of the first table
	virtual void SetValue(GASEnvironment* environment, const GASValue& value);
	virtual GASValue GetValue();
	virtual bool Value0C(void* argument0, void* argument1);
	virtual int Value10();
	virtual GASObject* Value14();

	virtual const char* GetTextValue(GASEnvironment* environment) const;
	virtual int GetObjectType() const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
	virtual bool Object14(void* argument0, void* argument1, void* argument2);
	virtual bool Object18(void* argument0, void* argument1);
	virtual bool Object1C(void* argument0, void* argument1, void* argument2);
	virtual bool Object20(void* argument0, void* argument1, void* argument2);
	virtual bool Object24(void* argument0, void* argument1, void* argument2);
	virtual bool Object28(void* argument0, void* argument1, void* argument2, void* argument3);
	virtual bool Object2C(GASStringContext* context, void* name, void* value);
	virtual void Object34(void* argument0, void* argument1);
	virtual bool Object48(void* argument0, void* argument1, void* argument2);
	virtual bool Object4C(void* argument0, void* argument1, void* argument2, void* argument3);
	virtual bool Object50(void* argument0, void* argument1);

	GASStringHash<GASMember>& Members()
	{
		return mMembers;
	}

	GASStringHash<GASMember> mMembers; // 0x18

	GASFunctionRef mResolveHandler;                // 0x1C
	GASStringHash<GASWatchpoint>* mWatchpoints;    // 0x28
	unsigned char unknown2C[0x30 - 0x2C];
};

// A function of the script (vftables 0x10E95394 and 0x10E9533C)
class GASFunctionObject : public GASObject
{
public:
	// slots 6 - 13 of the first table
	virtual void* GetEnvironment(const GASFnCall& fn, void* argument1) const = 0;
	virtual void Invoke(const GASFnCall& fn, void* localFrame, const char* methodName) const = 0;
	virtual bool IsNull() const = 0;
	virtual bool IsEqual(const GASFunctionObject& other) const = 0;
	virtual bool IsCFunction() const;
	virtual bool IsAsFunction() const;
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
	virtual int GetRegisterCount() const = 0;

	// 0x10A24820
	virtual ~GASFunctionObject();
	virtual int GetObjectType() const;
	virtual GASFunctionRef Object30();
};

// A function written in C++ (vftables 0x10E9542C and 0x10E953D4)
class GASCFunctionObject : public GASFunctionObject
{
public:
	typedef void (__cdecl* Function)(const GASFnCall& fn);

	// 0x10A24970
	GASCFunctionObject(Function function);
	// 0x10A24870: without a function
	GASCFunctionObject(GASEnvironment* environment);
	// 0x10A249A0
	virtual ~GASCFunctionObject();

	virtual void* GetEnvironment(const GASFnCall& fn, void* argument1) const;
	virtual void Invoke(const GASFnCall& fn, void* localFrame, const char* methodName) const;
	virtual bool IsNull() const;
	virtual bool IsEqual(const GASFunctionObject& other) const;
	virtual bool IsCFunction() const;
	virtual int GetRegisterCount() const;

	Function mFunction; // 0x30
};

// A function written in ActionScript (vftables 0x10E954E4 and 0x10E9548C)
class GASAsFunctionObject : public GASFunctionObject
{
public:
	virtual void* GetEnvironment(const GASFnCall& fn, void* argument1) const;
	virtual void Invoke(const GASFnCall& fn, void* localFrame, const char* methodName) const;
	virtual bool IsNull() const;
	virtual bool IsEqual(const GASFunctionObject& other) const;
	virtual bool IsAsFunction() const;
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
	virtual int GetRegisterCount() const;

	unsigned char unknown30[0x58 - 0x30];
	int mRegisterCount; // 0x58
};

// What the script reaches its base class by (vftables 0x10E920A4 and 0x10E9204C)
class GASSuperObject : public GASObject
{
public:
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
	virtual bool Object14(void* argument0, void* argument1, void* argument2);
	virtual bool Object18(void* argument0, void* argument1);
	virtual bool Object1C(void* argument0, void* argument1, void* argument2);
	virtual bool Object20(void* argument0, void* argument1, void* argument2);
	virtual bool Object24(void* argument0, void* argument1, void* argument2);
	virtual bool Object28(void* argument0, void* argument1, void* argument2, void* argument3);
	virtual bool Object2C(GASStringContext* context, void* name, void* value);
	virtual GASFunctionRef Object38(GASEnvironment* environment);
	virtual bool Object3C();

	GASObject* mSuperProto;       // 0x30
	unsigned char unknown34[0x3C - 0x34];
	GASFunctionRef mConstructor;  // 0x3C
};

// (RTTI: GASTextFieldObject)
class GASTextFieldObject : public GASObject
{
public:
	// 0x109C2D10
	GASTextFieldObject(GASStringContext* context, GASObject* prototype);
	virtual ~GASTextFieldObject();
	GASTextFieldObject(GASEnvironment* environment);
	virtual GASObject* Value14();
	virtual int GetObjectType() const;

	GWeakPtr<GASObject> mPrototypeObject; // 0x30
	void* mUnknown38;                     // 0x38
};

// (RTTI: GASMovieClipObject)
class GASMovieClipObject : public GASObject
{
public:
	// 0x10A01A70
	GASMovieClipObject(GASStringContext* context, GASObject* prototype);
	GASMovieClipObject(GASEnvironment* environment);
	virtual GASObject* Value14();
	virtual int GetObjectType() const;
	virtual bool Object18(void* argument0, void* argument1);
	virtual bool Object28(void* argument0, void* argument1, void* argument2, void* argument3);
	virtual void Object34(void* argument0, void* argument1);

	// 0x10A01AC0
	GASMovieClipObject(void* context, GFxASCharacter* character);
	// 0x109F95B0 (name guess)
	void InitTracking();
	// 0x109FB1E0: whether this object or a movie clip object it descends from has one of the two flags
	bool Unknown9FB1E0() const;

	GWeakPtr<GASObject> mPrototypeObject; // 0x30
	bool mUnknown38;                      // 0x38
	bool mUnknown39;                      // 0x39
};

// (RTTI: GASButtonObject)
class GASButtonObject : public GASObject
{
public:
	// 0x10A05FB0
	GASButtonObject(GASStringContext* context, GASObject* prototype);
	GASButtonObject(GASEnvironment* environment);
	virtual GASObject* Value14();
	virtual int GetObjectType() const;

	GWeakPtr<GASObject> mPrototypeObject; // 0x30
};

// (RTTI: GASTextFormatObject)
class GASTextFormatObject : public GASObject
{
public:
	virtual ~GASTextFormatObject();
	GASTextFormatObject(GASEnvironment* environment);
	virtual int GetObjectType() const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);

	unsigned char unknown30[0x88 - 0x30];
};

// What a broadcaster keeps of one listener (name guessed; 8 bytes, only the array's size is used)
struct GASBroadcasterListener;

// (RTTI: GASAsBroadcaster)
class GASAsBroadcaster : public GASObject
{
public:
	// 0x10A4A1D0: what the constructor with an environment does after the members (name guess)
	void InitWithEnvironment(GASEnvironment* environment);
	// 0x10A4AC90
	GASAsBroadcaster(GASStringContext* context, GASObject* prototype);
	virtual ~GASAsBroadcaster();
	GASAsBroadcaster(GASEnvironment* environment);
	virtual int GetObjectType() const;

	GArray<GASBroadcasterListener> mListeners; // 0x30
};

// (RTTI: GASBitmapData)
class GASBitmapData : public GASObject
{
public:
	// 0x10A4B850: what the constructor with an environment does after the members (name guess)
	void InitWithEnvironment(GASEnvironment* environment);
	// 0x10A4BC20
	GASBitmapData(GASStringContext* context, GASObject* prototype);
	virtual ~GASBitmapData();
	GASBitmapData(GASEnvironment* environment);
	virtual int GetObjectType() const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);

	GPtr<GRefCountBaseImpl> mUnknown30; // 0x30
};

// (RTTI: GASRectangleObject)
class GASRectangleObject : public GASObject
{
public:
	// 0x10A4EE60
	GASRectangleObject(GASStringContext* context, GASObject* prototype);
	GASRectangleObject(GASEnvironment* environment);
	virtual int GetObjectType() const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);

};

// (RTTI: GASNumberObject)
class GASNumberObject : public GASObject
{
public:
	// 0x10A50BA0: what the constructor with an environment does after the members (name guess)
	void InitWithEnvironment(GASEnvironment* environment);
	// 0x10A50E60
	GASNumberObject(GASStringContext* context, GASObject* prototype);
	virtual ~GASNumberObject();
	GASNumberObject(GASEnvironment* environment);
	// 0x10A50F60
	GASNumberObject(GASEnvironment* environment, double value);
	virtual void SetValue(GASEnvironment* environment, const GASValue& value);
	virtual GASValue GetValue();
	virtual const char* GetTextValue(GASEnvironment* environment) const;
	virtual int GetObjectType() const;

	double mNumber;          // 0x30
	GString mUnknown38;      // 0x38
	int mUnknown3C;          // 0x3C
};

// (RTTI: GASStringObject)
class GASStringObject : public GASObject
{
public:
	// 0x10A53EC0
	GASStringObject(GASStringContext* context, GASObject* prototype);
	GASStringObject(GASEnvironment* environment);
	virtual void SetValue(GASEnvironment* environment, const GASValue& value);
	virtual GASValue GetValue();
	virtual const char* GetTextValue(GASEnvironment* environment) const;
	virtual int GetObjectType() const;
	virtual bool Object2C(GASStringContext* context, void* name, void* value);

	GASString mString;       // 0x30
};

// (RTTI: GASArrayObject)
class GASArrayObject : public GASObject
{
public:
	virtual ~GASArrayObject();
	GASArrayObject(GASEnvironment* environment);
	virtual const char* GetTextValue(GASEnvironment* environment) const;
	virtual int GetObjectType() const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object18(void* argument0, void* argument1);
	virtual bool Object20(void* argument0, void* argument1, void* argument2);
	virtual bool Object24(void* argument0, void* argument1, void* argument2);
	virtual bool Object2C(GASStringContext* context, void* name, void* value);

	// 0x10A54B20: the number of an element's name, negative for another name
	static int ParseIndex(const GASString& name);
	// 0x10A55AD0 / 0x10A55160
	void Resize(int size);
	void SetElement(int index, const GASValue& value);

	unsigned char unknown30[0x34 - 0x30];
	GASValue** mElements;       // 0x34
	unsigned int mElementCount; // 0x38
	unsigned char unknown3C[0x48 - 0x3C];
};

// (RTTI: GASBooleanObject)
class GASBooleanObject : public GASObject
{
public:
	// 0x10A58CA0: what the constructor with an environment does after the members (name guess)
	void InitWithEnvironment(GASEnvironment* environment);
	// 0x10A58D50
	GASBooleanObject(GASStringContext* context, GASObject* prototype);
	GASBooleanObject(GASEnvironment* environment);
	// 0x10A58E30
	GASBooleanObject(GASEnvironment* environment, bool value);
	virtual void SetValue(GASEnvironment* environment, const GASValue& value);
	virtual GASValue GetValue();
	virtual const char* GetTextValue(GASEnvironment* environment) const;
	virtual int GetObjectType() const;

	bool mValue;             // 0x30
};

// (RTTI: GASSoundObject)
class GASSoundObject : public GASObject
{
public:
	// 0x10A59980
	GASSoundObject(GASStringContext* context, GASObject* prototype);
	virtual ~GASSoundObject();
	GASSoundObject(GASEnvironment* environment);

	GString mUnknown30; // 0x30
	int mUnknown34;     // 0x34
};

// (RTTI: GASColorObject)
class GASColorObject : public GASObject
{
public:
	// 0x10A5AD70
	GASColorObject(GASStringContext* context, GASObject* prototype);
	GASColorObject(GASEnvironment* environment, void* prototype);
	virtual int GetObjectType() const;

	GWeakPtr<GASObject> mUnknown30; // 0x30
};

// (RTTI: GASMovieClipLoader)
class GASMovieClipLoader : public GASObject
{
public:
	// 0x10A5BC10: what the constructor with an environment does after the members (name guess)
	void InitWithEnvironment(GASEnvironment* environment);
	virtual ~GASMovieClipLoader();
	GASMovieClipLoader(GASEnvironment* environment);
	virtual int GetObjectType() const;
	// The loader's events, appended to the first vftable
	virtual void Loader18(GASEnvironment* environment, void* target);  // 0x10A5C660
	virtual void Loader1C(GASEnvironment* environment, void* target, int argument);  // 0x10A5CAE0
	virtual void Loader20(GASEnvironment* environment, void* target);  // 0x10A5C720
	virtual void Loader24(GASEnvironment* environment, void* target, int argument1, int argument2);  // 0x10A5CBB0
	virtual void Loader28(GASEnvironment* environment, void* target, int argument1, int argument2);  // 0x10A5D8B0

	GASStringHash<int> mUnknown30; // 0x30
};

// (RTTI: GASLoadVarsObject)
class GASLoadVarsObject : public GASObject
{
public:
	// 0x10A5EB10
	GASLoadVarsObject(GASStringContext* context, GASObject* prototype);
	GASLoadVarsObject(GASEnvironment* environment);
	virtual int GetObjectType() const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);

	double mUnknown30; // 0x30
	double mUnknown38; // 0x38
};

// (RTTI: GASStageObject)
class GASStageObject : public GASObject
{
public:
	// 0x10A60420
	GASStageObject(GASStringContext* context, GASObject* prototype);
	GASStageObject(GASEnvironment* environment);
	virtual int GetObjectType() const;

};

// (RTTI: GASSelection)
class GASSelection : public GASObject
{
public:
	// 0x10A610D0: what the constructor with an environment does after the members (name guess)
	void InitWithEnvironment(GASEnvironment* environment);
	// 0x10A61F10
	GASSelection(GASStringContext* context, GASObject* prototype);
	GASSelection(GASEnvironment* environment);

};

// (RTTI: GASMouse)
class GASMouse : public GASObject
{
public:
	// 0x10A62A90: what the constructor with an environment does after the members (name guess)
	void InitWithEnvironment(GASEnvironment* environment);
	// 0x10A63D50
	GASMouse(GASStringContext* context, GASObject* prototype);
	GASMouse(GASEnvironment* environment);

};

// (RTTI: GASDate)
class GASDate : public GASObject
{
public:
	// 0x10A66890: what the constructor with an environment does after the members (name guess)
	void InitWithEnvironment(GASEnvironment* environment);
	// 0x10A668E0
	GASDate(GASStringContext* context, GASObject* prototype);
	GASDate(GASEnvironment* environment);
	virtual const char* GetTextValue(GASEnvironment* environment) const;
	virtual int GetObjectType() const;

	unsigned char unknown30[0x60 - 0x30];
};

// (RTTI: GASTransformObject)
class GASTransformObject : public GASObject
{
public:
	// 0x10A68170
	GASTransformObject(GASStringContext* context, GASObject* prototype);
	virtual ~GASTransformObject();
	GASTransformObject(GASEnvironment* environment, void* prototype);
	virtual int GetObjectType() const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);

	GWeakPtr<GASObject> mUnknown30; // 0x30
	GPtr<GRefCountBaseImpl> mUnknown38; // 0x38
	GPtr<GRefCountBaseImpl> mUnknown3C; // 0x3C
	GPtr<GRefCountBaseImpl> mUnknown40; // 0x40
	GPtr<GRefCountBaseImpl> mUnknown44; // 0x44
};

// (RTTI: GASMatrixObject)
class GASMatrixObject : public GASObject
{
public:
	// 0x10A6A660
	GASMatrixObject(GASStringContext* context, GASObject* prototype);
	GASMatrixObject(GASEnvironment* environment);
	virtual int GetObjectType() const;

};

// A point of the script's numbers (name guessed)
struct GASPoint
{
	double x; // 0x00
	double y; // 0x08
};

// (RTTI: GASPointObject)
class GASPointObject : public GASObject
{
public:
	// 0x10A6BDE0
	GASPointObject(GASStringContext* context, GASObject* prototype);
	GASPointObject(GASEnvironment* environment);
	// 0x10A6B810: reads the x and y members
	void GetPoint(GASEnvironment* environment, GASPoint& point) const;
	virtual int GetObjectType() const;
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);

};

// (RTTI: GASColorTransformObject)
class GASColorTransformObject : public GASObject
{
public:
	// 0x10A6DD00
	GASColorTransformObject(GASStringContext* context, GASObject* prototype);
	GASColorTransformObject(GASEnvironment* environment);
	virtual int GetObjectType() const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);

	GCxform mColorTransform; // 0x30
};

// (RTTI: GASExternalInterface)
class GASExternalInterface : public GASObject
{
public:
	// 0x10A70740
	GASExternalInterface(GASStringContext* context, GASObject* prototype);
	GASExternalInterface(GASEnvironment* environment);
	virtual int GetObjectType() const;

};

// (RTTI: GASKeyAsObject)
class GASKeyAsObject : public GASObject
{
public:
	GASKeyAsObject(GASEnvironment* environment);
	virtual int GetObjectType() const;
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);

};

// (RTTI: GASGlobalObject)
class GASGlobalObject : public GASObject
{
public:
	GASGlobalObject(GASEnvironment* environment);
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);

};

// (RTTI: GASTextFieldCtorFunction)
class GASTextFieldCtorFunction : public GASCFunctionObject
{
public:
	// 0x109B90C0: the script's constructor, 0x109BAB80
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASTextFieldCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASMovieClipCtorFunction)
class GASMovieClipCtorFunction : public GASCFunctionObject
{
public:
	// 0x109F96D0: the script's constructor, 0x109CAEC0
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASMovieClipCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASButtonCtorFunction)
class GASButtonCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A042E0: the script's constructor, 0x10A04790
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASButtonCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASObjectCtorFunction)
class GASObjectCtorFunction : public GASCFunctionObject
{
public:
	GASObjectCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASTextFormatCtorFunction)
class GASTextFormatCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A48E90: the script's constructor, 0x10A49D20
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASTextFormatCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASAsBroadcasterCtorFunction)
class GASAsBroadcasterCtorFunction : public GASCFunctionObject
{
public:
	GASAsBroadcasterCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASBitmapDataCtorFunction)
class GASBitmapDataCtorFunction : public GASCFunctionObject
{
public:
	GASBitmapDataCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASRectangleCtorFunction)
class GASRectangleCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A4F500: the script's constructor, 0x10A4FC50
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASRectangleCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASNumberCtorFunction)
class GASNumberCtorFunction : public GASCFunctionObject
{
public:
	GASNumberCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASStringCtorFunction)
class GASStringCtorFunction : public GASCFunctionObject
{
public:
	GASStringCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASArrayCtorFunction)
class GASArrayCtorFunction : public GASCFunctionObject
{
public:
	GASArrayCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASBooleanCtorFunction)
class GASBooleanCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A58A30: the script's constructor, 0x10A58CF0
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASBooleanCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASSoundCtorFunction)
class GASSoundCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A59790: the script's constructor, 0x10A59920
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASSoundCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASColorCtorFunction)
class GASColorCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A5AEE0: the script's constructor, 0x10A5B560
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASColorCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASMovieClipLoaderCtorFunction)
class GASMovieClipLoaderCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A5B880: the script's constructor, 0x10A5BF80
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASMovieClipLoaderCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASLoadVarsLoaderCtorFunction)
class GASLoadVarsLoaderCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A5DED0: the script's constructor, 0x10A5E0F0
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASLoadVarsLoaderCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASStageCtorFunction)
class GASStageCtorFunction : public GASCFunctionObject
{
public:
	GASStageCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
	virtual bool Object28(void* argument0, void* argument1, void* argument2, void* argument3);
	virtual bool Object2C(GASStringContext* context, void* name, void* value);
};

// (RTTI: GASSelectionCtorFunction)
class GASSelectionCtorFunction : public GASCFunctionObject
{
public:
	GASSelectionCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
};

// (RTTI: GASMouseCtorFunction)
class GASMouseCtorFunction : public GASCFunctionObject
{
public:
	GASMouseCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
};

// (RTTI: GASDateCtorFunction)
class GASDateCtorFunction : public GASCFunctionObject
{
public:
	GASDateCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASTransformCtorFunction)
class GASTransformCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A683A0: the script's constructor, 0x10A68A40
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASTransformCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASMatrixCtorFunction)
class GASMatrixCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A6A840: the script's constructor, 0x10A6AFA0
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASMatrixCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASPointCtorFunction)
class GASPointCtorFunction : public GASCFunctionObject
{
public:
	GASPointCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASColorTransformCtorFunction)
class GASColorTransformCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A6D7E0: the script's constructor, 0x10A6D910
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASColorTransformCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// (RTTI: GASCapabilitiesCtorFunction)
class GASCapabilitiesCtorFunction : public GASCFunctionObject
{
public:
	GASCapabilitiesCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
	virtual bool Object28(void* argument0, void* argument1, void* argument2, void* argument3);
};

// (RTTI: GASExternalInterfaceCtorFunction)
class GASExternalInterfaceCtorFunction : public GASCFunctionObject
{
public:
	GASExternalInterfaceCtorFunction();
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
};

// (RTTI: GASFunctionCtorFunction)
class GASFunctionCtorFunction : public GASCFunctionObject
{
public:
	// 0x10A255F0: the script's constructor, 0x10A256A0
	static void __cdecl GlobalCtor(const GASFnCall& fn);
	GASFunctionCtorFunction(GASStringContext* context);
	virtual GASObject* CreateNewObject(GASEnvironment* environment) const;
};

// The object a class of the script hands to its instances
template<class T, class E>
class GASPrototype : public T
{
public:
	virtual ~GASPrototype()
	{
		if (mInterfaces)
		{
			delete mInterfaces;
		}
	}
	virtual bool Value0C(void* argument0, void* argument1);
	virtual bool Object10(E* environment, void* name, void* value)
	{
		return this->Object2C(&environment->mContext, name, value);
	}
	virtual bool Object2C(GASStringContext* context, void* name, void* value);
	virtual bool Object40()
	{
		return true;
	}
	virtual void Object44(int argument0, int argument1, int argument2);

	GASFunctionRef mConstructor;               // after the base
	GASFunctionRef mConstructorProp;
	GArray<GWeakPtr<GASObject> >* mInterfaces;
};

#endif
