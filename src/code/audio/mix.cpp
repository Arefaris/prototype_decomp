// The audio library's mixer reflection (0x105CC2D0 - 0x105D0F40): the reflection of audio::Mix and audio::MixStrip
// made of the om library's template instances.
#include "code/audio/mix.h"
#include "code/om/metamethod.h"
#include "code/om/invoke.h"
#include "code/om/metaproperty.h"
#include "code/om/delegate.h"
#include "code/om/metaclass.h"
#include "code/om/reflection.h"
#include "code/om/classtypecache.h"
#include "code/core/heap.h"
#include "code/om/treesearch.h"
#include <new>

#pragma warning(disable: 4661)

namespace om
{
	// FUNCTION: ENGINE 0x105CCAE0
	void DelegateMetaPropertyBase::SetObject(void* newObject)
	{
	}


	// FUNCTION: ENGINE 0x1032BB10
	template MetaMethod1Base<void, const Name<CaseSensitive64BitKey>&>* MetaProperty<const Name<CaseSensitive64BitKey>&>::GetSetter();
	// FUNCTION: ENGINE 0x103B2000
	template MetaMethod1Base<void, float>* MetaProperty<float>::GetSetter();
	// FUNCTION: ENGINE 0x104030C0
	template MetaMethod1Base<void, bool>* MetaProperty<bool>::GetSetter();
	// FUNCTION: ENGINE 0x10428CA0
	template MetaMethod0Base<const Name<CaseSensitive64BitKey>&>* MetaProperty<const Name<CaseSensitive64BitKey>&>::GetGetter();
	// FUNCTION: ENGINE 0x104589A0
	template MetaMethod0Base<float>* MetaProperty<float>::GetGetter();
	// FUNCTION: ENGINE 0x10470240
	template MetaMethod0Base<bool>* MetaProperty<bool>::GetGetter();
	// FUNCTION: ENGINE 0x105CBFF0
	template MetaMethod0Base<const Name<CaseSensitive64BitKey>&>::~MetaMethod0Base();
	// FUNCTION: ENGINE 0x105CC2D0
	template MetaClass<audio::MixStrip>::MetaClass(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105CC300
	template const type_info* MetaClass<audio::MixStrip>::GetType();
	// FUNCTION: ENGINE 0x105CC330
	template MetaClass<audio::MixStrip>::~MetaClass();
	// FUNCTION: ENGINE 0x105CC340
	template void MetaClass<audio::MixStrip>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CC360
	template MetaClass<audio::Mix>::MetaClass(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105CC390
	template const type_info* MetaClass<audio::Mix>::GetType();
	// FUNCTION: ENGINE 0x105CC3C0
	template MetaClass<audio::Mix>::~MetaClass();
	// FUNCTION: ENGINE 0x105CC3D0
	template void MetaClass<audio::Mix>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CC450
	template const char* MetaClass<audio::MixStrip>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC480
	template const char* MetaClass<audio::Mix>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC490
	template MetaProperty<unsigned int>::MetaProperty(MetaTypeBase*, MetaClassBase*, const ClassName&, MetaMethod1Base<void, unsigned int>*, MetaMethod0Base<unsigned int>*, unsigned int);
	// FUNCTION: ENGINE 0x105CC4D0
	template MetaMethod1Base<void, unsigned int>* MetaProperty<unsigned int>::GetSetter();
	// FUNCTION: ENGINE 0x105CC4E0
	template MetaMethod0Base<unsigned int>* MetaProperty<unsigned int>::GetGetter();
	// FUNCTION: ENGINE 0x105CC4F0
	template const type_info* MetaProperty<unsigned int>::GetValueType();
	// FUNCTION: ENGINE 0x105CC500
	template MetaProperty<const Name<CaseSensitive64BitKey>&>::MetaProperty(MetaTypeBase*, MetaClassBase*, const ClassName&, MetaMethod1Base<void, const Name<CaseSensitive64BitKey>&>*, MetaMethod0Base<const Name<CaseSensitive64BitKey>&>*, unsigned int);
	// FUNCTION: ENGINE 0x105CC540
	template const type_info* MetaProperty<const Name<CaseSensitive64BitKey>&>::GetValueType();
	// FUNCTION: ENGINE 0x105CC550
	template MetaProperty<float>::MetaProperty(MetaTypeBase*, MetaClassBase*, const ClassName&, MetaMethod1Base<void, float>*, MetaMethod0Base<float>*, unsigned int);
	// FUNCTION: ENGINE 0x105CC590
	template const type_info* MetaProperty<float>::GetValueType();
	// FUNCTION: ENGINE 0x105CC5A0
	template MetaProperty<bool>::MetaProperty(MetaTypeBase*, MetaClassBase*, const ClassName&, MetaMethod1Base<void, bool>*, MetaMethod0Base<bool>*, unsigned int);
	// FUNCTION: ENGINE 0x105CC5E0
	template const type_info* MetaProperty<bool>::GetValueType();
	// FUNCTION: ENGINE 0x105CC5F0
	template MetaMethod0Base<unsigned int>::~MetaMethod0Base();
	// FUNCTION: ENGINE 0x105CC600
	template MetaMethod0Base<float>::~MetaMethod0Base();
	// FUNCTION: ENGINE 0x105CC610
	template MetaMethod0Base<bool>::~MetaMethod0Base();
	// FUNCTION: ENGINE 0x105CC620
	template MetaMethod0Const<audio::MixStrip, audio::MixStrip, float>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x105CC630
	template MetaMethod1Base<void, const Name<CaseSensitive64BitKey>&>::~MetaMethod1Base();
	// FUNCTION: ENGINE 0x105CC640
	template MetaMethod1Base<void, unsigned int>::~MetaMethod1Base();
	// FUNCTION: ENGINE 0x105CC650
	template MetaMethod1Base<void, float>::~MetaMethod1Base();
	// FUNCTION: ENGINE 0x105CC660
	template MetaMethod1Base<void, bool>::~MetaMethod1Base();
	// FUNCTION: ENGINE 0x105CC670
	template MetaProperty<const Name<CaseSensitive64BitKey>&>::~MetaProperty();
	// FUNCTION: ENGINE 0x105CC680
	template MetaProperty<float>::~MetaProperty();
	// FUNCTION: ENGINE 0x105CC690
	template MetaProperty<bool>::~MetaProperty();
	// FUNCTION: ENGINE 0x105CC6A0
	template MetaProperty<unsigned int>::~MetaProperty();
	// FUNCTION: ENGINE 0x105CC6B0
	template MetaMethod1Base<void, unsigned int>::MetaMethod1Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105CC6D0
	template MetaMethod1Base<void, float>::MetaMethod1Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105CC6F0
	template MetaMethod1Base<void, bool>::MetaMethod1Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105CC710
	template MetaMethod0Base<unsigned int>::MetaMethod0Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105CC730
	template void MetaProperty<const Name<CaseSensitive64BitKey>&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CC750
	template MetaMethod1Base<void, const Name<CaseSensitive64BitKey>&>::MetaMethod1Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105CC770
	template MetaMethod0Base<const Name<CaseSensitive64BitKey>&>::MetaMethod0Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105CC790
	template void MetaProperty<float>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CC7B0
	template MetaMethod0Base<float>::MetaMethod0Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105CC7D0
	template void MetaProperty<bool>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CC7F0
	template MetaMethod0Base<bool>::MetaMethod0Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105CC810
	template void MetaProperty<unsigned int>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CC950
	template const char* MetaMethod1<audio::Mix, audio::Mix, void, unsigned int>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC960
	template const char* MetaMethod1<audio::MixStrip, audio::MixStrip, void, float>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC970
	template const char* MetaMethod1<audio::MixStrip, audio::MixStrip, void, bool>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC980
	template const char* MetaMethod0Const<audio::Mix, audio::Mix, unsigned int>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC990
	template const char* MetaProperty<unsigned int>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC9A0
	template const char* MetaMethod1<audio::MixStrip, audio::MixStrip, void, const Name<CaseSensitive64BitKey>&>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC9B0
	template const char* MetaMethod0Const<audio::MixStrip, audio::MixStrip, const Name<CaseSensitive64BitKey>&>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC9C0
	template const char* MetaProperty<const Name<CaseSensitive64BitKey>&>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC9D0
	template const char* MetaMethod0Const<audio::MixStrip, audio::MixStrip, float>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC9E0
	template const char* MetaProperty<float>::AllocationTag();
	// FUNCTION: ENGINE 0x105CC9F0
	template const char* MetaMethod0Const<audio::MixStrip, audio::MixStrip, bool>::AllocationTag();
	// FUNCTION: ENGINE 0x105CCA00
	template const char* MetaProperty<bool>::AllocationTag();
	// FUNCTION: ENGINE 0x105CCB10
	template const char* DelegateMetaProperty<unsigned int>::AllocationTag();
	// FUNCTION: ENGINE 0x105CCB20
	template const char* DelegateMetaProperty<const Name<CaseSensitive64BitKey>&>::AllocationTag();
	// FUNCTION: ENGINE 0x105CCB30
	template const char* DelegateMetaProperty<float>::AllocationTag();
	// FUNCTION: ENGINE 0x105CCB40
	template const char* DelegateMetaProperty<bool>::AllocationTag();
	// FUNCTION: ENGINE 0x105CCCC0
	template int MetaClass<audio::Mix>::Slot5();
	// FUNCTION: ENGINE 0x105CCCD0
	template void MetaClass<audio::Mix>::Slot6(void*);
	// FUNCTION: ENGINE 0x105CCD00
	template int MetaClass<audio::MixStrip>::Slot5();
	// FUNCTION: ENGINE 0x105CCD10
	template void MetaClass<audio::MixStrip>::Slot6(void*);
	// FUNCTION: ENGINE 0x105CCD40
	template void* MetaClass<audio::MixStrip>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CCDD0
	template void* MetaClass<audio::Mix>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CCE60
	template void* MetaMethod1<audio::Mix, audio::Mix, void, unsigned int>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CCE80
	template MetaMethod1<audio::Mix, audio::Mix, void, unsigned int>::MetaMethod1(MetaClassBase*, const ClassName&, void (audio::Mix::*)(unsigned int));
	// FUNCTION: ENGINE 0x105CCED0
	template void MetaMethod1<audio::Mix, audio::Mix, void, unsigned int>::Call(void*, unsigned int);
	// FUNCTION: ENGINE 0x105CCF10
	template void MetaMethod1<audio::Mix, audio::Mix, void, unsigned int>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CCFA0
	template void* MetaMethod1<audio::MixStrip, audio::MixStrip, void, float>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CCFC0
	template MetaMethod1<audio::MixStrip, audio::MixStrip, void, float>::MetaMethod1(MetaClassBase*, const ClassName&, void (audio::MixStrip::*)(float));
	// FUNCTION: ENGINE 0x105CCFF0
	template void MetaMethod1<audio::MixStrip, audio::MixStrip, void, float>::Call(void*, float);
	// FUNCTION: ENGINE 0x105CD010
	template MetaMethod1<audio::Mix, audio::Mix, void, unsigned int>::~MetaMethod1();
	// FUNCTION: ENGINE 0x105CD020
	template void MetaMethod1<audio::MixStrip, audio::MixStrip, void, float>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CD060
	template void* MetaMethod1<audio::MixStrip, audio::MixStrip, void, bool>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD080
	template MetaMethod1<audio::MixStrip, audio::MixStrip, void, bool>::MetaMethod1(MetaClassBase*, const ClassName&, void (audio::MixStrip::*)(bool));
	// FUNCTION: ENGINE 0x105CD0B0
	template void MetaMethod1<audio::MixStrip, audio::MixStrip, void, bool>::Call(void*, bool);
	// FUNCTION: ENGINE 0x105CD0D0
	template MetaMethod1<audio::MixStrip, audio::MixStrip, void, float>::~MetaMethod1();
	// FUNCTION: ENGINE 0x105CD0E0
	template void MetaMethod1<audio::MixStrip, audio::MixStrip, void, bool>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CD120
	template void* MetaMethod0Const<audio::Mix, audio::Mix, unsigned int>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD140
	template MetaMethod0Const<audio::Mix, audio::Mix, unsigned int>::MetaMethod0Const(MetaClassBase*, const ClassName&, unsigned int (audio::Mix::*)() const);
	// FUNCTION: ENGINE 0x105CD170
	template unsigned int MetaMethod0Const<audio::Mix, audio::Mix, unsigned int>::Call(void*);
	// FUNCTION: ENGINE 0x105CD180
	template MetaMethod1<audio::MixStrip, audio::MixStrip, void, bool>::~MetaMethod1();
	// FUNCTION: ENGINE 0x105CD1A0
	template void MetaMethod0Const<audio::Mix, audio::Mix, unsigned int>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CD260
	template void* MetaProperty<unsigned int>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD280
	template void* MetaMethod1<audio::MixStrip, audio::MixStrip, void, const Name<CaseSensitive64BitKey>&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD2A0
	template MetaMethod1<audio::MixStrip, audio::MixStrip, void, const Name<CaseSensitive64BitKey>&>::MetaMethod1(MetaClassBase*, const ClassName&, void (audio::MixStrip::*)(const Name<CaseSensitive64BitKey>&));
	// FUNCTION: ENGINE 0x105CD300
	template void MetaMethod1<audio::MixStrip, audio::MixStrip, void, const Name<CaseSensitive64BitKey>&>::Call(void*, const Name<CaseSensitive64BitKey>&);
	// FUNCTION: ENGINE 0x105CD320
	template MetaMethod0Const<audio::Mix, audio::Mix, unsigned int>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x105CD330
	template void MetaMethod1<audio::MixStrip, audio::MixStrip, void, const Name<CaseSensitive64BitKey>&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CD360
	template const char* Garbage<Name<CaseSensitive64BitKey>>::AllocationTag();
	// FUNCTION: ENGINE 0x105CD370
	template void* MetaMethod0Const<audio::MixStrip, audio::MixStrip, const Name<CaseSensitive64BitKey>&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD390
	template MetaMethod0Const<audio::MixStrip, audio::MixStrip, const Name<CaseSensitive64BitKey>&>::MetaMethod0Const(MetaClassBase*, const ClassName&, const Name<CaseSensitive64BitKey>& (audio::MixStrip::*)() const);
	// FUNCTION: ENGINE 0x105CD3C0
	template const Name<CaseSensitive64BitKey>& MetaMethod0Const<audio::MixStrip, audio::MixStrip, const Name<CaseSensitive64BitKey>&>::Call(void*);
	// FUNCTION: ENGINE 0x105CD3D0
	template MetaMethod1<audio::MixStrip, audio::MixStrip, void, const Name<CaseSensitive64BitKey>&>::~MetaMethod1();
	// FUNCTION: ENGINE 0x105CD3E0
	template void MetaMethod0Const<audio::MixStrip, audio::MixStrip, const Name<CaseSensitive64BitKey>&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CD400
	template void* MetaProperty<const Name<CaseSensitive64BitKey>&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD420
	template void* MetaMethod0Const<audio::MixStrip, audio::MixStrip, float>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD440
	template MetaMethod0Const<audio::MixStrip, audio::MixStrip, float>::MetaMethod0Const(MetaClassBase*, const ClassName&, float (audio::MixStrip::*)() const);
	// FUNCTION: ENGINE 0x105CD470
	template float MetaMethod0Const<audio::MixStrip, audio::MixStrip, float>::Call(void*);
	// FUNCTION: ENGINE 0x105CD480
	template MetaMethod0Const<audio::MixStrip, audio::MixStrip, const Name<CaseSensitive64BitKey>&>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x105CD4B0
	template void MetaMethod0Const<audio::MixStrip, audio::MixStrip, float>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CD570
	template void* MetaProperty<float>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD590
	template void* MetaMethod0Const<audio::MixStrip, audio::MixStrip, bool>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD5B0
	template MetaMethod0Const<audio::MixStrip, audio::MixStrip, bool>::MetaMethod0Const(MetaClassBase*, const ClassName&, bool (audio::MixStrip::*)() const);
	// FUNCTION: ENGINE 0x105CD5E0
	template bool MetaMethod0Const<audio::MixStrip, audio::MixStrip, bool>::Call(void*);
	// FUNCTION: ENGINE 0x105CD5F0
	template MetaMethod0Const<audio::MixStrip, audio::MixStrip, bool>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x105CD600
	template void MetaMethod0Const<audio::MixStrip, audio::MixStrip, bool>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CD620
	template void* MetaProperty<bool>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CD930
	template bool MetaProperty<unsigned int>::SetText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x105CD9C0
	template void MetaProperty<unsigned int>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x105CDA30
	template bool MetaProperty<unsigned int>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105CDA70
	template bool MetaProperty<unsigned int>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105CDA90
	template bool MetaProperty<float>::SetText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x105CDB20
	template void MetaProperty<float>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x105CDBA0
	template bool MetaProperty<float>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105CDBE0
	template bool MetaProperty<float>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105CDC10
	template bool MetaProperty<bool>::SetText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x105CDCA0
	// EQUIVALENT: the engine calls the getter before it tests the cached type, ours inside the two branches; the same calls in the same order otherwise (38.7 %)
	template void MetaProperty<bool>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x105CDD10
	// EQUIVALENT: the same stream read and setter call; the engine loads the stream pointer and the argument pushes in another order (59.3 %)
	template bool MetaProperty<bool>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105CDD50
	// EQUIVALENT: the same getter call and byte write; the engine loads the stream pointer before the compare (80 %)
	template bool MetaProperty<bool>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105CDD80
	template void* DelegateMetaProperty<unsigned int>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CDDA0
	template void* DelegateMetaProperty<const Name<CaseSensitive64BitKey>&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CDDC0
	template void* DelegateMetaProperty<float>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CDDE0
	template void* DelegateMetaProperty<bool>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CDE00
	template void* Garbage<Name<CaseSensitive64BitKey>>::operator new(size_t);
	// FUNCTION: ENGINE 0x105CDE20
	template Garbage<Name<CaseSensitive64BitKey>>::Garbage(Name<CaseSensitive64BitKey>*);
	// FUNCTION: ENGINE 0x105CDE40
	template Garbage<Name<CaseSensitive64BitKey>>::~Garbage();
	// FUNCTION: ENGINE 0x105CDE60
	template void Garbage<Name<CaseSensitive64BitKey>>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CDE80
	template DelegateProperty<unsigned int>::DelegateProperty();
	// FUNCTION: ENGINE 0x105CDE90
	template MetaTypeBase* DelegateProperty<unsigned int>::GetMetaType();
	// FUNCTION: ENGINE 0x105CDEA0
	template DelegateProperty<unsigned int>::~DelegateProperty();
	// FUNCTION: ENGINE 0x105CDEB0
	template DelegateProperty<Name<CaseSensitive64BitKey>>::DelegateProperty();
	// FUNCTION: ENGINE 0x105CDEC0
	template MetaTypeBase* DelegateProperty<Name<CaseSensitive64BitKey>>::GetMetaType();
	// FUNCTION: ENGINE 0x105CDED0
	template DelegateProperty<Name<CaseSensitive64BitKey>>::~DelegateProperty();
	// FUNCTION: ENGINE 0x105CDEE0
	template DelegateProperty<bool>::DelegateProperty();
	// FUNCTION: ENGINE 0x105CDEF0
	template MetaTypeBase* DelegateProperty<bool>::GetMetaType();
	// FUNCTION: ENGINE 0x105CDF00
	template DelegateProperty<bool>::~DelegateProperty();
	// FUNCTION: ENGINE 0x105CE0D0
	template void MetaClass<audio::MixStrip>::Create(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105CE310
	template void MetaClass<audio::Mix>::Create(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105CE430
	template MetaMethod1<audio::Mix, audio::Mix, void, unsigned int>* MetaMethod1<audio::Mix, audio::Mix, void, unsigned int>::Create(MetaClassBase*, const ClassName&, void (audio::Mix::*)(unsigned int));
	// FUNCTION: ENGINE 0x105CE470
	template MetaMethod0Const<audio::Mix, audio::Mix, unsigned int>* MetaMethod0Const<audio::Mix, audio::Mix, unsigned int>::Create(MetaClassBase*, const ClassName&, unsigned int (audio::Mix::*)() const);
	// FUNCTION: ENGINE 0x105CE4B0
	template void MetaProperty<unsigned int>::Create(MetaClassBase*, const ClassName&, MetaMethod1Base<void, unsigned int>*, MetaMethod0Base<unsigned int>*, unsigned int);
	// FUNCTION: ENGINE 0x105CE500
	template MetaMethod1<audio::MixStrip, audio::MixStrip, void, const Name<CaseSensitive64BitKey>&>* MetaMethod1<audio::MixStrip, audio::MixStrip, void, const Name<CaseSensitive64BitKey>&>::Create(MetaClassBase*, const ClassName&, void (audio::MixStrip::*)(const Name<CaseSensitive64BitKey>&));
	// FUNCTION: ENGINE 0x105CE540
	template MetaMethod0Const<audio::MixStrip, audio::MixStrip, const Name<CaseSensitive64BitKey>&>* MetaMethod0Const<audio::MixStrip, audio::MixStrip, const Name<CaseSensitive64BitKey>&>::Create(MetaClassBase*, const ClassName&, const Name<CaseSensitive64BitKey>& (audio::MixStrip::*)() const);
	// FUNCTION: ENGINE 0x105CE580
	template void MetaProperty<const Name<CaseSensitive64BitKey>&>::Create(MetaClassBase*, const ClassName&, MetaMethod1Base<void, const Name<CaseSensitive64BitKey>&>*, MetaMethod0Base<const Name<CaseSensitive64BitKey>&>*, unsigned int);
	// FUNCTION: ENGINE 0x105CE5E0
	template MetaMethod1<audio::MixStrip, audio::MixStrip, void, float>* MetaMethod1<audio::MixStrip, audio::MixStrip, void, float>::Create(MetaClassBase*, const ClassName&, void (audio::MixStrip::*)(float));
	// FUNCTION: ENGINE 0x105CE620
	template MetaMethod0Const<audio::MixStrip, audio::MixStrip, float>* MetaMethod0Const<audio::MixStrip, audio::MixStrip, float>::Create(MetaClassBase*, const ClassName&, float (audio::MixStrip::*)() const);
	// FUNCTION: ENGINE 0x105CE660
	template void MetaProperty<float>::Create(MetaClassBase*, const ClassName&, MetaMethod1Base<void, float>*, MetaMethod0Base<float>*, unsigned int);
	// FUNCTION: ENGINE 0x105CE6B0
	template MetaMethod1<audio::MixStrip, audio::MixStrip, void, bool>* MetaMethod1<audio::MixStrip, audio::MixStrip, void, bool>::Create(MetaClassBase*, const ClassName&, void (audio::MixStrip::*)(bool));
	// FUNCTION: ENGINE 0x105CE6F0
	template MetaMethod0Const<audio::MixStrip, audio::MixStrip, bool>* MetaMethod0Const<audio::MixStrip, audio::MixStrip, bool>::Create(MetaClassBase*, const ClassName&, bool (audio::MixStrip::*)() const);
	// FUNCTION: ENGINE 0x105CE730
	template void MetaProperty<bool>::Create(MetaClassBase*, const ClassName&, MetaMethod1Base<void, bool>*, MetaMethod0Base<bool>*, unsigned int);
	// FUNCTION: ENGINE 0x105CE9E0
	template void MetaProperty<const Name<CaseSensitive64BitKey>&>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x105CEA60
	template bool MetaProperty<const Name<CaseSensitive64BitKey>&>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105CEAD0
	template DelegateMetaProperty<unsigned int>::DelegateMetaProperty(void*, MetaProperty<unsigned int>*);
	// FUNCTION: ENGINE 0x105CEB00
	template void DelegateMetaProperty<unsigned int>::SetObject(void*);
	// FUNCTION: ENGINE 0x105CEB10
	template void DelegateMetaProperty<unsigned int>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CEB30
	template DelegateMetaProperty<unsigned int>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x105CEB40
	template unsigned int DelegateMetaProperty<unsigned int>::Get();
	// FUNCTION: ENGINE 0x105CEB60
	template void DelegateMetaProperty<unsigned int>::Set(unsigned int);
	// FUNCTION: ENGINE 0x105CEB80
	template DelegateMetaProperty<const Name<CaseSensitive64BitKey>&>::DelegateMetaProperty(void*, MetaProperty<const Name<CaseSensitive64BitKey>&>*);
	// FUNCTION: ENGINE 0x105CEBB0
	template void DelegateMetaProperty<const Name<CaseSensitive64BitKey>&>::SetObject(void*);
	// FUNCTION: ENGINE 0x105CEBC0
	template void DelegateMetaProperty<const Name<CaseSensitive64BitKey>&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CEBE0
	template DelegateMetaProperty<const Name<CaseSensitive64BitKey>&>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x105CEBF0
	template Name<CaseSensitive64BitKey> DelegateMetaProperty<const Name<CaseSensitive64BitKey>&>::Get();
	// FUNCTION: ENGINE 0x105CEC20
	template void DelegateMetaProperty<const Name<CaseSensitive64BitKey>&>::Set(Name<CaseSensitive64BitKey>);
	// FUNCTION: ENGINE 0x105CEC40
	template DelegateMetaProperty<float>::DelegateMetaProperty(void*, MetaProperty<float>*);
	// FUNCTION: ENGINE 0x105CEC70
	template void DelegateMetaProperty<float>::SetObject(void*);
	// FUNCTION: ENGINE 0x105CEC80
	template void DelegateMetaProperty<float>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CECA0
	template DelegateMetaProperty<float>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x105CECB0
	template float DelegateMetaProperty<float>::Get();
	// FUNCTION: ENGINE 0x105CECD0
	template void DelegateMetaProperty<float>::Set(float);
	// FUNCTION: ENGINE 0x105CECF0
	template DelegateMetaProperty<bool>::DelegateMetaProperty(void*, MetaProperty<bool>*);
	// FUNCTION: ENGINE 0x105CED20
	template void DelegateMetaProperty<bool>::SetObject(void*);
	// FUNCTION: ENGINE 0x105CED30
	template void DelegateMetaProperty<bool>::operator delete(void*);
	// FUNCTION: ENGINE 0x105CED50
	template DelegateMetaProperty<bool>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x105CED60
	template bool DelegateMetaProperty<bool>::Get();
	// FUNCTION: ENGINE 0x105CED80
	template void DelegateMetaProperty<bool>::Set(bool);
	// FUNCTION: ENGINE 0x105CF560
	template DelegatePropertyBase* MetaProperty<unsigned int>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x105CF5B0
	// EQUIVALENT: register allocation: the engine keeps zero in esi and this in edi, ours the other way round (79.8 %)
	template bool MetaProperty<const Name<CaseSensitive64BitKey>&>::SetText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x105CF660
	template bool MetaProperty<const Name<CaseSensitive64BitKey>&>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105CF6B0
	template DelegatePropertyBase* MetaProperty<const Name<CaseSensitive64BitKey>&>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x105CF700
	template DelegatePropertyBase* MetaProperty<float>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x105CF750
	template DelegatePropertyBase* MetaProperty<bool>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x105CD1C0
	template void MetaMethod0Const<audio::Mix, audio::Mix, unsigned int>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105CD4D0
	template void MetaMethod0Const<audio::MixStrip, audio::MixStrip, float>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105CE780
	template void MetaMethod0Const<audio::MixStrip, audio::MixStrip, bool>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105CF460
	template void MetaMethod0Const<audio::MixStrip, audio::MixStrip, const Name<CaseSensitive64BitKey>&>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105CF4F0
	template Name<CaseSensitive64BitKey>* ReadArgument<Name<CaseSensitive64BitKey> >(BinaryStream*, GarbageList*);
	// FUNCTION: ENGINE 0x105CF840
	template void MetaMethod1<audio::Mix, audio::Mix, void, unsigned int>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105CF920
	template void MetaMethod1<audio::MixStrip, audio::MixStrip, void, float>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105CFA00
	template void MetaMethod1<audio::MixStrip, audio::MixStrip, void, bool>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105CFAB0
	template void MetaMethod1<audio::MixStrip, audio::MixStrip, void, const Name<CaseSensitive64BitKey>&>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);

	// FUNCTION: ENGINE 0x105CC310
	int Unknown105CC310()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x105CC320
	void Unknown105CC320()
	{
	}

	// FUNCTION: ENGINE 0x105CC3A0
	int Unknown105CC3A0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x105CC3B0
	void Unknown105CC3B0()
	{
	}

	// FUNCTION: ENGINE 0x105CC3F0
	const char* Unknown105CC3F0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105CCEB0
	void Unknown105CCEB0()
	{
	}

	// FUNCTION: ENGINE 0x103B2020
	int Unknown103B2020()
	{
		return 256;
	}

	// FUNCTION: ENGINE 0x10457450
	void Unknown10457450()
	{
	}

	// FUNCTION: ENGINE 0x10457460
	void Unknown10457460()
	{
	}

	// FUNCTION: ENGINE 0x10457470
	void Unknown10457470()
	{
	}

	// FUNCTION: ENGINE 0x104575C0
	int Unknown104575C0()
	{
		return 50;
	}

	// FUNCTION: ENGINE 0x104575D0
	float Unknown104575D0()
	{
		return 0.400000006f;
	}

	// FUNCTION: ENGINE 0x10457960
	void Unknown10457960()
	{
	}

	// FUNCTION: ENGINE 0x104579F0
	void Unknown104579F0()
	{
	}

	// FUNCTION: ENGINE 0x10457E90
	void Unknown10457E90()
	{
	}

	// FUNCTION: ENGINE 0x104588F0
	void Unknown104588F0()
	{
	}

	// FUNCTION: ENGINE 0x10458D30
	void Unknown10458D30()
	{
	}

	// FUNCTION: ENGINE 0x104591C0
	void Unknown104591C0()
	{
	}

	// FUNCTION: ENGINE 0x104591E0
	void Unknown104591E0()
	{
	}

	// FUNCTION: ENGINE 0x10459210
	void Unknown10459210()
	{
	}

	// FUNCTION: ENGINE 0x10459280
	void Unknown10459280()
	{
	}

	// FUNCTION: ENGINE 0x10459290
	void Unknown10459290()
	{
	}

	// FUNCTION: ENGINE 0x1045A4C0
	void Unknown1045A4C0()
	{
	}

	// FUNCTION: ENGINE 0x1045A4D0
	void Unknown1045A4D0()
	{
	}

	// FUNCTION: ENGINE 0x1045A4E0
	void Unknown1045A4E0()
	{
	}

	// FUNCTION: ENGINE 0x105CBF90
	void Unknown105CBF90()
	{
	}

	// The record runs and buffers of the reflection (names guessed)
	struct Unknown10456960
	{
		int Count() const;

		unsigned char* begin;  // 0
		unsigned char* end;  // 4
	};

	// FUNCTION: ENGINE 0x10456960
	int Unknown10456960::Count() const
	{
		return static_cast<int>((end - begin) / 52);
	}

	struct Unknown104569A0
	{
		int Count() const;

		unsigned char* begin;  // 0
		unsigned char* end;  // 4
	};

	// FUNCTION: ENGINE 0x104569A0
	int Unknown104569A0::Count() const
	{
		return static_cast<int>((end - begin) / 12);
	}

	struct Unknown10428CB0
	{
		int Count() const;

		char unknown0[0x24];
		unsigned char* end;  // 0x24
	};

	// FUNCTION: ENGINE 0x10428CB0
	int Unknown10428CB0::Count() const
	{
		return static_cast<int>((end - reinterpret_cast<unsigned char*>(const_cast<Unknown10428CB0*>(this))) / 12);
	}

	struct Unknown10428DC0
	{
		int Count() const;

		char unknown0[0x130];
		unsigned char* end;  // 0x130
	};

	// FUNCTION: ENGINE 0x10428DC0
	int Unknown10428DC0::Count() const
	{
		return static_cast<int>((end - reinterpret_cast<unsigned char*>(const_cast<Unknown10428DC0*>(this))) / 76);
	}

	struct Unknown10456980
	{
		unsigned char* Next34();

		void* unknown0;  // 0
		unsigned char* current;  // 4
		unsigned char* end;  // 8
	};

	// FUNCTION: ENGINE 0x10456980
	unsigned char* Unknown10456980::Next34()
	{
		if (current < end)
		{
			unsigned char* result = current;
			current += 0x34;
			return result;
		}
		return 0;
	}

	struct Unknown104577A0
	{
		unsigned char* Next10();

		void* unknown0;  // 0
		unsigned char* current;  // 4
		unsigned char* end;  // 8
	};

	// FUNCTION: ENGINE 0x104577A0
	unsigned char* Unknown104577A0::Next10()
	{
		if (current < end)
		{
			unsigned char* result = current;
			current += 0x10;
			return result;
		}
		return 0;
	}

	struct Unknown10456D30
	{
		void* Get12(unsigned int index);

		char unknown0[8];
		void* data;  // 8
	};

	// FUNCTION: ENGINE 0x10456D30
	void* Unknown10456D30::Get12(unsigned int index)
	{
		return static_cast<char*>(data) + index * 12;
	}

	struct Unknown104577D0Element
	{
		char unknown0[16];
	};

	struct Unknown104577D0
	{
		bool Allocate16(unsigned int count);

		void* data;  // 0
		Unknown104577D0Element* begin;  // 4
		Unknown104577D0Element* end;  // 8
	};

	// FUNCTION: ENGINE 0x104577D0
	bool Unknown104577D0::Allocate16(unsigned int count)
	{
		if (count != 0)
		{
			Unknown104577D0Element* elements = static_cast<Unknown104577D0Element*>(operator new[](count * 16));
			data = elements;
			if (elements != 0)
			{
				end = reinterpret_cast<Unknown104577D0Element*>(reinterpret_cast<char*>(elements) + count * 16);
				begin = elements;
				return true;
			}
		}
		else
		{
			data = 0;
		}
		begin = 0;
		end = 0;
		return false;
	}

	struct Unknown104578F0
	{
		bool Allocate4(unsigned int count);

		void* data;  // 0
		unsigned int* begin;  // 4
		unsigned int* end;  // 8
	};

	// FUNCTION: ENGINE 0x104578F0
	bool Unknown104578F0::Allocate4(unsigned int count)
	{
		if (count != 0)
		{
			unsigned int* elements = static_cast<unsigned int*>(operator new[](count * 4));
			data = elements;
			if (elements != 0)
			{
				end = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(elements) + count * 4);
				begin = elements;
				return true;
			}
		}
		else
		{
			data = 0;
		}
		begin = 0;
		end = 0;
		return false;
	}

	// FUNCTION: ENGINE 0x10457970
	void Unknown10457970(void* destination, void** source)
	{
		if (destination != 0)
		{
			*static_cast<void**>(destination) = *source;
		}
	}

	// FUNCTION: ENGINE 0x10457990
	void Unknown10457990(void** destination, unsigned int count, void* const& value)
	{
		void** current = destination;
		while (count-- != 0)
		{
			if (current != 0)
			{
				::new (current) void*(value);
			}
			current++;
		}
	}

	struct Unknown103930D0
	{
		void SetPair(void* first, void* second);

		void* first;  // 0
		void* second;  // 4
	};

	// FUNCTION: ENGINE 0x103930D0
	void Unknown103930D0::SetPair(void* newFirst, void* newSecond)
	{
		first = newFirst;
		second = newSecond;
	}

	struct Unknown10458950
	{
		void SetBit(unsigned int bit, bool value);

		char unknown0[4];
		unsigned int words[1];  // 4
	};

	// FUNCTION: ENGINE 0x10458950
	void Unknown10458950::SetBit(unsigned int bit, bool value)
	{
		unsigned int& word = words[bit >> 5];
		if (value)
		{
			word |= 1u << (bit & 0x1F);
		}
		else
		{
			word &= ~(1u << (bit & 0x1F));
		}
	}

	struct Unknown104589C0
	{
		void GetPair(unsigned int* first, unsigned int* second);

		char unknown0[0x40];
		unsigned int first;  // 0x40
		unsigned int second;  // 0x44
	};

	// FUNCTION: ENGINE 0x104589C0
	void Unknown104589C0::GetPair(unsigned int* newFirst, unsigned int* newSecond)
	{
		*newFirst = first;
		*newSecond = second;
	}

	// FUNCTION: ENGINE 0x10459190
	void __stdcall Unknown10459190(void* memory)
	{
		core::HeapFreeAligned(0xB6, memory);
	}

	// FUNCTION: ENGINE 0x10459220
	void* __stdcall Unknown10459220(unsigned int size, unsigned int alignment)
	{
		return core::HeapAllocAligned(0xB6, size, alignment);
	}

	// FUNCTION: ENGINE 0x10459240
	void Unknown10459240(void* destination, void** source)
	{
		if (destination != 0)
		{
			*static_cast<void**>(destination) = *source;
		}
	}

	// FUNCTION: ENGINE 0x10459260
	void Unknown10459260(void* destination, void** source)
	{
		if (destination != 0)
		{
			*static_cast<void**>(destination) = *source;
		}
	}

	struct Unknown1045A360
	{
		bool Push(void** value);
		bool PushSecond(void** value);

		void* unknown0;  // 0
		void** current;  // 4
		void** end;  // 8
	};

	// FUNCTION: ENGINE 0x1045A360
	bool Unknown1045A360::Push(void** value)
	{
		if (current < end)
		{
			void** slot = current;
			current++;
			if (slot != 0)
			{
				*slot = *value;
			}
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x1045A390
	bool Unknown1045A360::PushSecond(void** value)
	{
		if (current < end)
		{
			void** slot = current;
			current++;
			if (slot != 0)
			{
				*slot = *value;
			}
			return true;
		}
		return false;
	}

	struct Unknown1045A3E0
	{
		bool AllocateHeap(unsigned int count);

		void* data;  // 0
		unsigned int* begin;  // 4
		unsigned int* end;  // 8
	};

	// FUNCTION: ENGINE 0x1045A3E0
	bool Unknown1045A3E0::AllocateHeap(unsigned int count)
	{
		if (count != 0)
		{
			unsigned int* elements = static_cast<unsigned int*>(core::HeapAllocAligned(0xB6, count * 4, 0x10));
			data = elements;
			if (elements != 0)
			{
				end = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(elements) + count * 4);
				begin = elements;
				return true;
			}
		}
		else
		{
			data = 0;
		}
		begin = 0;
		end = 0;
		return false;
	}

	struct Unknown1045A450
	{
		bool AllocateHeap(unsigned int count);

		void* data;  // 0
		unsigned int* begin;  // 4
		unsigned int* end;  // 8
	};

	// FUNCTION: ENGINE 0x1045A450
	bool Unknown1045A450::AllocateHeap(unsigned int count)
	{
		if (count != 0)
		{
			unsigned int* elements = static_cast<unsigned int*>(core::HeapAllocAligned(0xB6, count * 4, 0x10));
			data = elements;
			if (elements != 0)
			{
				end = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(elements) + count * 4);
				begin = elements;
				return true;
			}
		}
		else
		{
			data = 0;
		}
		begin = 0;
		end = 0;
		return false;
	}

	// FUNCTION: ENGINE 0x105CCB50
	void* Unknown105CCB50()
	{
		return om::Allocate(Unknown105CC3F0(), 0x40, 8);
	}

	// FUNCTION: ENGINE 0x105CCF30
	void* __stdcall Unknown105CCF30(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) - 4;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105CCF50
	void* __stdcall Unknown105CCF50(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) + 4;
		}
		return 0;
	}

	struct Unknown105CCF70
	{
		Unknown105CCF70();

		unsigned int unknown0;
		unsigned int unknown4;
	};

	// FUNCTION: ENGINE 0x105CCF70
	Unknown105CCF70::Unknown105CCF70()
	{
		unknown0 = 0;
		unknown4 = 0;
	}

	// FUNCTION: ENGINE 0x105CD490
	bool Unknown105CD490(BinaryStream* stream, float value)
	{
		return om::WriteBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x105CE190
	bool Unknown105CE190(BinaryStream* stream, audio::Mix* value)
	{
		MetaTypeBase*& cache = ClassTypeCache<audio::Mix>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(audio::Mix));
		}
		return cache->ReadBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x105CE1C0
	bool Unknown105CE1C0(BinaryStream* stream, audio::Mix* value)
	{
		MetaTypeBase*& cache = ClassTypeCache<audio::Mix>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(audio::Mix));
		}
		return cache->WriteBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x105CE1F0
	bool Unknown105CE1F0(const TextValue* text, audio::Mix** value)
	{
		MetaTypeBase*& cache = ClassTypeCache<audio::Mix>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(audio::Mix));
		}
		return cache->ReadText(text, value);
	}

	// FUNCTION: ENGINE 0x105CE220
	void Unknown105CE220(TextValue* text, audio::Mix** value)
	{
		MetaTypeBase*& cache = ClassTypeCache<audio::Mix>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(audio::Mix));
		}
		cache->WriteText(text, value);
	}

	// FUNCTION: ENGINE 0x105CE250
	bool Unknown105CE250(BinaryStream* stream, audio::MixStrip* value)
	{
		MetaTypeBase*& cache = ClassTypeCache<audio::MixStrip>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(audio::MixStrip));
		}
		return cache->ReadBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x105CE280
	bool Unknown105CE280(BinaryStream* stream, audio::MixStrip* value)
	{
		MetaTypeBase*& cache = ClassTypeCache<audio::MixStrip>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(audio::MixStrip));
		}
		return cache->WriteBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x105CE2B0
	bool Unknown105CE2B0(const TextValue* text, audio::MixStrip** value)
	{
		MetaTypeBase*& cache = ClassTypeCache<audio::MixStrip>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(audio::MixStrip));
		}
		return cache->ReadText(text, value);
	}

	// FUNCTION: ENGINE 0x105CE2E0
	void Unknown105CE2E0(TextValue* text, audio::MixStrip** value)
	{
		MetaTypeBase*& cache = ClassTypeCache<audio::MixStrip>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(audio::MixStrip));
		}
		cache->WriteText(text, value);
	}

	struct Unknown10457510
	{
		Unknown10457510* SetAll(unsigned char first, unsigned char second, unsigned int third, float fourth, float fifth);

		unsigned char first;  // 0
		unsigned char second;  // 1
		unsigned char third;  // 2
		char unknown3;
		unsigned int fourth;  // 4
		float fifth;  // 8
		float sixth;  // 0xC
	};

	// FUNCTION: ENGINE 0x10457510
	Unknown10457510* Unknown10457510::SetAll(unsigned char newFirst, unsigned char newSecond, unsigned int newThird, float newFourth, float newFifth)
	{
		first = newFirst;
		fifth = newFourth;
		second = newSecond;
		third = 0;
		fourth = newThird;
		sixth = newFifth;
		return this;
	}

	struct Unknown105CE800Target
	{
		virtual ~Unknown105CE800Target();
	};

	struct Unknown105CE800 : GarbageList
	{
		void RemoveValue(void* value);
	};

	// FUNCTION: ENGINE 0x105CE800
	void Unknown105CE800::RemoveValue(void* value)
	{
		Remove(value != 0 ? reinterpret_cast<GarbageLink*>(static_cast<char*>(value) + 4) : 0);
		if (value != 0)
		{
			delete static_cast<Unknown105CE800Target*>(value);
		}
	}
}

namespace om
{
	// FUNCTION: ENGINE 0x105CCA90
	template MetaClassBase* GetCachedClass<unsigned int>();
	// FUNCTION: ENGINE 0x105CCAB0
	template MetaClassBase* GetCachedClass<Name<CaseSensitive64BitKey>>();
	// FUNCTION: ENGINE 0x105CCCA0
	template MetaClassBase* GetCachedClass<audio::Mix>();
	// FUNCTION: ENGINE 0x105CCCE0
	template MetaClassBase* GetCachedClass<audio::MixStrip>();
	// FUNCTION: ENGINE 0x105CCD60
	template MetaClassBase* GetRegisteredClass<audio::Mix>();
	// FUNCTION: ENGINE 0x105CCD80
	template MetaClassBase* GetRegisteredClass<audio::MixStrip>();
}

namespace om
{
	// FUNCTION: ENGINE 0x105CE380
	template audio::MixStrip* TreeHead::FindByClassName<audio::MixStrip>(const ClassName*);
	// FUNCTION: ENGINE 0x105CE830
	template bool TreeHead::InsertByClassName<audio::MixStrip>(audio::MixStrip*);

	// The order of a name and the name of a strip
	// FUNCTION: ENGINE 0x105CE000
	int CompareNameToStrip(const ClassName* name, audio::MixStrip* strip)
	{
		return CompareNames(*name, strip->name);
	}
}

namespace audio
{
	// FUNCTION: ENGINE 0x105CE040
	void Mix::RemoveStripFromTree(MixStrip* strip)
	{
		stripsByName.Erase(strip != 0 ? &strip->node : 0);
	}

	// FUNCTION: ENGINE 0x105CE070
	void MixStrip::SetSolo(bool newSolo)
	{
		if (newSolo != solo)
		{
			solo = newSolo;
			if (newSolo)
			{
				Unknown105CCBD0();
			}
			else
			{
				Unknown105CCC00();
			}
		}
	}

	// FUNCTION: ENGINE 0x105CEE60
	MixStrip* Mix::FindStrip(const om::ClassName* name)
	{
		return stripsByName.FindByClassName<MixStrip>(name);
	}

	// FUNCTION: ENGINE 0x105CF7B0
	bool Mix::InsertStrip(MixStrip* strip)
	{
		return stripsByName.InsertByClassName<MixStrip>(strip);
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x103930B0
// FUNCTION: ENGINE 0x105CC830
// FUNCTION: ENGINE 0x105CC850
// FUNCTION: ENGINE 0x105CC870
// FUNCTION: ENGINE 0x105CC890
// FUNCTION: ENGINE 0x105CC8B0
// FUNCTION: ENGINE 0x105CC8D0
// FUNCTION: ENGINE 0x105CC8F0
// FUNCTION: ENGINE 0x105CC910
// FUNCTION: ENGINE 0x105CCAD0
// FUNCTION: ENGINE 0x105CCDA0
// FUNCTION: ENGINE 0x105CCDF0
// FUNCTION: ENGINE 0x105CD2D0
// FUNCTION: ENGINE 0x105CD2E0
// FUNCTION: ENGINE 0x105CD350
// FUNCTION: ENGINE 0x105CD640
// FUNCTION: ENGINE 0x105CD670
// FUNCTION: ENGINE 0x105CD6A0
// FUNCTION: ENGINE 0x105CD6D0
// FUNCTION: ENGINE 0x105CD700
// FUNCTION: ENGINE 0x105CD730
// FUNCTION: ENGINE 0x105CD760
// FUNCTION: ENGINE 0x105CD790
// FUNCTION: ENGINE 0x105CD7C0
// FUNCTION: ENGINE 0x105CD7F0
// FUNCTION: ENGINE 0x105CD820
// FUNCTION: ENGINE 0x105CD850
// FUNCTION: ENGINE 0x105CDF10
// FUNCTION: ENGINE 0x105CDF50
// FUNCTION: ENGINE 0x105CDF70
// FUNCTION: ENGINE 0x105CDF90
// FUNCTION: ENGINE 0x105CEDA0
// FUNCTION: ENGINE 0x105CEDD0
// FUNCTION: ENGINE 0x105CEE00
// FUNCTION: ENGINE 0x105CEE30
