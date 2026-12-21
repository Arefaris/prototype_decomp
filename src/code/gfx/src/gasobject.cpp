// The objects of the script of the Scaleform GFx library inside the engine DLL (see gasobject.h).
#include "code/gfx/gasobject.h"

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
int GASObject::Value14()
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

// FUNCTION: ENGINE 0x109C3290
template bool GASPrototype<GASTextFieldObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x109C32B0
template bool GASPrototype<GASTextFieldObject, GASEnvironment>::Object40();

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

// FUNCTION: ENGINE 0x10A05FF0
int GASButtonObject::GetObjectType() const
{
	return 12;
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

// FUNCTION: ENGINE 0x10A23B00
GASFunctionRef GASFunctionObject::Object30()
{
	return GASFunctionRef(this, 0);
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

// FUNCTION: ENGINE 0x10A34490
void GASObject::SetValue(GASEnvironment* environment, const GASValue& value)
{
}

// FUNCTION: ENGINE 0x10A344A0
GASValue GASObject::GetValue()
{
	return GASValue();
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

// FUNCTION: ENGINE 0x10A4B380
GASObject* GASAsBroadcasterCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASAsBroadcaster(environment);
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

// FUNCTION: ENGINE 0x10A51570
GASObject* GASNumberCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASNumberObject(environment);
}

// FUNCTION: ENGINE 0x10A52820
const char* GASStringObject::GetTextValue(GASEnvironment* environment) const
{
	return mString->mData;
}

// FUNCTION: ENGINE 0x10A53F00
int GASStringObject::GetObjectType() const
{
	return 8;
}

// FUNCTION: ENGINE 0x10A54180
template bool GASPrototype<GASStringObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A541A0
template bool GASPrototype<GASStringObject, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A54B60
int GASArrayObject::GetObjectType() const
{
	return 7;
}

// FUNCTION: ENGINE 0x10A57EE0
template bool GASPrototype<GASArrayObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A57F00
template bool GASPrototype<GASArrayObject, GASEnvironment>::Object40();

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

// FUNCTION: ENGINE 0x10A5ADB0
int GASColorObject::GetObjectType() const
{
	return 21;
}

// FUNCTION: ENGINE 0x10A5B090
template bool GASPrototype<GASColorObject, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A5B0B0
template bool GASPrototype<GASColorObject, GASEnvironment>::Object40();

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

// FUNCTION: ENGINE 0x10A611D0
GASObject* GASSelectionCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A620C0
template bool GASPrototype<GASSelection, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A620E0
template bool GASPrototype<GASSelection, GASEnvironment>::Object40();

// FUNCTION: ENGINE 0x10A63790
GASObject* GASMouseCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A63F00
template bool GASPrototype<GASMouse, GASEnvironment>::Object10(GASEnvironment* environment, void* name, void* value);

// FUNCTION: ENGINE 0x10A63F20
template bool GASPrototype<GASMouse, GASEnvironment>::Object40();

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

// FUNCTION: ENGINE 0x10A6B000
GASObject* GASMatrixCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASMatrixObject(environment);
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

// FUNCTION: ENGINE 0x10A6E420
GASObject* GASColorTransformCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASColorTransformObject(environment);
}

// FUNCTION: ENGINE 0x10A6F780
GASObject* GASCapabilitiesCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return 0;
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

// FUNCTION: ENGINE 0x10A70E40
GASObject* GASExternalInterfaceCtorFunction::CreateNewObject(GASEnvironment* environment) const
{
	return new GASExternalInterface(environment);
}
