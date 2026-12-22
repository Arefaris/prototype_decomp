// The script side of the characters of the Scaleform GFx library inside the engine DLL (see gfxascharacter.h).
#include "code/gfx/gasobject.h"

#include "code/gfx/gfxsprite.h"

#include <math.h>

// 0x10A0C160: whether a name may be that of a built in member
bool GASIsBuiltinMemberName(void* name, void* value);

// FUNCTION: ENGINE 0x109B8990
const char* GASObjectInterface::GetTextValue(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x109B89A0
bool GASObjectInterface::Object3C()
{
	return false;
}

// FUNCTION: ENGINE 0x109B89B0
bool GASObjectInterface::Object40()
{
	return false;
}

// FUNCTION: ENGINE 0x109B89C0
void GASObjectInterface::Object44(int argument0, int argument1, int argument2)
{
}

// FUNCTION: ENGINE 0x109B8BA0
bool GFxASCharacter::Unknown98() const
{
	return (mASFlags >> 15) != 0;
}

// FUNCTION: ENGINE 0x109B8BB0
int GFxASCharacter::Unknown10()
{
	return mUnknown7C;
}

// FUNCTION: ENGINE 0x109B8BC0
void GFxASCharacter::Unknown1C(int argument)
{
	mUnknown7C = argument;
	Unknown10A0B560();
}

// FUNCTION: ENGINE 0x109B8BD0
void GFxASCharacter::UnknownA4(bool visible)
{
	if (visible)
	{
		mASFlags |= 1;
	}
	else
	{
		mASFlags &= ~1;
	}
	Unknown10A0B560();
}

// FUNCTION: ENGINE 0x109B8C00
bool GFxASCharacter::Unknown0C()
{
	return mASFlags & 1;
}

// FUNCTION: ENGINE 0x109B8C10
bool GFxASCharacter::Unknown14()
{
	return (mASFlags >> 12) & 1;
}

// FUNCTION: ENGINE 0x109B8C20
bool GFxASCharacter::UnknownB4() const
{
	return true;
}

// FUNCTION: ENGINE 0x109B8C30
bool GFxASCharacter::UnknownB8() const
{
	return false;
}

// FUNCTION: ENGINE 0x109B8C40
void GFxASCharacter::UnknownBC(int argument0, int argument1, int argument2)
{
}

// FUNCTION: ENGINE 0x109B8C50
void GFxASCharacter::UnknownC4()
{
}

// FUNCTION: ENGINE 0x109B8C60
bool GFxASCharacter::UnknownC8(int argument0, int argument1)
{
	return true;
}

// FUNCTION: ENGINE 0x109B8C70
GRectF GFxASCharacter::UnknownCC() const
{
	float values[6];
	GMatrix2D& matrix = *(GMatrix2D*)values;
	matrix.SetIdentity();
	return GetBounds(matrix);
}

// FUNCTION: ENGINE 0x109B8CA0
int GFxASCharacter::UnknownD8() const
{
	return 0;
}

// FUNCTION: ENGINE 0x109B8CB0
int GFxASCharacter::UnknownD4() const
{
	return 0;
}

// FUNCTION: ENGINE 0x109B8CC0
bool GFxASCharacter::UnknownDC(const GFxEventId& event)
{
	return OnEvent(event);
}

// FUNCTION: ENGINE 0x109B8CD0
int GFxASCharacter::UnknownE0(int argument0, int argument1)
{
	return 0;
}

// FUNCTION: ENGINE 0x109B8CE0
void GFxASCharacter::SetCallback(void (__cdecl* function)(void* data), void* data)
{
	mCallback.mFunction = function;
	mCallback.mData = data;
}

// FUNCTION: ENGINE 0x109B8D00
void GFxASCharacter::CallCallback()
{
	if (mCallback.mFunction)
	{
		mCallback.mFunction(mCallback.mData);
	}
}

// FUNCTION: ENGINE 0x109B8D30
bool GFxASCharacter::Object10(GASEnvironment* environment, void* name, void* value)
{
	return false;
}

// FUNCTION: ENGINE 0x109B8D40
bool GFxASCharacter::Object28(void* argument0, void* argument1, void* argument2, void* argument3)
{
	return Object0C((GASStringContext*)Unknown5C(), argument1, argument2, argument3);
}

// FUNCTION: ENGINE 0x109B8D70
bool GFxASCharacter::Object2C(GASStringContext* context, void* name, void* value)
{
	return Object10((GASEnvironment*)Unknown5C(), name, value);
}

// FUNCTION: ENGINE 0x109B8D20
int GFxASCharacter::UnknownEC() const
{
	return 0;
}

// FUNCTION: ENGINE 0x109B8DA0
int GFxASCharacter::GetObjectType() const
{
	return 1;
}

// FUNCTION: ENGINE 0x109B8DB0
bool GFxASCharacter::UnknownF8(int argument0, int argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x109B8DC0
bool GFxASCharacter::UnknownFC(int argument0, int argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x109B8DD0
int GFxASCharacter::Unknown100() const
{
	return 0;
}

// FUNCTION: ENGINE 0x109B8DE0
bool GFxASCharacter::Unknown104(const char* label, unsigned int* frame, bool translateNumbers)
{
	return false;
}

// FUNCTION: ENGINE 0x109B8DF0
void GFxASCharacter::Unknown108(int argument)
{
}

// FUNCTION: ENGINE 0x109B8E00
void GFxASCharacter::Unknown10C(int argument)
{
}

// FUNCTION: ENGINE 0x109B8E10
bool GFxASCharacter::Unknown110(int argument)
{
	return false;
}

// FUNCTION: ENGINE 0x109B8E20
int GFxASCharacter::Unknown120() const
{
	return 0;
}

// FUNCTION: ENGINE 0x109B8E30
void GFxASCharacter::Unknown9C(unsigned char argument)
{
	mUnknown8E = argument;
}

// FUNCTION: ENGINE 0x109B8E40
unsigned char GFxASCharacter::UnknownA0() const
{
	return mUnknown8E;
}

// FUNCTION: ENGINE 0x109BA6A0
GASFunctionRef GASObjectInterface::Object38(GASEnvironment* environment)
{
	GASStringContext* context = (GASStringContext*)environment;
	GASValue value;
	const GASString* name = &context->mGlobal->mConstructorPropName;
	if (Object2C(context, (void*)name, &value))
	{
		return value.ToFunction(0);
	}
	return GASFunctionRef(0, 0);
}

// FUNCTION: ENGINE 0x10A0B8E0
void GFxASCharacter::Unknown04()
{
	if (fabsf(mUnknown40) < 0.001f && fabsf(mUnknown44) < 1.0f)
	{
		mASFlags |= 2;
	}
	else
	{
		mASFlags &= ~2;
	}
}

// FUNCTION: ENGINE 0x10A0C370
bool GFxASCharacter::Object1C(void* argument0, void* argument1, void* argument2)
{
	GASObject* object = (GASObject*)UnknownD8();
	if (object)
	{
		object->AddRef();
		bool result = object->Object1C(argument0, argument1, argument2);
		object->Release();
		return result;
	}
	return false;
}

// FUNCTION: ENGINE 0x10A0C3D0
bool GFxASCharacter::Object14(void* argument0, void* argument1, void* argument2)
{
	GASObject* object = (GASObject*)UnknownD8();
	if (object)
	{
		object->AddRef();
		bool result = object->Object14(argument0, argument1, argument2);
		object->Release();
		return result;
	}
	return false;
}

// FUNCTION: ENGINE 0x10A0C430
void GFxASCharacter::Object34(void* argument0, void* argument1)
{
	GASObject* object = (GASObject*)UnknownD8();
	if (object)
	{
		object->AddRef();
		object->Object34(argument0, argument1);
		GASObject* proto = (GASObject*)argument1;
		if (proto)
		{
			proto->AddRef();
		}
		if (mProto)
		{
			mProto->Release();
		}
		mProto = proto;
		object->Release();
	}
}

// FUNCTION: ENGINE 0x10A0C4A0
bool GFxASCharacter::Object48(void* argument0, void* argument1, void* argument2)
{
	GASObject* object = (GASObject*)UnknownD4();
	if (object)
	{
		object->AddRef();
		bool result = object->Object48(argument0, argument1, argument2);
		object->Release();
		return result;
	}
	return false;
}

// FUNCTION: ENGINE 0x10A0C500
bool GFxASCharacter::Object4C(void* argument0, void* argument1, void* argument2, void* argument3)
{
	GASObject* object = (GASObject*)UnknownD8();
	if (object)
	{
		object->AddRef();
		bool result = object->Object4C(argument0, argument1, argument2, argument3);
		object->Release();
		return result;
	}
	return false;
}

// FUNCTION: ENGINE 0x10A0C560
bool GFxASCharacter::Object50(void* argument0, void* argument1)
{
	GASObject* object = (GASObject*)UnknownD8();
	if (object)
	{
		object->AddRef();
		bool result = object->Object50(argument0, argument1);
		object->Release();
		return result;
	}
	return false;
}

// FUNCTION: ENGINE 0x10A0CD30
void GFxASCharacter::Unknown74()
{
	GFxCharacter::Unknown74();
	GFxMovieRoot* root = GetMovieRoot();
	if (root && root->Unknown9C5820(this))
	{
		root->mUnknownAC8 = 0;
		if (root->mUnknownAC4)
		{
			root->mUnknownAC4->Release();
		}
		root->mUnknownAC4 = 0;
	}
}

// FUNCTION: ENGINE 0x10A10130
bool GFxASCharacter::Object24(void* argument0, void* argument1, void* argument2)
{
	if (GASIsBuiltinMemberName(argument1, 0))
	{
		int index = FindBuiltinMember(argument1);
		if (index != -1 && index <= 0x1F && (UnknownEC() & (1 << index)))
		{
			return true;
		}
	}
	GASObject* object = (GASObject*)UnknownD8();
	if (object)
	{
		object->AddRef();
		bool result = object->Object24(argument0, argument1, argument2);
		object->Release();
		return result;
	}
	return false;
}

// FUNCTION: ENGINE 0x10A343E0
GFxASCharacter* GASObjectInterface::ToSprite()
{
	return GetObjectType() == 2 ? static_cast<GFxASCharacter*>(this) : 0;
}

// FUNCTION: ENGINE 0x10A34440
GFxSprite* GASObjectInterface::ToGFxSprite()
{
	return GetObjectType() == 2 ? static_cast<GFxSprite*>(this) : 0;
}

// FUNCTION: ENGINE 0x10A34460
GASFunctionRef GASObjectInterface::Object30()
{
	return GASFunctionRef(0, 0);
}

// FUNCTION: ENGINE 0x10A34FD0
int GASObjectInterface::GetObjectType() const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A34FE0
bool GASObjectInterface::Object48(void* argument0, void* argument1, void* argument2)
{
	return false;
}

// FUNCTION: ENGINE 0x10A34FF0
bool GASObjectInterface::Object4C(void* argument0, void* argument1, void* argument2, void* argument3)
{
	return false;
}

// FUNCTION: ENGINE 0x10A35000
bool GASObjectInterface::Object50(void* argument0, void* argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x10A0BBE0
bool GFxASCharacter::UnknownB0() const
{
	if (mASFlags & 0x180)
	{
		return (mASFlags & 0x180) == 0x180;
	}
	GFxASCharacter* top = (GFxASCharacter*)Unknown54();
	if (top != this)
	{
		return top->UnknownB0();
	}
	return true;
}

// FUNCTION: ENGINE 0x10A0C150
void* GFxASCharacter::UnknownA8() const
{
	return GetMovieRoot()->mLog.Get();
}

// FUNCTION: ENGINE 0x10A0ED20
void* GFxASCharacter::Unknown08()
{
	GFxImportData* data = Unknown10A0E880();
	if (data)
	{
		return &data->mUnknown08;
	}
	return GFxCharacter::Unknown08();
}
