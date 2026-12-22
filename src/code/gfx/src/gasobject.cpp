// The objects of the script of the Scaleform GFx library inside the engine DLL (see gasobject.h).
#include "code/gfx/gasobject.h"

#include <math.h>
#include <ctype.h>
#include <string.h>

static inline bool GetMemberByName(GASObject* object, GASStringContext* context, const GASString& name, GASValue* value)
{
	return object->Object2C(context, (void*)&name, value);
}

static inline void SetUnsetMember(GASObject* object, GASStringContext* context, const GASString& name, unsigned char flags = 0)
{
	GASValue value(GASValue::Unset);
	object->Object28(context, (void*)&name, (void*)&value, &flags);
}

// The templates of the classes' prototypes; the functions below are instantiated per class
template<class T, class E>
bool GASPrototype<T, E>::Value0C(void* argument0, void* argument1)
{
	if (this == argument1)
	{
		return true;
	}
	if (mInterfaces)
	{
		for (unsigned int i = 0, count = mInterfaces->mSize; i < count; ++i)
		{
			GASObject* object = mInterfaces->mData[i].Get();
			if (object)
			{
				object->AddRef();
				object->AddRef();
				object->Release();
				if (object->Object48(argument0, argument1, (void*)1))
				{
					object->Release();
					return true;
				}
				object->Release();
			}
		}
	}
	return false;
}

template<class T, class E>
bool GASPrototype<T, E>::Object2C(GASStringContext* context, void* name, void* value)
{
	const GASString& memberName = *(const GASString*)name;
	bool isConstructorProp = context->CompareBuiltin(context->mGlobal->mConstructorPropName, memberName);
	if (isConstructorProp || context->CompareBuiltin(context->mGlobal->mConstructorName, memberName))
	{
		GASMember member;
		GASValue found(GASValue::Unset);
		if (this->T::Object14(context, name, &member))
		{
			found = member.mValue;
		}
		if (found.mType != GASValue::Unset)
		{
			*(GASValue*)value = found;
		}
		else
		{
			GASFunctionRef constructor(mConstructor, 0);
			if (isConstructorProp)
			{
				constructor = mConstructorProp;
			}
			else
			{
				GASFunctionRef other(mConstructor, 0);
				constructor = other;
			}
			if (constructor.mFunction == 0)
			{
				GASObject* proto = (GASObject*)this->mUnknown04;
				if (proto)
				{
					GASObjectInterface* object = proto;
					return object->Object2C(context, name, value);
				}
			}
			((GASValue*)value)->SetAsFunction(constructor);
		}
		return true;
	}
	return this->T::Object2C(context, name, value);
}

template<class T, class E>
void GASPrototype<T, E>::Object44(int argument0, int argument1, int argument2)
{
	GASStringContext* context = (GASStringContext*)argument0;
	GASFunctionObject* constructor = (GASFunctionObject*)argument2;
	if (mInterfaces || constructor)
	{
		GASValue prototype;
		if (GetMemberByName(constructor, context, context->mGlobal->mPrototype, &prototype))
		{
			GASObject* object = prototype.ToObject(0);
			if (object)
			{
				object->AddRef();
			}
			mInterfaces->mData[argument1].Set(object);
			if (object)
			{
				object->Release();
			}
		}
	}
	else
	{
		mInterfaces = new GArray<GWeakPtr<GASObject> >(argument1);
	}
}

// FUNCTION: ENGINE 0x109BABA0
const char* GASObject::GetTextValue(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x109BABB0
bool GASObject::Value0C(void* argument0, void* argument1)
{
	return this == argument1;
}

// FUNCTION: ENGINE 0x109BABC0
GASObject* GASObject::Value14()
{
	return 0;
}

// FUNCTION: ENGINE 0x109BABD0
int GASObject::Value10()
{
	return 0;
}

// FUNCTION: ENGINE 0x109BABE0
int GASFunctionObject::GetObjectType() const
{
	return 23;
}

// FUNCTION: ENGINE 0x109BABF0
bool GASFunctionObject::IsAsFunction() const
{
	return false;
}

// FUNCTION: ENGINE 0x109BAC00
bool GASCFunctionObject::IsNull() const
{
	return mFunction == 0;
}

// FUNCTION: ENGINE 0x109BAC10
bool GASCFunctionObject::IsCFunction() const
{
	return true;
}

// FUNCTION: ENGINE 0x109BAC20
int GASCFunctionObject::GetRegisterCount() const
{
	return -1;
}

// FUNCTION: ENGINE 0x109C2B70
int GASObject::GetObjectType() const
{
	return 6;
}

// FUNCTION: ENGINE 0x109C2D70
int GASTextFieldObject::GetObjectType() const
{
	return 13;
}

// FUNCTION: ENGINE 0x109C2E90
GASObject* GASTextFieldObject::Value14()
{
	GASObject* object = mPrototypeObject.Get();
	if (object)
	{
		object->AddRef();
		object->AddRef();
		object->Release();
		object->Release();
	}
	return object;
}

// FUNCTION: ENGINE 0x109C3290
template bool GASPrototype<GASTextFieldObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x109C32B0
template bool GASPrototype<GASTextFieldObject, GASEnvironment>::Object40();

template GASPrototype<GASTextFieldObject, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x109C33B0
template bool GASPrototype<GASTextFieldObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x109C3610
template bool GASPrototype<GASTextFieldObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x109C3720
template void GASPrototype<GASTextFieldObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x109C3910
GASObject* GASTextFieldCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASTextFieldObject(environment);
}

// FUNCTION: ENGINE 0x109D9B00
bool GASSuperObject::Object3C()
{
	return true;
}

// FUNCTION: ENGINE 0x109D9B10
GASFunctionRef GASSuperObject::Object38(GASEnvironment* environment)
{
	return GASFunctionRef(mConstructor, 0);
}

// FUNCTION: ENGINE 0x109D9B40
bool GASSuperObject::Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3)
{
	return mSuperProto->Object0C(context, argument1, argument2, argument3);
}

// FUNCTION: ENGINE 0x109D9B50
bool GASSuperObject::Object28(void* argument0, void* argument1, void* argument2, void* argument3)
{
	return mSuperProto->Object28(argument0, argument1, argument2, argument3);
}

// FUNCTION: ENGINE 0x109D9B60
bool GASSuperObject::Object10(GASEnvironment* environment, void* name, void* value)
{
	return mSuperProto->Object10(environment, name, value);
}

// FUNCTION: ENGINE 0x109D9B70
bool GASSuperObject::Object2C(GASStringContext* context, void* name, void* value)
{
	return mSuperProto->Object2C(context, name, value);
}

// FUNCTION: ENGINE 0x109D9B80
bool GASSuperObject::Object14(void* argument0, void* argument1, void* argument2)
{
	return mSuperProto->Object14(argument0, argument1, argument2);
}

// FUNCTION: ENGINE 0x109D9B90
bool GASSuperObject::Object18(void* argument0, void* argument1)
{
	return mSuperProto->Object18(argument0, argument1);
}

// FUNCTION: ENGINE 0x109D9BA0
bool GASSuperObject::Object1C(void* argument0, void* argument1, void* argument2)
{
	return mSuperProto->Object1C(argument0, argument1, argument2);
}

// FUNCTION: ENGINE 0x109D9BC0
bool GASSuperObject::Object24(void* argument0, void* argument1, void* argument2)
{
	return mSuperProto->Object24(argument0, argument1, argument2);
}

// FUNCTION: ENGINE 0x109D9CC0
int GASMovieClipObject::GetObjectType() const
{
	return 11;
}

// FUNCTION: ENGINE 0x109D9DB0
GASObject* GASMovieClipObject::Value14()
{
	GASObject* object = mPrototypeObject.Get();
	if (object)
	{
		object->AddRef();
		object->AddRef();
		object->Release();
		object->Release();
	}
	return object;
}

// FUNCTION: ENGINE 0x109D9E80
GASObject* GASMovieClipCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASMovieClipObject(environment);
}

// FUNCTION: ENGINE 0x109D9F70
int GASKeyAsObject::GetObjectType() const
{
	return 22;
}

// FUNCTION: ENGINE 0x10A02280
template bool GASPrototype<GASMovieClipObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A022A0
template bool GASPrototype<GASMovieClipObject, GASEnvironment>::Object40();

template GASPrototype<GASMovieClipObject, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A022E0
template bool GASPrototype<GASMovieClipObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A024A0
template bool GASPrototype<GASMovieClipObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A02570
template void GASPrototype<GASMovieClipObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A05FF0
int GASButtonObject::GetObjectType() const
{
	return 12;
}

// FUNCTION: ENGINE 0x10A06010
GASObject* GASButtonObject::Value14()
{
	GASObject* object = mPrototypeObject.Get();
	if (object)
	{
		object->AddRef();
		object->AddRef();
		object->Release();
		object->Release();
	}
	return object;
}

// FUNCTION: ENGINE 0x10A061E0
GASObject* GASButtonCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASButtonObject(environment);
}

// FUNCTION: ENGINE 0x10A080E0
template bool GASPrototype<GASButtonObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A08100
template bool GASPrototype<GASButtonObject, GASEnvironment>::Object40();

template GASPrototype<GASButtonObject, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A08140
template bool GASPrototype<GASButtonObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A08300
template bool GASPrototype<GASButtonObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A083D0
template void GASPrototype<GASButtonObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A23650
void* GASCFunctionObject::GetEnvironment(const GASFnCall& fn, void* argument1) const
{
	return fn.mEnvironment;
}

// FUNCTION: ENGINE 0x10A23660
bool GASCFunctionObject::IsEqual(const GASFunctionObject& other) const
{
	return other.IsCFunction() && mFunction == ((const GASCFunctionObject&)other).mFunction;
}

// FUNCTION: ENGINE 0x10A23690
void GASFunctionRef::Init(GASFunctionObject* function, unsigned char flags)
{
	mFlags = flags;
	mFunction = function;
	if (!(mFlags & WeakFunction) && mFunction)
	{
		mFunction->AddRef();
	}
	mLocalFrame = 0;
}

// FUNCTION: ENGINE 0x10A236E0
GASFunctionRef::~GASFunctionRef()
{
	if (!(mFlags & WeakFunction) && mFunction)
	{
		mFunction->Release();
	}
	mFunction = 0;
	if (!(mFlags & WeakLocalFrame) && mLocalFrame)
	{
		mLocalFrame->Release();
	}
	mLocalFrame = 0;
}

// FUNCTION: ENGINE 0x10A23770
void GASFunctionRef::SetLocalFrame(GASLocalFrame* frame, bool weak)
{
	if (mLocalFrame && !(mFlags & WeakLocalFrame))
	{
		mLocalFrame->Release();
	}
	mLocalFrame = frame;
	if (weak)
	{
		mFlags |= WeakLocalFrame;
	}
	else
	{
		mFlags &= ~WeakLocalFrame;
	}
	if (frame && !(mFlags & WeakLocalFrame))
	{
		frame->AddRef();
	}
}

// FUNCTION: ENGINE 0x10A23800
bool GASFunctionRef::operator!=(const GASFunctionRef& other) const
{
	return mFunction != other.mFunction;
}

// FUNCTION: ENGINE 0x10A23B00
GASFunctionRef GASFunctionObject::Object30()
{
	return GASFunctionRef(this, 0);
}

// FUNCTION: ENGINE 0x10A23B40
void GASFunctionRef::Init(const GASFunctionRef& source, unsigned char flags)
{
	mFlags = flags;
	mFunction = source.mFunction;
	if (!(mFlags & WeakFunction) && mFunction)
	{
		mFunction->AddRef();
	}
	mLocalFrame = 0;
	if (source.mLocalFrame)
	{
		SetLocalFrame(source.mLocalFrame, (source.mFlags & WeakLocalFrame) != 0);
	}
}

// FUNCTION: ENGINE 0x10A23B90
void GASFunctionRef::operator=(const GASFunctionRef& source)
{
	if (this != &source)
	{
		GASFunctionObject* old = mFunction;
		if (!(mFlags & WeakFunction) && old && old != source.mFunction)
		{
			old->Release();
		}
		mFunction = source.mFunction;
		if (!(mFlags & WeakFunction) && mFunction && old != source.mFunction)
		{
			mFunction->AddRef();
		}
		if (source.mLocalFrame)
		{
			SetLocalFrame(source.mLocalFrame, (source.mFlags & WeakLocalFrame) != 0);
		}
		else
		{
			SetLocalFrame(0, false);
		}
	}
}

// FUNCTION: ENGINE 0x10A247D0
bool GASFunctionObject::IsCFunction() const
{
	return false;
}

// FUNCTION: ENGINE 0x10A247E0
GASObject* GASFunctionObject::CreateNewObject(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A24AF0
bool GASAsFunctionObject::IsNull() const
{
	return false;
}

// FUNCTION: ENGINE 0x10A24B00
bool GASAsFunctionObject::IsEqual(const GASFunctionObject& other) const
{
	return false;
}

// FUNCTION: ENGINE 0x10A24B10
bool GASAsFunctionObject::IsAsFunction() const
{
	return true;
}

// FUNCTION: ENGINE 0x10A24B20
GASObject* GASAsFunctionObject::CreateNewObject(GASEnvironment* environment) const
{
	return new GASObject(environment);
}

// FUNCTION: ENGINE 0x10A24B60
int GASAsFunctionObject::GetRegisterCount() const
{
	return mRegisterCount;
}

// FUNCTION: ENGINE 0x10A258D0
template bool GASPrototype<GASObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A258F0
template bool GASPrototype<GASObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A25910
template bool GASPrototype<GASObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A25A00
template bool GASPrototype<GASObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A25BC0
template void GASPrototype<GASObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A25D80
GASObject* GASFunctionCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASCFunctionObject(0);
}

// FUNCTION: ENGINE 0x10A34490
void GASObject::SetValue(GASEnvironment* environment, const GASValue& value)
{
}

// FUNCTION: ENGINE 0x10A344A0
GASValue GASObject::GetValue()
{
	return GASValue();
}

// FUNCTION: ENGINE 0x10A35070
bool GASObject::Object48(void* argument0, void* argument1, void* argument2)
{
	GASObject* object = this;
	while (object)
	{
		if (*(bool*)&argument2)
		{
			if (object->Value0C(argument0, argument1))
			{
				return true;
			}
		}
		else if (object == argument1)
		{
			return true;
		}
		object = (GASObject*)object->mUnknown04;
	}
	return false;
}

// FUNCTION: ENGINE 0x10A377A0
bool GASObject::Object1C(void* argument0, void* argument1, void* argument2)
{
	const GASString& name = *(const GASString*)argument1;
	GASMember member;
	if (Object14(argument0, argument1, &member))
	{
		member.mValue.mPropFlags = (unsigned char)(int)argument2;
		Members().Set(name, member);
		return true;
	}
	return false;
}

// FUNCTION: ENGINE 0x10A37C50
GASObject* GASObjectCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASObject(environment);
}

// FUNCTION: ENGINE 0x10A48970
int GASTextFormatObject::GetObjectType() const
{
	return 30;
}

// FUNCTION: ENGINE 0x10A49800
template bool GASPrototype<GASTextFormatObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A49820
template bool GASPrototype<GASTextFormatObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A49860
template bool GASPrototype<GASTextFormatObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A49A20
template bool GASPrototype<GASTextFormatObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A49B00
template void GASPrototype<GASTextFormatObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A49D80
GASObject* GASTextFormatCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASTextFormatObject(environment);
}

// FUNCTION: ENGINE 0x10A4ACE0
int GASAsBroadcaster::GetObjectType() const
{
	return 35;
}

// FUNCTION: ENGINE 0x10A4AEB0
template bool GASPrototype<GASAsBroadcaster, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A4AED0
template bool GASPrototype<GASAsBroadcaster, GASEnvironment>::Object40();

template GASPrototype<GASAsBroadcaster, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A4AF10
template bool GASPrototype<GASAsBroadcaster, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A4B0D0
template bool GASPrototype<GASAsBroadcaster, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A4B1A0
template void GASPrototype<GASAsBroadcaster, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A4B380
GASObject* GASAsBroadcasterCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASAsBroadcaster(environment);
}

// FUNCTION: ENGINE 0x10A4B610
bool GASBitmapData::Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3)
{
	const char* name = ((const GASString*)argument1)->mNode->mData;
	if (strcmp(name, "width") != 0 && strcmp(name, "height") != 0)
	{
		return GASObject::Object0C(context, argument1, argument2, argument3);
	}
	return true;
}

// FUNCTION: ENGINE 0x10A4BC60
int GASBitmapData::GetObjectType() const
{
	return 26;
}

// FUNCTION: ENGINE 0x10A4BE60
template bool GASPrototype<GASBitmapData, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A4BE80
template bool GASPrototype<GASBitmapData, GASEnvironment>::Object40();

template GASPrototype<GASBitmapData, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A4BEC0
template bool GASPrototype<GASBitmapData, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A4C080
template bool GASPrototype<GASBitmapData, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A4C150
template void GASPrototype<GASBitmapData, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A4CAA0
GASObject* GASBitmapDataCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A4EE90
int GASRectangleObject::GetObjectType() const
{
	return 17;
}

// FUNCTION: ENGINE 0x10A4F740
template bool GASPrototype<GASRectangleObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A4F760
template bool GASPrototype<GASRectangleObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A4F7A0
template bool GASPrototype<GASRectangleObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A4F960
template bool GASPrototype<GASRectangleObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A4FA30
template void GASPrototype<GASRectangleObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A4FCB0
GASObject* GASRectangleCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASRectangleObject(environment);
}

// FUNCTION: ENGINE 0x10A505F0
void GASNumberObject::SetValue(GASEnvironment* environment, const GASValue& value)
{
	mNumber = value.ToNumber(environment);
}

// FUNCTION: ENGINE 0x10A50610
GASValue GASNumberObject::GetValue()
{
	return GASValue(mNumber);
}

// FUNCTION: ENGINE 0x10A50EA0
int GASNumberObject::GetObjectType() const
{
	return 9;
}

// FUNCTION: ENGINE 0x10A510A0
template bool GASPrototype<GASNumberObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A510C0
template bool GASPrototype<GASNumberObject, GASEnvironment>::Object40();

template GASPrototype<GASNumberObject, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A51100
template bool GASPrototype<GASNumberObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A512C0
template bool GASPrototype<GASNumberObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A51390
template void GASPrototype<GASNumberObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A51570
GASObject* GASNumberCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASNumberObject(environment);
}

// FUNCTION: ENGINE 0x10A52820
const char* GASStringObject::GetTextValue(GASEnvironment* environment) const
{
	return mString.mNode->mData;
}

// FUNCTION: ENGINE 0x10A52830
bool GASStringObject::Object2C(GASStringContext* context, void* name, void* value)
{
	const GASString& memberName = *(const GASString*)name;
	GASValue* result = (GASValue*)value;
	GASStringContext& stringContext = *context;
	bool isLength = stringContext.CompareBuiltin(stringContext.mGlobal->mLengthName, memberName);
	if (isLength)
	{
		if (!GASObject::Object2C(context, name, value) || result->mType == GASValue::Unset)
		{
			result->SetInt(mString.GetLength());
		}
		return true;
	}
	return GASObject::Object2C(context, name, value) ? true : false;
}

// FUNCTION: ENGINE 0x10A528D0
void GASStringObject::SetValue(GASEnvironment* environment, const GASValue& value)
{
	GASString string = value.ToString(environment, -1);
	mString = string.mNode->mData;
}

// FUNCTION: ENGINE 0x10A53F00
int GASStringObject::GetObjectType() const
{
	return 8;
}

// FUNCTION: ENGINE 0x10A54000
GASObject* GASStringCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	GASStringObject* object = new GASStringObject(environment);
	SetUnsetMember(object, &environment->mContext, environment->mContext.mGlobal->mLengthName);
	return object;
}

// FUNCTION: ENGINE 0x10A54180
template bool GASPrototype<GASStringObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A541A0
template bool GASPrototype<GASStringObject, GASEnvironment>::Object40();

template GASPrototype<GASStringObject, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A541E0
template bool GASPrototype<GASStringObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A543A0
template bool GASPrototype<GASStringObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A54470
template void GASPrototype<GASStringObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A54B60
int GASArrayObject::GetObjectType() const
{
	return 7;
}

// FUNCTION: ENGINE 0x10A55360
bool GASArrayObject::Object2C(GASStringContext* context, void* name, void* value)
{
	const GASString& memberName = *(const GASString*)name;
	GASValue* result = (GASValue*)value;
	int index = ParseIndex(memberName);
	if (index >= 0)
	{
		if (index < (int)mElementCount && mElements[index])
		{
			*result = *mElements[index];
			return true;
		}
		result->SetUndefined();
		return true;
	}
	if (context->CompareBuiltin(context->mGlobal->mLengthName, memberName))
	{
		if (mElementCount > 0 || !Object24(context, name, 0))
		{
			result->SetInt(mElementCount);
			return true;
		}
	}
	return GASObject::Object2C(context, name, value);
}

// FUNCTION: ENGINE 0x10A55440
bool GASArrayObject::Object18(void* argument0, void* argument1)
{
	const GASString& name = *(const GASString*)argument1;
	if (name.mNode->mSize > 0 && isdigit(name.mNode->mData[0]))
	{
		int index = ParseIndex(name);
		if (index >= 0)
		{
			SetElement(index, GASValue());
			return true;
		}
		return false;
	}
	return GASObject::Object18(argument0, argument1);
}

// FUNCTION: ENGINE 0x10A555D0
bool GASArrayObject::Object24(void* argument0, void* argument1, void* argument2)
{
	int index = ParseIndex(*(const GASString*)argument1);
	if (index >= 0)
	{
		if (index < (int)mElementCount && mElements[index])
		{
			unsigned char type = mElements[index]->mType;
			if (type != GASValue::Undefined && type != 1)
			{
				return true;
			}
		}
		return false;
	}
	return GASObject::Object24(argument0, argument1, argument2);
}

// FUNCTION: ENGINE 0x10A55F30
bool GASArrayObject::Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3)
{
	// the first argument is the environment here
	GASEnvironment* environment = (GASEnvironment*)context;
	const GASString& name = *(const GASString*)argument1;
	const GASValue* value = (const GASValue*)argument2;
	GASStringContext& stringContext = environment->mContext;
	bool isLength = stringContext.CompareBuiltin(stringContext.mGlobal->mLengthName, name);
	if (isLength)
	{
		int size = (int)value->ToNumber(0);
		Resize(size < 0 ? 0 : size);
		return GASObject::Object0C(context, argument1, argument2, argument3);
	}
	int index = ParseIndex(name);
	if (index >= 0)
	{
		if (index >= (int)mElementCount)
		{
			Resize(index + 1);
		}
		if (!mElements[index])
		{
			mElements[index] = new GASValue;
		}
		*mElements[index] = *value;
		return true;
	}
	return GASObject::Object0C(context, argument1, argument2, argument3);
}

// FUNCTION: ENGINE 0x10A57EE0
template bool GASPrototype<GASArrayObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A57F00
template bool GASPrototype<GASArrayObject, GASEnvironment>::Object40();

template GASPrototype<GASArrayObject, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A57F40
template bool GASPrototype<GASArrayObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A58100
template bool GASPrototype<GASArrayObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A581D0
template void GASPrototype<GASArrayObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A585A0
GASObject* GASArrayCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASArrayObject(environment);
}

// FUNCTION: ENGINE 0x10A58790
const char* GASBooleanObject::GetTextValue(GASEnvironment* environment) const
{
	return mValue ? "true" : "false";
}

// FUNCTION: ENGINE 0x10A588D0
void GASBooleanObject::SetValue(GASEnvironment* environment, const GASValue& value)
{
	mValue = value.ToBool(environment);
}

// FUNCTION: ENGINE 0x10A588F0
GASValue GASBooleanObject::GetValue()
{
	return GASValue(mValue);
}

// FUNCTION: ENGINE 0x10A58D90
int GASBooleanObject::GetObjectType() const
{
	return 10;
}

// FUNCTION: ENGINE 0x10A58F60
template bool GASPrototype<GASBooleanObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A58F80
template bool GASPrototype<GASBooleanObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A58FC0
template bool GASPrototype<GASBooleanObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A59180
template bool GASPrototype<GASBooleanObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A59250
template void GASPrototype<GASBooleanObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A59470
GASObject* GASBooleanCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASBooleanObject(environment);
}

// FUNCTION: ENGINE 0x10A59AB0
GASObject* GASSoundCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASSoundObject(environment);
}

// FUNCTION: ENGINE 0x10A59BE0
template bool GASPrototype<GASSoundObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A59C00
template bool GASPrototype<GASSoundObject, GASEnvironment>::Object40();

template GASPrototype<GASSoundObject, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A59C40
template bool GASPrototype<GASSoundObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A59E00
template bool GASPrototype<GASSoundObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A59ED0
template void GASPrototype<GASSoundObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A5ADB0
int GASColorObject::GetObjectType() const
{
	return 21;
}

// FUNCTION: ENGINE 0x10A5B090
template bool GASPrototype<GASColorObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A5B0B0
template bool GASPrototype<GASColorObject, GASEnvironment>::Object40();

template GASPrototype<GASColorObject, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A5B0F0
template bool GASPrototype<GASColorObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A5B2B0
template bool GASPrototype<GASColorObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A5B380
template void GASPrototype<GASColorObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A5B5C0
GASObject* GASColorCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASColorObject(environment, 0);
}

// FUNCTION: ENGINE 0x10A5D1B0
int GASMovieClipLoader::GetObjectType() const
{
	return 25;
}

// FUNCTION: ENGINE 0x10A5D3B0
template bool GASPrototype<GASMovieClipLoader, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A5D3D0
template bool GASPrototype<GASMovieClipLoader, GASEnvironment>::Object40();

template GASPrototype<GASMovieClipLoader, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A5D410
template bool GASPrototype<GASMovieClipLoader, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A5D5D0
template bool GASPrototype<GASMovieClipLoader, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A5D6A0
template void GASPrototype<GASMovieClipLoader, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A5D880
GASObject* GASMovieClipLoaderCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASMovieClipLoader(environment);
}

// FUNCTION: ENGINE 0x10A5EB50
int GASLoadVarsObject::GetObjectType() const
{
	return 27;
}

// FUNCTION: ENGINE 0x10A5EE40
template bool GASPrototype<GASLoadVarsObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A5EE60
template bool GASPrototype<GASLoadVarsObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A5EEA0
template bool GASPrototype<GASLoadVarsObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A5F060
template bool GASPrototype<GASLoadVarsObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A5F130
template void GASPrototype<GASLoadVarsObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A5F350
GASObject* GASLoadVarsLoaderCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASLoadVarsObject(environment);
}

// FUNCTION: ENGINE 0x10A5FA30
GASObject* GASStageCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A60450
int GASStageObject::GetObjectType() const
{
	return 24;
}

// FUNCTION: ENGINE 0x10A60610
template bool GASPrototype<GASStageObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A60630
template bool GASPrototype<GASStageObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A60670
template bool GASPrototype<GASStageObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A60830
template bool GASPrototype<GASStageObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A60900
template void GASPrototype<GASStageObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A611D0
GASObject* GASSelectionCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A620C0
template bool GASPrototype<GASSelection, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A620E0
template bool GASPrototype<GASSelection, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A62120
template bool GASPrototype<GASSelection, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A622E0
template bool GASPrototype<GASSelection, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A623B0
template void GASPrototype<GASSelection, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A63790
GASObject* GASMouseCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A63F00
template bool GASPrototype<GASMouse, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A63F20
template bool GASPrototype<GASMouse, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A63F60
template bool GASPrototype<GASMouse, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A64120
template bool GASPrototype<GASMouse, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A641F0
template void GASPrototype<GASMouse, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A64600
const char* GASDate::GetTextValue(GASEnvironment* environment) const
{
	return "Date";
}

// FUNCTION: ENGINE 0x10A66910
int GASDate::GetObjectType() const
{
	return 34;
}

// FUNCTION: ENGINE 0x10A66DE0
template bool GASPrototype<GASDate, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A66E00
template bool GASPrototype<GASDate, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A66E40
template bool GASPrototype<GASDate, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A67000
template bool GASPrototype<GASDate, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A670D0
template void GASPrototype<GASDate, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A67440
GASObject* GASDateCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASDate(environment);
}

// FUNCTION: ENGINE 0x10A681C0
int GASTransformObject::GetObjectType() const
{
	return 20;
}

// FUNCTION: ENGINE 0x10A68570
template bool GASPrototype<GASTransformObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A68590
template bool GASPrototype<GASTransformObject, GASEnvironment>::Object40();

template GASPrototype<GASTransformObject, GASEnvironment>::~GASPrototype();

// FUNCTION: ENGINE 0x10A685D0
template bool GASPrototype<GASTransformObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A68790
template bool GASPrototype<GASTransformObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A68860
template void GASPrototype<GASTransformObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A68AA0
GASObject* GASTransformCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASTransformObject(environment, 0);
}

// FUNCTION: ENGINE 0x10A6A690
int GASMatrixObject::GetObjectType() const
{
	return 15;
}

// FUNCTION: ENGINE 0x10A6AA90
template bool GASPrototype<GASMatrixObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A6AAB0
template bool GASPrototype<GASMatrixObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A6AAF0
template bool GASPrototype<GASMatrixObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A6ACB0
template bool GASPrototype<GASMatrixObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A6AD80
template void GASPrototype<GASMatrixObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A6B000
GASObject* GASMatrixCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASMatrixObject(environment);
}

// FUNCTION: ENGINE 0x10A6BC80
bool GASPointObject::Object10(GASEnvironment* environment, void* name, void* value)
{
	if (((const GASString*)name)->mNode == environment->mContext.mGlobal->mLengthName.mNode)
	{
		GASPoint point;
		GetPoint(environment, point);
		*(GASValue*)value = GASValue(sqrt(point.y * point.y + point.x * point.x));
		return true;
	}
	return GASObject::Object10(environment, name, value);
}

// FUNCTION: ENGINE 0x10A6BE10
int GASPointObject::GetObjectType() const
{
	return 16;
}

// FUNCTION: ENGINE 0x10A6C730
template bool GASPrototype<GASPointObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A6C750
template bool GASPrototype<GASPointObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A6C790
template bool GASPrototype<GASPointObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A6C950
template bool GASPrototype<GASPointObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A6CA20
template void GASPrototype<GASPointObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A6CF10
GASObject* GASPointCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASPointObject(environment);
}

// FUNCTION: ENGINE 0x10A6DD40
int GASColorTransformObject::GetObjectType() const
{
	return 18;
}

// FUNCTION: ENGINE 0x10A6DF10
template bool GASPrototype<GASColorTransformObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A6DF30
template bool GASPrototype<GASColorTransformObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A6DF70
template bool GASPrototype<GASColorTransformObject, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A6E130
template bool GASPrototype<GASColorTransformObject, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A6E200
template void GASPrototype<GASColorTransformObject, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A6E420
GASObject* GASColorTransformCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASColorTransformObject(environment);
}

// FUNCTION: ENGINE 0x10A6F770
bool GASCapabilitiesCtorFunction::Object28(void* argument0, void* argument1, void* argument2, void* argument3)
{
	return false;
}

// FUNCTION: ENGINE 0x10A6F780
GASObject* GASCapabilitiesCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A703B0
bool GASExternalInterfaceCtorFunction::Object10(GASEnvironment* environment, void* name, void* value)
{
	if (environment->mContext.CompareConstString(*(const GASString*)name, "available"))
	{
		// the movie's handler of external calls
		void* handler = *(void**)((char*)environment->GetMovieRoot() + 0xD4);
		((GASValue*)value)->SetBool(handler != 0);
		return true;
	}
	return GASObject::Object10(environment, name, value);
}

// FUNCTION: ENGINE 0x10A70770
int GASExternalInterface::GetObjectType() const
{
	return 24;
}

// FUNCTION: ENGINE 0x10A70930
template bool GASPrototype<GASExternalInterface, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A70950
template bool GASPrototype<GASExternalInterface, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A70990
template bool GASPrototype<GASExternalInterface, GASEnvironment>::Object2C(GASStringContext* context, void* name, void* value);

// FUNCTION: ENGINE 0x10A70B50
template bool GASPrototype<GASExternalInterface, GASEnvironment>::Value0C(void* argument0, void* argument1);

// FUNCTION: ENGINE 0x10A70C20
template void GASPrototype<GASExternalInterface, GASEnvironment>::Object44(int argument0, int argument1, int argument2);

// FUNCTION: ENGINE 0x10A70E40
GASObject* GASExternalInterfaceCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASExternalInterface(environment);
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x109B7EE0
// FUNCTION: ENGINE 0x109B8200
// FUNCTION: ENGINE 0x109B8270
// FUNCTION: ENGINE 0x109C33A0
// FUNCTION: ENGINE 0x109C38B0
// FUNCTION: ENGINE 0x10A022D0
// FUNCTION: ENGINE 0x10A026D0
// FUNCTION: ENGINE 0x10A08130
// FUNCTION: ENGINE 0x10A08530
// FUNCTION: ENGINE 0x10A37420
// FUNCTION: ENGINE 0x10A4AF00
// FUNCTION: ENGINE 0x10A4B300
// FUNCTION: ENGINE 0x10A4BEB0
// FUNCTION: ENGINE 0x10A4C2B0
// FUNCTION: ENGINE 0x10A510F0
// FUNCTION: ENGINE 0x10A514F0
// FUNCTION: ENGINE 0x10A541D0
// FUNCTION: ENGINE 0x10A545D0
// FUNCTION: ENGINE 0x10A57F30
// FUNCTION: ENGINE 0x10A58330
// FUNCTION: ENGINE 0x10A59C30
// FUNCTION: ENGINE 0x10A5A030
// FUNCTION: ENGINE 0x10A5B0E0
// FUNCTION: ENGINE 0x10A5B4E0
// FUNCTION: ENGINE 0x10A5D400
// FUNCTION: ENGINE 0x10A5D800
// FUNCTION: ENGINE 0x10A685C0
// FUNCTION: ENGINE 0x10A689C0
