// The reflection of the audio renderer drivers (0x10AA9B40 - 0x10AC0000): the template instances of the om library for
// the drivers' properties and enumerations.
#include "code/audio/drivers.h"
#include "code/om/delegate.h"
#include "code/om/invoke.h"
#include "code/om/metaclass.h"
#include "code/om/metaenum.h"
#include "code/om/metamethod.h"
#include "code/om/metaproperty.h"
#include <intrin.h>

#pragma warning(disable: 4661)

namespace om
{
	using namespace audio;

	// FUNCTION: ENGINE 0x10AB6500
	template MetaEnum<audio::AudioFileType>::MetaEnum(Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10AB6520
	template type_info const* MetaEnum<audio::AudioFileType>::GetType();
	// FUNCTION: ENGINE 0x10AB6530
	template MetaEnum<audio::AudioFileType>::~MetaEnum();
	// FUNCTION: ENGINE 0x10AB6540
	template bool MetaEnum<audio::AudioFileType>::WriteBinary(BinaryStream*, void const*);
	// FUNCTION: ENGINE 0x10AB6560
	template void MetaEnum<audio::AudioFileType>::operator delete(void*);
	// FUNCTION: ENGINE 0x10AB65A0
	template MetaClass<audio::AudioFile>::MetaClass(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10AB65D0
	template type_info const* MetaClass<audio::AudioFile>::GetType();
	// FUNCTION: ENGINE 0x10AB6610
	template void MetaClass<audio::AudioFile>::operator delete(void*);
	// FUNCTION: ENGINE 0x10AB6640
	template char const* EntityType<audio::AudioFile>::AllocationTag();
	// FUNCTION: ENGINE 0x10AB6650
	template char const* MetaEnum<audio::AudioFileType>::AllocationTag();
	// FUNCTION: ENGINE 0x10AB6670
	template char const* MetaClass<audio::AudioFile>::AllocationTag();
	// FUNCTION: ENGINE 0x10AB66D0
	template bool MetaEnum<audio::AudioFileType>::ReadBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AB66F0
	template int MetaEnum<audio::AudioFileType>::Slot5();
	// FUNCTION: ENGINE 0x10AB6700
	template void MetaEnum<audio::AudioFileType>::Slot6(void*);
	// FUNCTION: ENGINE 0x10AB6740
	template void* EntityType<audio::AudioFile>::operator new(size_t);
	// FUNCTION: ENGINE 0x10AB6760
	template void* MetaEnum<audio::AudioFileType>::operator new(size_t);
	// FUNCTION: ENGINE 0x10AB6780
	template int MetaClass<audio::AudioFile>::Slot5();
	// FUNCTION: ENGINE 0x10AB6790
	template void MetaClass<audio::AudioFile>::Slot6(void*);
	// FUNCTION: ENGINE 0x10AB67A0
	template void* MetaClass<audio::AudioFile>::operator new(size_t);
	// FUNCTION: ENGINE 0x10AB6BA0
	template void MetaEnum<audio::AudioFileType>::WriteText(TextValue*, void const*);
	// FUNCTION: ENGINE 0x10AB6BB0
	template void MetaClass<audio::AudioFile>::Create(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10AB6CA0
	template bool MetaEnum<audio::AudioFileType>::ReadText(TextValue const*, void*);
	// FUNCTION: ENGINE 0x10AB6D10
	template EntityType<audio::AudioFile>::EntityType(char const*, unsigned int, unsigned int, int);
	// FUNCTION: ENGINE 0x10AB6DB0
	template void EntityType<audio::AudioFile>::operator delete(void*);
	// FUNCTION: ENGINE 0x10AB6DF0
	template MetaTypeBase* EntityType<audio::AudioFile>::GetMetaType();
	// FUNCTION: ENGINE 0x10AB6E10
	template void EntityType<audio::AudioFile>::CreateEntity(Entity**, Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10AB6E60
	template void EntityType<audio::AudioFile>::CreateUnregisteredEntity(Entity**, Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10AB6EC0
	template void EntityType<audio::AudioFile>::CreateUnregisteredEntity2(Entity**, Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10AB6F70
	template EntityType<audio::AudioFile>::~EntityType();
	// FUNCTION: ENGINE 0x10AB70E0
	template void EntityType<audio::AudioFile>::Register(char const*, int);
	// FUNCTION: ENGINE 0x10AB79C0
	template MetaClass<audio::MmeRendererDriver>::MetaClass(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10AB79F0
	template type_info const* MetaClass<audio::MmeRendererDriver>::GetType();
	// FUNCTION: ENGINE 0x10AB7A30
	template void MetaClass<audio::MmeRendererDriver>::operator delete(void*);
	// FUNCTION: ENGINE 0x10AB7A50
	template char const* MetaProperty<audio::WAVEFORMAT>::AllocationTag();
	// FUNCTION: ENGINE 0x10AB7AB0
	template char const* MetaClass<audio::MmeRendererDriver>::AllocationTag();
	// FUNCTION: ENGINE 0x10AB7AC0
	template MetaProperty<audio::WAVEFORMAT>::MetaProperty(MetaTypeBase*, MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1Base<void,audio::WAVEFORMAT>*, MetaMethod0Base<audio::WAVEFORMAT>*, unsigned int);
	// FUNCTION: ENGINE 0x10AB7B00
	template type_info const* MetaProperty<audio::WAVEFORMAT>::GetValueType();
	// FUNCTION: ENGINE 0x10AB7B30
	template MetaProperty<audio::WAVEFORMAT>::~MetaProperty();
	// FUNCTION: ENGINE 0x10AB7B40
	template MetaMethod1Base<void,audio::WAVEFORMAT>::MetaMethod1Base(MetaClassBase*, Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10AB7C00
	template char const* MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::AllocationTag();
	// FUNCTION: ENGINE 0x10AB7C10
	template char const* MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::AllocationTag();
	// FUNCTION: ENGINE 0x10AB7C50
	template char const* DelegateMetaProperty<audio::WAVEFORMAT>::AllocationTag();
	// FUNCTION: ENGINE 0x10AB8210
	template int MetaClass<audio::MmeRendererDriver>::Slot5();
	// FUNCTION: ENGINE 0x10AB8220
	template void MetaClass<audio::MmeRendererDriver>::Slot6(void*);
	// FUNCTION: ENGINE 0x10AB8230
	template void* MetaClass<audio::MmeRendererDriver>::operator new(size_t);
	// FUNCTION: ENGINE 0x10AB82A0
	template void* MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::operator new(size_t);
	// FUNCTION: ENGINE 0x10AB82C0
	template MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::MetaMethod1(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10AB82F0
	template void MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::Call(void*, audio::WAVEFORMAT);
	// FUNCTION: ENGINE 0x10AB8310
	template MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::~MetaMethod1();
	// FUNCTION: ENGINE 0x10AB8320
	template void MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::operator delete(void*);
	// FUNCTION: ENGINE 0x10AB8340
	template void* MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::operator new(size_t);
	// FUNCTION: ENGINE 0x10AB8360
	template MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::MetaMethod0Const(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10AB8390
	template audio::WAVEFORMAT MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::Call(void*);
	// FUNCTION: ENGINE 0x10AB83A0
	template MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x10AB83B0
	template void MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::operator delete(void*);
	// FUNCTION: ENGINE 0x10AB8480
	template MetaMethod1Base<void,audio::WAVEFORMAT>* MetaProperty<audio::WAVEFORMAT>::GetSetter();
	// FUNCTION: ENGINE 0x10AB8490
	template MetaMethod0Base<audio::WAVEFORMAT>* MetaProperty<audio::WAVEFORMAT>::GetGetter();
	// FUNCTION: ENGINE 0x10AB84C0
	template void* DelegateMetaProperty<audio::WAVEFORMAT>::operator new(size_t);
	// FUNCTION: ENGINE 0x10AB8510
	template DelegateProperty<audio::WAVEFORMAT>::DelegateProperty();
	// FUNCTION: ENGINE 0x10AB8520
	template MetaTypeBase* DelegateProperty<audio::WAVEFORMAT>::GetMetaType();
	// FUNCTION: ENGINE 0x10AB8530
	template DelegateProperty<audio::WAVEFORMAT>::~DelegateProperty();
	// FUNCTION: ENGINE 0x10AB8710
	template void MetaClass<audio::MmeRendererDriver>::Create(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10AB87D0
	template MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>* MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10AB8810
	template MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>* MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10AB8900
	template DelegateMetaProperty<audio::WAVEFORMAT>::DelegateMetaProperty(void*, MetaProperty<audio::WAVEFORMAT>*);
	// FUNCTION: ENGINE 0x10AB8930
	template void DelegateMetaProperty<audio::WAVEFORMAT>::SetObject(void*);
	// FUNCTION: ENGINE 0x10AB8940
	template void DelegateMetaProperty<audio::WAVEFORMAT>::operator delete(void*);
	// FUNCTION: ENGINE 0x10AB8960
	template DelegateMetaProperty<audio::WAVEFORMAT>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x10AB8970
	template audio::WAVEFORMAT DelegateMetaProperty<audio::WAVEFORMAT>::Get();
	// FUNCTION: ENGINE 0x10AB8990
	template void DelegateMetaProperty<audio::WAVEFORMAT>::Set(audio::WAVEFORMAT);
	// FUNCTION: ENGINE 0x10AB8D60
	template bool MetaProperty<audio::WAVEFORMAT>::SetText(TextValue const*, void*);
	// FUNCTION: ENGINE 0x10AB8DF0
	template void MetaProperty<audio::WAVEFORMAT>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x10AB8E80
	template bool MetaProperty<audio::WAVEFORMAT>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AB8EE0
	template bool MetaProperty<audio::WAVEFORMAT>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AB8F30
	template DelegatePropertyBase* MetaProperty<audio::WAVEFORMAT>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x10AB8FC0
	template void MetaMethod0Const<audio::MmeRendererDriver,audio::MmeRendererDriver,audio::WAVEFORMAT>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10AB9080
	template void MetaMethod1<audio::MmeRendererDriver,audio::MmeRendererDriver,void,audio::WAVEFORMAT>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10ABAA00
	template MetaClass<audio::WdmKsRendererDriver>::MetaClass(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10ABAA30
	template type_info const* MetaClass<audio::WdmKsRendererDriver>::GetType();
	// FUNCTION: ENGINE 0x10ABAA70
	template void MetaClass<audio::WdmKsRendererDriver>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABABA0
	template char const* MetaClass<audio::WdmKsRendererDriver>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABAC20
	template char const* MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABAC30
	template char const* MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABB480
	template int MetaClass<audio::WdmKsRendererDriver>::Slot5();
	// FUNCTION: ENGINE 0x10ABB490
	template void MetaClass<audio::WdmKsRendererDriver>::Slot6(void*);
	// FUNCTION: ENGINE 0x10ABB4A0
	template void* MetaClass<audio::WdmKsRendererDriver>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABB610
	template void* MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABB630
	template MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::MetaMethod1(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10ABB660
	template void MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::Call(void*, audio::WAVEFORMAT);
	// FUNCTION: ENGINE 0x10ABB680
	template MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::~MetaMethod1();
	// FUNCTION: ENGINE 0x10ABB690
	template void MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABB6B0
	template void* MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABB6D0
	template MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::MetaMethod0Const(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10ABB700
	template audio::WAVEFORMAT MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::Call(void*);
	// FUNCTION: ENGINE 0x10ABB710
	template MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x10ABB720
	template void MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABBCB0
	template void MetaClass<audio::WdmKsRendererDriver>::Create(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10ABBDF0
	template MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>* MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10ABBE30
	template MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>* MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10ABC440
	template void MetaMethod0Const<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,audio::WAVEFORMAT>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10ABC790
	template void MetaMethod1<audio::WdmKsRendererDriver,audio::WdmKsRendererDriver,void,audio::WAVEFORMAT>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10ABD190
	template MetaClass<audio::DirectSoundRendererDriverImpl>::MetaClass(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10ABD1C0
	template type_info const* MetaClass<audio::DirectSoundRendererDriverImpl>::GetType();
	// FUNCTION: ENGINE 0x10ABD1D0
	template MetaEnum<audio::BufferLocation>::MetaEnum(Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10ABD1F0
	template type_info const* MetaEnum<audio::BufferLocation>::GetType();
	// FUNCTION: ENGINE 0x10ABD200
	template MetaEnum<audio::BufferLocation>::~MetaEnum();
	// FUNCTION: ENGINE 0x10ABD210
	template bool MetaEnum<audio::BufferLocation>::WriteBinary(BinaryStream*, void const*);
	// FUNCTION: ENGINE 0x10ABD230
	template void MetaEnum<audio::BufferLocation>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABD250
	template MetaEnum<audio::MixType>::MetaEnum(Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10ABD270
	template type_info const* MetaEnum<audio::MixType>::GetType();
	// FUNCTION: ENGINE 0x10ABD280
	template MetaEnum<audio::MixType>::~MetaEnum();
	// FUNCTION: ENGINE 0x10ABD290
	template bool MetaEnum<audio::MixType>::WriteBinary(BinaryStream*, void const*);
	// FUNCTION: ENGINE 0x10ABD2B0
	template void MetaEnum<audio::MixType>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABD2D0
	template MetaEnum<audio::Focus>::MetaEnum(Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10ABD2F0
	template type_info const* MetaEnum<audio::Focus>::GetType();
	// FUNCTION: ENGINE 0x10ABD300
	template MetaEnum<audio::Focus>::~MetaEnum();
	// FUNCTION: ENGINE 0x10ABD310
	template bool MetaEnum<audio::Focus>::WriteBinary(BinaryStream*, void const*);
	// FUNCTION: ENGINE 0x10ABD330
	template void MetaEnum<audio::Focus>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABD440
	template void MetaClass<audio::DirectSoundRendererDriverImpl>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABD4F0
	template char const* MetaClass<audio::DirectSoundRendererDriverImpl>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD500
	template char const* MetaEnum<audio::BufferLocation>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD510
	template char const* MetaEnum<audio::MixType>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD520
	template char const* MetaEnum<audio::Focus>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD530
	template MetaProperty<audio::BufferLocation>::MetaProperty(MetaTypeBase*, MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1Base<void,audio::BufferLocation>*, MetaMethod0Base<audio::BufferLocation>*, unsigned int);
	// FUNCTION: ENGINE 0x10ABD570
	template type_info const* MetaProperty<audio::BufferLocation>::GetValueType();
	// FUNCTION: ENGINE 0x10ABD580
	template MetaProperty<audio::MixType>::MetaProperty(MetaTypeBase*, MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1Base<void,audio::MixType>*, MetaMethod0Base<audio::MixType>*, unsigned int);
	// FUNCTION: ENGINE 0x10ABD5C0
	template type_info const* MetaProperty<audio::MixType>::GetValueType();
	// FUNCTION: ENGINE 0x10ABD5D0
	template MetaProperty<audio::Focus>::MetaProperty(MetaTypeBase*, MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1Base<void,audio::Focus>*, MetaMethod0Base<audio::Focus>*, unsigned int);
	// FUNCTION: ENGINE 0x10ABD610
	template type_info const* MetaProperty<audio::Focus>::GetValueType();
	// FUNCTION: ENGINE 0x10ABD6B0
	template MetaMethod1Base<void,audio::BufferLocation>::MetaMethod1Base(MetaClassBase*, Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10ABD750
	template MetaMethod0Base<audio::MixType>::MetaMethod0Base(MetaClassBase*, Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10ABD790
	template MetaMethod0Base<audio::Focus>::MetaMethod0Base(MetaClassBase*, Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10ABD8D0
	template char const* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD8E0
	template char const* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD8F0
	template char const* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD900
	template char const* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD910
	template char const* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD920
	template char const* MetaProperty<audio::BufferLocation>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD930
	template char const* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD940
	template char const* MetaProperty<audio::MixType>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD950
	template char const* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD960
	template char const* MetaProperty<audio::Focus>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD970
	template char const* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD9E0
	template char const* DelegateMetaProperty<audio::BufferLocation>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABD9F0
	template char const* DelegateMetaProperty<audio::MixType>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABDA00
	template char const* DelegateMetaProperty<audio::Focus>::AllocationTag();
	// FUNCTION: ENGINE 0x10ABDEE0
	template int MetaClass<audio::DirectSoundRendererDriverImpl>::Slot5();
	// FUNCTION: ENGINE 0x10ABDEF0
	template void MetaClass<audio::DirectSoundRendererDriverImpl>::Slot6(void*);
	// FUNCTION: ENGINE 0x10ABDF10
	template bool MetaEnum<audio::BufferLocation>::ReadBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10ABDF30
	template int MetaEnum<audio::BufferLocation>::Slot5();
	// FUNCTION: ENGINE 0x10ABDF40
	template void MetaEnum<audio::BufferLocation>::Slot6(void*);
	// FUNCTION: ENGINE 0x10ABDF60
	template bool MetaEnum<audio::MixType>::ReadBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10ABDF80
	template int MetaEnum<audio::MixType>::Slot5();
	// FUNCTION: ENGINE 0x10ABDF90
	template void MetaEnum<audio::MixType>::Slot6(void*);
	// FUNCTION: ENGINE 0x10ABDFB0
	template bool MetaEnum<audio::Focus>::ReadBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10ABDFD0
	template int MetaEnum<audio::Focus>::Slot5();
	// FUNCTION: ENGINE 0x10ABDFE0
	template void MetaEnum<audio::Focus>::Slot6(void*);
	// FUNCTION: ENGINE 0x10ABE080
	template void* MetaClass<audio::DirectSoundRendererDriverImpl>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE0A0
	template void* MetaEnum<audio::BufferLocation>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE0C0
	template void* MetaEnum<audio::MixType>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE0E0
	template void* MetaEnum<audio::Focus>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE150
	template void* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE170
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::MetaMethod1(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::Function);
	// FUNCTION: ENGINE 0x10ABE1A0
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::Call(void*, audio::BufferLocation);
	// FUNCTION: ENGINE 0x10ABE1C0
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::~MetaMethod1();
	// FUNCTION: ENGINE 0x10ABE1D0
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABE1F0
	template void* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE210
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::MetaMethod1(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::Function);
	// FUNCTION: ENGINE 0x10ABE240
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::Call(void*, audio::MixType);
	// FUNCTION: ENGINE 0x10ABE260
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::~MetaMethod1();
	// FUNCTION: ENGINE 0x10ABE270
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABE290
	template void* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE2B0
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::MetaMethod1(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::Function);
	// FUNCTION: ENGINE 0x10ABE2E0
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::Call(void*, audio::Focus);
	// FUNCTION: ENGINE 0x10ABE300
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::~MetaMethod1();
	// FUNCTION: ENGINE 0x10ABE310
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABE330
	template void* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE350
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::MetaMethod1(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10ABE380
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::Call(void*, audio::WAVEFORMAT);
	// FUNCTION: ENGINE 0x10ABE3A0
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::~MetaMethod1();
	// FUNCTION: ENGINE 0x10ABE3B0
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABE3D0
	template void* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE3F0
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::MetaMethod0Const(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::Function);
	// FUNCTION: ENGINE 0x10ABE420
	template audio::BufferLocation MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::Call(void*);
	// FUNCTION: ENGINE 0x10ABE440
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x10ABE450
	template void MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABE470
	template void* MetaProperty<audio::BufferLocation>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE490
	template void* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE4B0
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::MetaMethod0Const(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::Function);
	// FUNCTION: ENGINE 0x10ABE4E0
	template audio::MixType MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::Call(void*);
	// FUNCTION: ENGINE 0x10ABE500
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x10ABE510
	template void MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABE530
	template void* MetaProperty<audio::MixType>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE550
	template void* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE570
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::MetaMethod0Const(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::Function);
	// FUNCTION: ENGINE 0x10ABE5A0
	template audio::Focus MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::Call(void*);
	// FUNCTION: ENGINE 0x10ABE5C0
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x10ABE5D0
	template void MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABE5F0
	template void* MetaProperty<audio::Focus>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE610
	template void* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE630
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::MetaMethod0Const(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10ABE660
	template audio::WAVEFORMAT MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::Call(void*);
	// FUNCTION: ENGINE 0x10ABE680
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x10ABE690
	template void MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABE980
	template void* DelegateMetaProperty<audio::BufferLocation>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE9A0
	template void* DelegateMetaProperty<audio::MixType>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABE9C0
	template void* DelegateMetaProperty<audio::Focus>::operator new(size_t);
	// FUNCTION: ENGINE 0x10ABEA70
	template DelegateProperty<audio::BufferLocation>::DelegateProperty();
	// FUNCTION: ENGINE 0x10ABEA80
	template MetaTypeBase* DelegateProperty<audio::BufferLocation>::GetMetaType();
	// FUNCTION: ENGINE 0x10ABEAA0
	template DelegateProperty<audio::MixType>::DelegateProperty();
	// FUNCTION: ENGINE 0x10ABEAB0
	template MetaTypeBase* DelegateProperty<audio::MixType>::GetMetaType();
	// FUNCTION: ENGINE 0x10ABEAD0
	template DelegateProperty<audio::Focus>::DelegateProperty();
	// FUNCTION: ENGINE 0x10ABEAE0
	template MetaTypeBase* DelegateProperty<audio::Focus>::GetMetaType();
	// FUNCTION: ENGINE 0x10ABF730
	template void MetaClass<audio::DirectSoundRendererDriverImpl>::Create(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10ABF880
	template void MetaEnum<audio::BufferLocation>::WriteText(TextValue*, void const*);
	// FUNCTION: ENGINE 0x10ABF920
	template void MetaEnum<audio::MixType>::WriteText(TextValue*, void const*);
	// FUNCTION: ENGINE 0x10ABF9C0
	template void MetaEnum<audio::Focus>::WriteText(TextValue*, void const*);
	// FUNCTION: ENGINE 0x10ABF9D0
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::Function);
	// FUNCTION: ENGINE 0x10ABFA20
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::Function);
	// FUNCTION: ENGINE 0x10ABFA70
	template void MetaProperty<audio::BufferLocation>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1Base<void,audio::BufferLocation>*, MetaMethod0Base<audio::BufferLocation>*, unsigned int);
	// FUNCTION: ENGINE 0x10ABFAC0
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::Function);
	// FUNCTION: ENGINE 0x10ABFB10
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::Function);
	// FUNCTION: ENGINE 0x10ABFB60
	template void MetaProperty<audio::MixType>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1Base<void,audio::MixType>*, MetaMethod0Base<audio::MixType>*, unsigned int);
	// FUNCTION: ENGINE 0x10ABFBB0
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::Function);
	// FUNCTION: ENGINE 0x10ABFC00
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::Function);
	// FUNCTION: ENGINE 0x10ABFC50
	template void MetaProperty<audio::Focus>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1Base<void,audio::Focus>*, MetaMethod0Base<audio::Focus>*, unsigned int);
	// FUNCTION: ENGINE 0x10ABFCA0
	template MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>* MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10ABFCF0
	template MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>* MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::Create(MetaClassBase*, Name<CaseSensitive64BitKey> const&, MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::Function);
	// FUNCTION: ENGINE 0x10ABFEB0
	template DelegateMetaProperty<audio::BufferLocation>::DelegateMetaProperty(void*, MetaProperty<audio::BufferLocation>*);
	// FUNCTION: ENGINE 0x10ABFEE0
	template void DelegateMetaProperty<audio::BufferLocation>::SetObject(void*);
	// FUNCTION: ENGINE 0x10ABFEF0
	template void DelegateMetaProperty<audio::BufferLocation>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABFF10
	template DelegateMetaProperty<audio::BufferLocation>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x10ABFF20
	template audio::BufferLocation DelegateMetaProperty<audio::BufferLocation>::Get();
	// FUNCTION: ENGINE 0x10ABFF40
	template void DelegateMetaProperty<audio::BufferLocation>::Set(audio::BufferLocation);
	// FUNCTION: ENGINE 0x10ABFF60
	template DelegateMetaProperty<audio::MixType>::DelegateMetaProperty(void*, MetaProperty<audio::MixType>*);
	// FUNCTION: ENGINE 0x10ABFF90
	template void DelegateMetaProperty<audio::MixType>::SetObject(void*);
	// FUNCTION: ENGINE 0x10ABFFA0
	template void DelegateMetaProperty<audio::MixType>::operator delete(void*);
	// FUNCTION: ENGINE 0x10ABFFC0
	template DelegateMetaProperty<audio::MixType>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x10ABFFD0
	template audio::MixType DelegateMetaProperty<audio::MixType>::Get();
	// FUNCTION: ENGINE 0x10ABFFF0
	template void DelegateMetaProperty<audio::MixType>::Set(audio::MixType);
	// FUNCTION: ENGINE 0x10AC0010
	template DelegateMetaProperty<audio::Focus>::DelegateMetaProperty(void*, MetaProperty<audio::Focus>*);
	// FUNCTION: ENGINE 0x10AC0040
	template void DelegateMetaProperty<audio::Focus>::SetObject(void*);
	// FUNCTION: ENGINE 0x10AC0050
	template void DelegateMetaProperty<audio::Focus>::operator delete(void*);
	// FUNCTION: ENGINE 0x10AC0070
	template DelegateMetaProperty<audio::Focus>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x10AC0080
	template audio::Focus DelegateMetaProperty<audio::Focus>::Get();
	// FUNCTION: ENGINE 0x10AC00A0
	template void DelegateMetaProperty<audio::Focus>::Set(audio::Focus);
	// FUNCTION: ENGINE 0x10AC0640
	template bool MetaEnum<audio::BufferLocation>::ReadText(TextValue const*, void*);
	// FUNCTION: ENGINE 0x10AC06B0
	template bool MetaEnum<audio::MixType>::ReadText(TextValue const*, void*);
	// FUNCTION: ENGINE 0x10AC0720
	template bool MetaEnum<audio::Focus>::ReadText(TextValue const*, void*);
	// FUNCTION: ENGINE 0x10AC08B0
	template bool MetaProperty<audio::BufferLocation>::SetText(TextValue const*, void*);
	// FUNCTION: ENGINE 0x10AC0940
	template void MetaProperty<audio::BufferLocation>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x10AC09D0
	template bool MetaProperty<audio::BufferLocation>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AC0A30
	template bool MetaProperty<audio::BufferLocation>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AC0A80
	template DelegatePropertyBase* MetaProperty<audio::BufferLocation>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x10AC0AD0
	template bool MetaProperty<audio::MixType>::SetText(TextValue const*, void*);
	// FUNCTION: ENGINE 0x10AC0B60
	template void MetaProperty<audio::MixType>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x10AC0BF0
	template bool MetaProperty<audio::MixType>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AC0C50
	template bool MetaProperty<audio::MixType>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AC0CA0
	template DelegatePropertyBase* MetaProperty<audio::MixType>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x10AC0CF0
	template bool MetaProperty<audio::Focus>::SetText(TextValue const*, void*);
	// FUNCTION: ENGINE 0x10AC0D80
	template void MetaProperty<audio::Focus>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x10AC0E10
	template bool MetaProperty<audio::Focus>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AC0E70
	template bool MetaProperty<audio::Focus>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AC0EC0
	template DelegatePropertyBase* MetaProperty<audio::Focus>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x10AC1900
	template audio::BufferLocation ArgumentReader<audio::BufferLocation>::Read(BinaryStream*, GarbageList*);
	// FUNCTION: ENGINE 0x10AC1940
	template audio::MixType ArgumentReader<audio::MixType>::Read(BinaryStream*, GarbageList*);
	// FUNCTION: ENGINE 0x10AC1980
	template audio::Focus ArgumentReader<audio::Focus>::Read(BinaryStream*, GarbageList*);
	// FUNCTION: ENGINE 0x10AC19C0
	template void MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::BufferLocation>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10AC1A80
	template void MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::MixType>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10AC1B40
	template void MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::Focus>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10AC1C00
	template void MetaMethod0Const<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,audio::WAVEFORMAT>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10AC1CC0
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::BufferLocation>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10AC1DB0
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::MixType>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10AC1EA0
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::Focus>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x10AC1F90
	template void MetaMethod1<audio::DirectSoundRendererDriverImpl,audio::DirectSoundRendererDriverImpl,void,audio::WAVEFORMAT>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);

	// FUNCTION: ENGINE 0x10AB6580
	int Unknown10AB6580()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10AB6590
	void Unknown10AB6590()
	{
	}

	// FUNCTION: ENGINE 0x10AB65E0
	int Unknown10AB65E0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10AB65F0
	void Unknown10AB65F0()
	{
	}

	// FUNCTION: ENGINE 0x10AB7A00
	int Unknown10AB7A00()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10AB7A10
	void Unknown10AB7A10()
	{
	}

	// FUNCTION: ENGINE 0x10ABAA40
	int Unknown10ABAA40()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10ABAA50
	void Unknown10ABAA50()
	{
	}

	// FUNCTION: ENGINE 0x10ABD3B0
	int Unknown10ABD3B0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10ABD3C0
	void Unknown10ABD3C0()
	{
	}

	// FUNCTION: ENGINE 0x10ABD3D0
	int Unknown10ABD3D0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10ABD3E0
	void Unknown10ABD3E0()
	{
	}

	// FUNCTION: ENGINE 0x10ABD3F0
	int Unknown10ABD3F0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10ABD400
	void Unknown10ABD400()
	{
	}

	// FUNCTION: ENGINE 0x10ABD410
	int Unknown10ABD410()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10ABD420
	void Unknown10ABD420()
	{
	}

	// FUNCTION: ENGINE 0x10AB6DD0
	MetaTypeBase* Unknown10AB6DD0()
	{
		MetaTypeBase*& cache = MetaTypeCache<AudioFile>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(AudioFile));
		}
		return cache;
	}

	// FUNCTION: ENGINE 0x10AB81F0
	MetaTypeBase* Unknown10AB81F0()
	{
		MetaTypeBase*& cache = MetaTypeCache<MmeRendererDriver>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(MmeRendererDriver));
		}
		return cache;
	}

	// FUNCTION: ENGINE 0x10AB84A0
	MetaTypeBase* Unknown10AB84A0()
	{
		MetaTypeBase*& cache = MetaTypeCache<WAVEFORMAT>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(WAVEFORMAT));
		}
		return cache;
	}

	// FUNCTION: ENGINE 0x10AB89E0
	bool Unknown10AB89E0(const TextValue* text, WAVEFORMAT* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<WAVEFORMAT>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(WAVEFORMAT));
		}
		return cache->ReadText(text, value);
	}

	// FUNCTION: ENGINE 0x10AB8A10
	void Unknown10AB8A10(TextValue* text, const WAVEFORMAT* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<WAVEFORMAT>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(WAVEFORMAT));
		}
		cache->WriteText(text, value);
	}

	// FUNCTION: ENGINE 0x10AB8D00
	bool Unknown10AB8D00(BinaryStream* stream, WAVEFORMAT* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<WAVEFORMAT>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(WAVEFORMAT));
		}
		return cache->ReadBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x10AB8D30
	bool Unknown10AB8D30(BinaryStream* stream, WAVEFORMAT value)
	{
		MetaTypeBase*& cache = MetaTypeCache<WAVEFORMAT>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(WAVEFORMAT));
		}
		return cache->WriteBinary(stream, &value);
	}

	// FUNCTION: ENGINE 0x10AB6AF0
	void Unknown10AB6AF0()
	{
		EntityTypeBase* type = FindEntityType(typeid(AudioFile));
		if (type != 0)
		{
			delete type;
		}
	}

	// FUNCTION: ENGINE 0x10AB6B70
	void Unknown10AB6B70()
	{
		MetaTypeBase* type = FindMetaType(typeid(AudioFileType));
		if (ThreadSafeRefCount::Release(&type->count) == 0 && type != 0)
		{
			delete type;
		}
	}

	// FUNCTION: ENGINE 0x10ABAA90
	const char* Unknown10ABAA90()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10ABAC40
	void* Unknown10ABAC40()
	{
		return om::Allocate(Unknown10ABAA90(), 0x16C, 4);
	}

	// FUNCTION: ENGINE 0x10AB7C20
	const char* Unknown10AB7C20()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AB83D0
	void* Unknown10AB83D0()
	{
		return om::Allocate(Unknown10AB7C20(), 0x38, 8);
	}

	// FUNCTION: ENGINE 0x10ABAAA0
	template Name<CaseSensitive64BitKey>::Name();

	// FUNCTION: ENGINE 0x10ABAAE0
	template Name<CaseInsensitive64BitKey>::Name();

	// FUNCTION: ENGINE 0x10ABAB20
	bool Unknown10ABAB20(const unsigned int* first, const unsigned int* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABAB30
	bool Unknown10ABAB30(const unsigned int* first, const unsigned int* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABAB40
	bool Unknown10ABAB40(const unsigned int* first, const unsigned int* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABAB80
	bool Unknown10ABAB80(const unsigned int* first, const unsigned int* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABAC10
	bool Unknown10ABAC10(const unsigned int* first, const unsigned int* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABABB0
	void* Unknown10ABABB0(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) + 0x164;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x10ABABD0
	void* Unknown10ABABD0(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) - 0x164;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x10ABBD70
	int Unknown10ABBD70(int* refCount)
	{
		return ThreadSafeRefCount::AddRef(&refCount[1]);
	}

	// FUNCTION: ENGINE 0x10ABBDB0
	int Unknown10ABBDB0(int* refCount)
	{
		return ThreadSafeRefCount::AddRef(&refCount[1]);
	}

	// FUNCTION: ENGINE 0x10ABAAD0
	const char* Unknown10ABAAD0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10ABAC60
	void* Unknown10ABAC60()
	{
		return om::Allocate(Unknown10ABAAD0(), 0x3C, 4);
	}

	// FUNCTION: ENGINE 0x10ABAB10
	const char* Unknown10ABAB10()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10ABAC90
	void* Unknown10ABAC90()
	{
		return om::Allocate(Unknown10ABAB10(), 0x30, 4);
	}

	// FUNCTION: ENGINE 0x10ABB460
	MetaTypeBase* Unknown10ABB460()
	{
		MetaTypeBase*& cache = MetaTypeCache<WdmKsRendererDriver>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(WdmKsRendererDriver));
		}
		return cache;
	}

	// FUNCTION: ENGINE 0x10ABDEC0
	MetaTypeBase* Unknown10ABDEC0()
	{
		MetaTypeBase*& cache = MetaTypeCache<DirectSoundRendererDriverImpl>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(DirectSoundRendererDriverImpl));
		}
		return cache;
	}

	// FUNCTION: ENGINE 0x10ABE920
	MetaTypeBase* Unknown10ABE920()
	{
		MetaTypeBase*& cache = MetaTypeCache<BufferLocation>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(BufferLocation));
		}
		return cache;
	}

	// FUNCTION: ENGINE 0x10ABE940
	MetaTypeBase* Unknown10ABE940()
	{
		MetaTypeBase*& cache = MetaTypeCache<MixType>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(MixType));
		}
		return cache;
	}

	// FUNCTION: ENGINE 0x10ABE960
	MetaTypeBase* Unknown10ABE960()
	{
		MetaTypeBase*& cache = MetaTypeCache<Focus>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(Focus));
		}
		return cache;
	}

	struct Unknown10ABB4F0Node
	{
		Unknown10ABB4F0Node* next;  // 0
		Unknown10ABB4F0Node* prev;  // 4
	};

	struct Unknown10ABB4F0
	{
		void Append164(void* value);
		void Append34(void* value);
		void* Get164(void* value);
		void* Get34(void* value);

		Unknown10ABB4F0Node* first;  // 0
		Unknown10ABB4F0Node* last;  // 4
	};

	// FUNCTION: ENGINE 0x10ABB4F0
	void Unknown10ABB4F0::Append164(void* value)
	{
		Unknown10ABB4F0Node* node = value != 0 ? reinterpret_cast<Unknown10ABB4F0Node*>(static_cast<char*>(value) + 0x164) : 0;
		if (first == 0)
		{
			first = node;
			node->prev = 0;
			last = node;
			node->next = 0;
		}
		else
		{
			last->next = node;
			node->prev = last;
			last = node;
			node->next = 0;
		}
	}

	// FUNCTION: ENGINE 0x10ABB580
	void Unknown10ABB4F0::Append34(void* value)
	{
		Unknown10ABB4F0Node* node = value != 0 ? reinterpret_cast<Unknown10ABB4F0Node*>(static_cast<char*>(value) + 0x34) : 0;
		if (first == 0)
		{
			first = node;
			node->prev = 0;
			last = node;
			node->next = 0;
		}
		else
		{
			last->next = node;
			node->prev = last;
			last = node;
			node->next = 0;
		}
	}

	// FUNCTION: ENGINE 0x10ABB550
	void* Unknown10ABB4F0::Get164(void* value)
	{
		Unknown10ABB4F0Node* node = value != 0 ? reinterpret_cast<Unknown10ABB4F0Node*>(static_cast<char*>(value) + 0x164) : 0;
		Unknown10ABB4F0Node* next = node->next;
		if (next != 0)
		{
			return reinterpret_cast<char*>(next) - 0x164;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x10ABB5D0
	void* Unknown10ABB4F0::Get34(void* value)
	{
		Unknown10ABB4F0Node* node = value != 0 ? reinterpret_cast<Unknown10ABB4F0Node*>(static_cast<char*>(value) + 0x34) : 0;
		Unknown10ABB4F0Node* next = node->next;
		if (next != 0)
		{
			return reinterpret_cast<char*>(next) - 0x34;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x10ABB5F0
	bool Unknown10ABB5F0(const unsigned int* first, const unsigned int* second)
	{
		if (Unknown10ABAC10(first, second))
		{
			return false;
		}
		return true;
	}

	struct Unknown10ABBF80
	{
		Unknown10ABBF80* Unknown10ABBF80Method(void* newValue);
		Unknown10ABBF80* Unknown10ABC020Method(void* newValue);

		void* value;  // 0
	};

	// FUNCTION: ENGINE 0x10ABBF80
	Unknown10ABBF80* Unknown10ABBF80::Unknown10ABBF80Method(void* newValue)
	{
		value = newValue;
		if (newValue != 0)
		{
			ThreadSafeRefCount::AddRef(static_cast<int*>(static_cast<void*>(static_cast<char*>(newValue) + 4)));
		}
		return this;
	}

	// FUNCTION: ENGINE 0x10ABC020
	Unknown10ABBF80* Unknown10ABBF80::Unknown10ABC020Method(void* newValue)
	{
		value = newValue;
		if (newValue != 0)
		{
			ThreadSafeRefCount::AddRef(static_cast<int*>(static_cast<void*>(static_cast<char*>(newValue) + 4)));
		}
		return this;
	}

	// FUNCTION: ENGINE 0x10ABC140
	void Unknown10ABC140(void* memory)
	{
		om::Release(memory, 0x3C, 4);
	}

	// FUNCTION: ENGINE 0x10ABC390
	void Unknown10ABC390(void* memory)
	{
		om::Release(memory, 0x16C, 4);
	}

	// FUNCTION: ENGINE 0x10ABD470
	bool Unknown10ABD470(const unsigned int* first, const unsigned int* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABD480
	bool Unknown10ABD480(const unsigned int* first, const unsigned int* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABD490
	bool Unknown10ABD490(const unsigned int* first, const unsigned int* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABD4A0
	bool Unknown10ABD4A0(const unsigned int* first, const unsigned int* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABD890
	bool Unknown10ABD890(const unsigned char* first, const unsigned char* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10ABE130
	bool Unknown10ABE130(const unsigned char* first, const unsigned char* second)
	{
		if (Unknown10ABD890(first, second))
		{
			return false;
		}
		return true;
	}

	// FUNCTION: ENGINE 0x10ABD460
	const char* Unknown10ABD460()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10ABDA50
	void* Unknown10ABDA50()
	{
		return om::Allocate(Unknown10ABD460(), 0x258, 4);
	}

	// FUNCTION: ENGINE 0x10ABF850
	void Unknown10ABF850()
	{
		MetaTypeBase* type = FindMetaType(typeid(BufferLocation));
		if (ThreadSafeRefCount::Release(&type->count) == 0 && type != 0)
		{
			delete type;
		}
	}

	// FUNCTION: ENGINE 0x10ABF8F0
	void Unknown10ABF8F0()
	{
		MetaTypeBase* type = FindMetaType(typeid(MixType));
		if (ThreadSafeRefCount::Release(&type->count) == 0 && type != 0)
		{
			delete type;
		}
	}

	// FUNCTION: ENGINE 0x10ABF990
	void Unknown10ABF990()
	{
		MetaTypeBase* type = FindMetaType(typeid(Focus));
		if (ThreadSafeRefCount::Release(&type->count) == 0 && type != 0)
		{
			delete type;
		}
	}

	// FUNCTION: ENGINE 0x10AC0150
	bool Unknown10AC0150(const TextValue* text, BufferLocation* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<BufferLocation>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(BufferLocation));
		}
		return cache->ReadText(text, value);
	}

	// FUNCTION: ENGINE 0x10AC0180
	void Unknown10AC0180(TextValue* text, const BufferLocation* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<BufferLocation>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(BufferLocation));
		}
		cache->WriteText(text, value);
	}

	// FUNCTION: ENGINE 0x10AC01B0
	bool Unknown10AC01B0(const TextValue* text, MixType* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<MixType>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(MixType));
		}
		return cache->ReadText(text, value);
	}

	// FUNCTION: ENGINE 0x10AC01E0
	void Unknown10AC01E0(TextValue* text, const MixType* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<MixType>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(MixType));
		}
		cache->WriteText(text, value);
	}

	// FUNCTION: ENGINE 0x10AC0210
	bool Unknown10AC0210(const TextValue* text, Focus* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<Focus>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(Focus));
		}
		return cache->ReadText(text, value);
	}

	// FUNCTION: ENGINE 0x10AC0240
	void Unknown10AC0240(TextValue* text, const Focus* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<Focus>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(Focus));
		}
		cache->WriteText(text, value);
	}

	// FUNCTION: ENGINE 0x10AC0790
	bool Unknown10AC0790(BinaryStream* stream, BufferLocation* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<BufferLocation>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(BufferLocation));
		}
		return cache->ReadBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x10AC07C0
	bool Unknown10AC07C0(BinaryStream* stream, MixType* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<MixType>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(MixType));
		}
		return cache->ReadBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x10AC07F0
	bool Unknown10AC07F0(BinaryStream* stream, Focus* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<Focus>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(Focus));
		}
		return cache->ReadBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x10AC0820
	bool Unknown10AC0820(BinaryStream* stream, BufferLocation value)
	{
		MetaTypeBase*& cache = MetaTypeCache<BufferLocation>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(BufferLocation));
		}
		return cache->WriteBinary(stream, &value);
	}

	// FUNCTION: ENGINE 0x10AC0850
	bool Unknown10AC0850(BinaryStream* stream, MixType value)
	{
		MetaTypeBase*& cache = MetaTypeCache<MixType>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(MixType));
		}
		return cache->WriteBinary(stream, &value);
	}

	// FUNCTION: ENGINE 0x10AC0880
	bool Unknown10AC0880(BinaryStream* stream, Focus value)
	{
		MetaTypeBase*& cache = MetaTypeCache<Focus>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(Focus));
		}
		return cache->WriteBinary(stream, &value);
	}

	// FUNCTION: ENGINE 0x10AC0400
	void Unknown10AC0400()
	{
		MetaTypeBase* type = FindMetaType(typeid(BufferLocation));
		if (ThreadSafeRefCount::Release(&type->count) == 0 && type != 0)
		{
			delete type;
		}
		type = FindMetaType(typeid(MixType));
		if (ThreadSafeRefCount::Release(&type->count) == 0 && type != 0)
		{
			delete type;
		}
		type = FindMetaType(typeid(Focus));
		if (ThreadSafeRefCount::Release(&type->count) == 0 && type != 0)
		{
			delete type;
		}
		MetaTypeBase*& cache = MetaTypeCache<DirectSoundRendererDriverImpl>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(DirectSoundRendererDriverImpl));
		}
		type = cache;
		if (ThreadSafeRefCount::Release(&cache->count) == 0 && type != 0)
		{
			delete type;
		}
		cache = 0;
	}

	// FUNCTION: ENGINE 0x10AC2080
	long __fastcall Unknown10AC2080(int unused, volatile long* value)
	{
		return _InterlockedAnd(value, -1);
	}
}

namespace audio
{
	// FUNCTION: ENGINE 0x10AB6C20
	void ReleaseAudioFileType()
	{
		om::MetaTypeBase* type = om::FindMetaType(typeid(AudioFileType));
		if (om::ThreadSafeRefCount::Release(&type->count) == 0 && type != 0)
		{
			delete type;
		}
		om::EntityTypeBase* entityType = om::FindEntityType(typeid(AudioFile));
		if (entityType != 0)
		{
			delete entityType;
		}
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10AB6710
// FUNCTION: ENGINE 0x10AB7BA0
// FUNCTION: ENGINE 0x10AB7BC0
// FUNCTION: ENGINE 0x10AB8250
// FUNCTION: ENGINE 0x10AB83F0
// FUNCTION: ENGINE 0x10AB8420
// FUNCTION: ENGINE 0x10AB8450
// FUNCTION: ENGINE 0x10AB8540
// FUNCTION: ENGINE 0x10AB89B0
// FUNCTION: ENGINE 0x10ABB4C0
// FUNCTION: ENGINE 0x10ABB740
// FUNCTION: ENGINE 0x10ABB770
// FUNCTION: ENGINE 0x10ABD7D0
// FUNCTION: ENGINE 0x10ABD7F0
// FUNCTION: ENGINE 0x10ABD810
// FUNCTION: ENGINE 0x10ABD830
// FUNCTION: ENGINE 0x10ABD850
// FUNCTION: ENGINE 0x10ABD870
// FUNCTION: ENGINE 0x10ABDFF0
// FUNCTION: ENGINE 0x10ABE020
// FUNCTION: ENGINE 0x10ABE050
// FUNCTION: ENGINE 0x10ABE100
// FUNCTION: ENGINE 0x10ABE6B0
// FUNCTION: ENGINE 0x10ABE6E0
// FUNCTION: ENGINE 0x10ABE710
// FUNCTION: ENGINE 0x10ABE740
// FUNCTION: ENGINE 0x10ABE770
// FUNCTION: ENGINE 0x10ABE7A0
// FUNCTION: ENGINE 0x10ABE7D0
// FUNCTION: ENGINE 0x10ABE800
// FUNCTION: ENGINE 0x10ABE830
// FUNCTION: ENGINE 0x10ABE860
// FUNCTION: ENGINE 0x10ABE890
// FUNCTION: ENGINE 0x10ABEB00
// FUNCTION: ENGINE 0x10ABEB20
// FUNCTION: ENGINE 0x10ABEB40
// FUNCTION: ENGINE 0x10AC00C0
// FUNCTION: ENGINE 0x10AC00F0
// FUNCTION: ENGINE 0x10AC0120
