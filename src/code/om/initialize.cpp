// The start-up of the om library (0x10AA8CA0): the description of the plain values, the registry of the dynamic
// properties' factories and the enumerations of the library.
#include "code/core/hash.h"
#include "code/om/dictionary.h"
#include "code/om/dynamicobject.h"
#include "code/om/metaenum.h"
#include "code/om/metasimpletype.h"
#include "code/om/vector.h"

namespace om
{
	// The byte order and the platform of a file (RTTI: the enumerations om::Endian and om::Platform; the platform's values
	// are the engine's numbers)
	enum Endian
	{
		EndianBig,
		EndianLittle
	};
	enum Platform
	{
		PlatformWin32,
		PlatformXenon = 2,
		PlatformWin32Tools,
		PlatformPs3
	};

	// 0x10AAE330, 0x105C1F10, 0x105B51E0 (names guessed): the parts of the shut-down that nothing names yet
	void StopFileSystem();
	void StopContent();
	void StopRegistries();

	// 0x10AAE3A0: starts the file system of the content, with the core library when the flag is set (names guessed)
	void StartFileSystem(char startCore);
	// 0x105B51A0 / 0x105C2260: the library's own start-up before the descriptions are made, and after the enumerations
	void StartRegistries();
	void FinishStart();
	// 0x10AA2E30 / 0x10AA2FD0: the descriptions of the keys of the two other kinds of names
	void CreateCaseInsensitiveNameType(const ClassName& name);
	void CreateCaseSensitive32NameType(const ClassName& name);
	// 0x10AA3150 / 0x10AA31E0: the descriptions of the two enumerations
	void CreateEndianType(const ClassName& name);
	void CreatePlatformType(const ClassName& name);

	typedef Dictionary<ClassName, ClassName, Comparer<ClassName> > NameDictionary;
	typedef DynamicArray<String, unsigned short> StringList;
	typedef DynamicArray<float, unsigned short> FloatList;
	typedef DynamicArray<unsigned int, unsigned short> UIntList;

	// The descriptions of the plain values are made out of line
	template<> void MetaSimpleType<unsigned char>::Create(const ClassName& name);
	template<> void MetaSimpleType<unsigned short>::Create(const ClassName& name);
	template<> void MetaSimpleType<unsigned int>::Create(const ClassName& name);
	template<> void MetaSimpleType<unsigned __int64>::Create(const ClassName& name);
	template<> void MetaSimpleType<char>::Create(const ClassName& name);
	template<> void MetaSimpleType<short>::Create(const ClassName& name);
	template<> void MetaSimpleType<int>::Create(const ClassName& name);
	template<> void MetaSimpleType<__int64>::Create(const ClassName& name);
	template<> void MetaSimpleType<float>::Create(const ClassName& name);
	template<> void MetaSimpleType<bool>::Create(const ClassName& name);
	template<> void MetaSimpleType<String>::Create(const ClassName& name);
	template<> void MetaSimpleType<Vector>::Create(const ClassName& name);
	template<> void MetaSimpleType<ClassName>::Create(const ClassName& name);
	template<> void MetaSimpleType<NameDictionary>::Create(const ClassName& name);

	// The name key of a text that stays where it is (the engine builds the string in the expression that uses the key)
#define OM_BLOCK(Call, Text) \
	{ \
		String text(Text, false); \
		Call(ClassName(core::Hash64(text.GetText(), 0))); \
	}

	// Lets go of the description of an enumeration (the engine expands it)
	template<class E> inline void ReleaseEnumType()
	{
		MetaTypeBase* type = FindMetaType(typeid(E));
		if (ThreadSafeRefCount::Release(&type->count) == 0 && type != 0)
		{
			delete type;
		}
	}

	// FUNCTION: ENGINE 0x10AA6A60
	void Stop()
	{
		MetaSimpleType<unsigned char>::ReleaseType();
		MetaSimpleType<unsigned short>::ReleaseType();
		MetaSimpleType<unsigned int>::ReleaseType();
		MetaSimpleType<unsigned __int64>::ReleaseType();
		MetaSimpleType<char>::ReleaseType();
		MetaSimpleType<short>::ReleaseType();
		MetaSimpleType<int>::ReleaseType();
		MetaSimpleType<__int64>::ReleaseType();
		MetaSimpleType<float>::ReleaseType();
		MetaSimpleType<bool>::ReleaseType();
		MetaSimpleType<String>::ReleaseType();
		MetaSimpleType<Vector>::ReleaseType();
		MetaSimpleType<Name<CaseInsensitive64BitKey> >::ReleaseType();
		MetaSimpleType<ClassName>::ReleaseType();
		MetaSimpleType<Name<CaseSensitive32BitKey> >::ReleaseType();
		MetaSimpleType<NameDictionary>::ReleaseType();
		gPropertyFactories->Unregister<DynamicProperty<unsigned char> >();
		gPropertyFactories->Unregister<DynamicProperty<unsigned short> >();
		gPropertyFactories->Unregister<DynamicProperty<unsigned int> >();
		gPropertyFactories->Unregister<DynamicProperty<unsigned __int64> >();
		gPropertyFactories->Unregister<DynamicProperty<char> >();
		gPropertyFactories->Unregister<DynamicProperty<short> >();
		gPropertyFactories->Unregister<DynamicProperty<int> >();
		gPropertyFactories->Unregister<DynamicProperty<__int64> >();
		gPropertyFactories->Unregister<DynamicProperty<float> >();
		gPropertyFactories->Unregister<DynamicProperty<bool> >();
		gPropertyFactories->Unregister<DynamicProperty<String> >();
		gPropertyFactories->Unregister<DynamicProperty<Vector> >();
		gPropertyFactories->Unregister<DynamicProperty<FloatList> >();
		gPropertyFactories->Unregister<DynamicProperty<StringList> >();
		gPropertyFactories->Unregister<DynamicProperty<UIntList> >();
		PropertyFactories::Destroy();
		ReleaseEnumType<Endian>();
		ReleaseEnumType<Platform>();
		StopContent();
		StopRegistries();
		StopFileSystem();
	}

	// FUNCTION: ENGINE 0x10AA8CA0
	void Start(char startCore)
	{
		StartFileSystem(startCore);
		StartRegistries();
		OM_BLOCK(MetaSimpleType<unsigned char>::Create, "UInt8");
		OM_BLOCK(MetaSimpleType<unsigned short>::Create, "UInt16");
		OM_BLOCK(MetaSimpleType<unsigned int>::Create, "UInt32");
		OM_BLOCK(MetaSimpleType<unsigned __int64>::Create, "UInt64");
		OM_BLOCK(MetaSimpleType<char>::Create, "SInt8");
		OM_BLOCK(MetaSimpleType<short>::Create, "SInt16");
		OM_BLOCK(MetaSimpleType<int>::Create, "SInt32");
		OM_BLOCK(MetaSimpleType<__int64>::Create, "SInt64");
		OM_BLOCK(MetaSimpleType<float>::Create, "Float32");
		OM_BLOCK(MetaSimpleType<bool>::Create, "Bool");
		OM_BLOCK(MetaSimpleType<String>::Create, "String");
		OM_BLOCK(MetaSimpleType<Vector>::Create, "Vector");
		OM_BLOCK(CreateCaseInsensitiveNameType, "CaseInsensitive64BBitKey");
		OM_BLOCK(MetaSimpleType<ClassName>::Create, "CaseSensitive64BitKey");
		OM_BLOCK(CreateCaseSensitive32NameType, "CaseSensitive32BitKey");
		OM_BLOCK(MetaSimpleType<NameDictionary>::Create, "NameDictionary");
		PropertyFactories::Create();
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<unsigned char> >, "UInt8");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<unsigned short> >, "UInt16");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<unsigned int> >, "UInt32");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<unsigned __int64> >, "UInt64");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<char> >, "SInt8");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<short> >, "SInt16");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<int> >, "SInt32");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<__int64> >, "SInt64");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<float> >, "Float32");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<bool> >, "Bool");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<String> >, "String");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<Vector> >, "Vector");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<StringList> >, "String List");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<FloatList> >, "Float32 List");
		OM_BLOCK(gPropertyFactories->Register<DynamicProperty<UIntList> >, "UInt32 List");
		OM_BLOCK(CreateEndianType, "om::Endian");
		{
			String text("Endian_Big", true);
			ClassName valueName(core::Hash64(text.GetText(), 0));
			MetaEnumBase* type = static_cast<MetaEnumBase*>(FindMetaType(typeid(Endian)));
			type->AddValue(valueName, 0);
		}
		{
			String text("Endian_Little", true);
			ClassName valueName(core::Hash64(text.GetText(), 0));
			MetaEnumBase* type = static_cast<MetaEnumBase*>(FindMetaType(typeid(Endian)));
			type->AddValue(valueName, 1);
		}
		OM_BLOCK(CreatePlatformType, "om::Platform");
		{
			String text("Platform_Win32", true);
			ClassName valueName(core::Hash64(text.GetText(), 0));
			MetaEnumBase* type = static_cast<MetaEnumBase*>(FindMetaType(typeid(Platform)));
			type->AddValue(valueName, 0);
		}
		{
			String text("Platform_Xenon", true);
			ClassName valueName(core::Hash64(text.GetText(), 0));
			MetaEnumBase* type = static_cast<MetaEnumBase*>(FindMetaType(typeid(Platform)));
			type->AddValue(valueName, 2);
		}
		{
			String text("Platform_Win32Tools", true);
			ClassName valueName(core::Hash64(text.GetText(), 0));
			MetaEnumBase* type = static_cast<MetaEnumBase*>(FindMetaType(typeid(Platform)));
			type->AddValue(valueName, 3);
		}
		{
			String text("Platform_Ps3", true);
			ClassName valueName(core::Hash64(text.GetText(), 0));
			MetaEnumBase* type = static_cast<MetaEnumBase*>(FindMetaType(typeid(Platform)));
			type->AddValue(valueName, 4);
		}
		FinishStart();
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10AA2E90
// FUNCTION: ENGINE 0x10AA3030
// FUNCTION: ENGINE 0x10AA31B0
// FUNCTION: ENGINE 0x10AA3240
