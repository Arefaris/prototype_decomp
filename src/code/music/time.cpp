// The music library's time types (0x105D2760 - 0x105DBFF0): the value types music::Time, TimeSignature,
// FollowAction and Fade and their om reflection (template instances of the om library).
#include "code/music/time.h"
#include "code/om/delegate.h"
#include "code/om/metaclass.h"
#include "code/om/metaenum.h"
#include "code/om/metamethod.h"
#include "code/om/invoke.h"
#include "code/om/metaproperty.h"
#include "code/om/reflection.h"
#include "code/om/classtypecache.h"

#pragma warning(disable: 4661)

namespace music
{
	// FUNCTION: ENGINE 0x105D2780
	void Time::SetBar(unsigned int newBar)
	{
		bar = newBar;
	}

	// FUNCTION: ENGINE 0x105D2790
	unsigned int Time::GetBar() const
	{
		return bar;
	}

	// FUNCTION: ENGINE 0x105D27A0
	void Time::SetBeat(unsigned int newBeat)
	{
		beat = newBeat;
	}

	// FUNCTION: ENGINE 0x105D27B0
	unsigned int Time::GetBeat() const
	{
		return beat;
	}

	// FUNCTION: ENGINE 0x105D27C0
	void Time::SetNote(unsigned int newNote)
	{
		note = newNote;
	}

	// FUNCTION: ENGINE 0x105D27D0
	unsigned int Time::GetNote() const
	{
		return note;
	}

	// FUNCTION: ENGINE 0x105D27E0
	void Time::SetMilliseconds(unsigned int newMilliseconds)
	{
		milliseconds = newMilliseconds;
	}

	// FUNCTION: ENGINE 0x105D27F0
	unsigned int Time::GetMilliseconds() const
	{
		return milliseconds;
	}

	// FUNCTION: ENGINE 0x105D2800
	void Time::SetIsInMilliseconds(bool newIsInMilliseconds)
	{
		isInMilliseconds = newIsInMilliseconds;
	}

	// FUNCTION: ENGINE 0x105D2810
	bool Time::GetIsInMilliseconds() const
	{
		return isInMilliseconds;
	}

	// FUNCTION: ENGINE 0x105D2820
	const unsigned int& TimeSignature::GetNumerator() const
	{
		return numerator;
	}

	// FUNCTION: ENGINE 0x105D2830
	const FollowAction::Type& FollowAction::GetType() const
	{
		return type;
	}

	// FUNCTION: ENGINE 0x105D72F0
	void TimeSignature::SetNumerator(const unsigned int& newNumerator)
	{
		numerator = newNumerator;
	}

	// FUNCTION: ENGINE 0x105D7300
	const unsigned int& TimeSignature::GetDenominator() const
	{
		return denominator;
	}

	// FUNCTION: ENGINE 0x105D7310
	void TimeSignature::SetDenominator(const unsigned int& newDenominator)
	{
		denominator = newDenominator;
	}

	// FUNCTION: ENGINE 0x105D7320
	void FollowAction::SetType(const Type& newType)
	{
		type = newType;
	}

	// FUNCTION: ENGINE 0x105D7330
	const Time& Fade::GetStart() const
	{
		return start;
	}

	// FUNCTION: ENGINE 0x105D7340
	void Fade::SetStart(const Time& newStart)
	{
		start = newStart;
	}

	// FUNCTION: ENGINE 0x105D7370
	const Time& Fade::GetLength() const
	{
		return length;
	}

	// FUNCTION: ENGINE 0x105D7380
	void Fade::SetLength(const Time& newLength)
	{
		length = newLength;
	}

	// FUNCTION: ENGINE 0x105D73B0
	TimeSignature::TimeSignature(unsigned int newNumerator, unsigned int newDenominator) :
		numerator(newNumerator),
		denominator(newDenominator)
	{
	}

	// FUNCTION: ENGINE 0x105D73D0
	FollowAction::FollowAction(Type newType) :
		type(newType)
	{
	}

	// FUNCTION: ENGINE 0x105D8F80
	inline void Time::operator delete(void* memory)
	{
		om::Release(memory, sizeof(Time), __alignof(Time));
	}

	// FUNCTION: ENGINE 0x105D87A0
	const char* Time::AllocationTag()
	{
		return "";
	}
}

namespace om
{

	// FUNCTION: ENGINE 0x105D8800
	template const char* Garbage<music::Time>::AllocationTag();
	// FUNCTION: ENGINE 0x105D8F40
	template void* Garbage<music::Time>::operator new(size_t);
	// FUNCTION: ENGINE 0x10479410
	template MetaMethod1Base<void, const unsigned int&>* MetaProperty<const unsigned int&>::GetSetter();
	// FUNCTION: ENGINE 0x104951A0
	template MetaMethod1Base<void, const music::Time&>* MetaProperty<const music::Time&>::GetSetter();
	// FUNCTION: ENGINE 0x104CC0D0
	template MetaMethod0Base<const unsigned int&>* MetaProperty<const unsigned int&>::GetGetter();
	// FUNCTION: ENGINE 0x104FAC40
	template MetaMethod1Base<void, const music::FollowAction::Type&>* MetaProperty<const music::FollowAction::Type&>::GetSetter();
	// FUNCTION: ENGINE 0x104FAC50
	template MetaMethod0Base<const music::Time&>* MetaProperty<const music::Time&>::GetGetter();
	// FUNCTION: ENGINE 0x10565990
	template MetaMethod0Base<const music::FollowAction::Type&>* MetaProperty<const music::FollowAction::Type&>::GetGetter();
	// FUNCTION: ENGINE 0x105CCF00
	template MetaMethod0Base<const unsigned int&>::~MetaMethod0Base();
	// FUNCTION: ENGINE 0x105D73E0
	template MetaClass<music::Time>::MetaClass(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D7410
	template const type_info* MetaClass<music::Time>::GetType();
	// FUNCTION: ENGINE 0x105D7420
	template MetaClass<music::TimeSignature>::MetaClass(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D7450
	template const type_info* MetaClass<music::TimeSignature>::GetType();
	// FUNCTION: ENGINE 0x105D7460
	template MetaClass<music::FollowAction>::MetaClass(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D7490
	template const type_info* MetaClass<music::FollowAction>::GetType();
	// FUNCTION: ENGINE 0x105D74A0
	template MetaEnum<music::FollowAction::Type>::MetaEnum(const ClassName&);
	// FUNCTION: ENGINE 0x105D74C0
	template const type_info* MetaEnum<music::FollowAction::Type>::GetType();
	// FUNCTION: ENGINE 0x105D74D0
	template MetaEnum<music::FollowAction::Type>::~MetaEnum();
	// FUNCTION: ENGINE 0x105D74E0
	template bool MetaEnum<music::FollowAction::Type>::WriteBinary(BinaryStream*, const void*);
	// FUNCTION: ENGINE 0x105D7500
	template void MetaEnum<music::FollowAction::Type>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D7520
	template MetaClass<music::Fade>::MetaClass(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D7550
	template const type_info* MetaClass<music::Fade>::GetType();
	// FUNCTION: ENGINE 0x105D7600
	template MetaClass<music::Time>::~MetaClass();
	// FUNCTION: ENGINE 0x105D7610
	template MetaClass<music::TimeSignature>::~MetaClass();
	// FUNCTION: ENGINE 0x105D7620
	template MetaClass<music::FollowAction>::~MetaClass();
	// FUNCTION: ENGINE 0x105D7630
	template MetaClass<music::Fade>::~MetaClass();
	// FUNCTION: ENGINE 0x105D7640
	template void MetaClass<music::Time>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D7660
	template void MetaClass<music::TimeSignature>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D7680
	template void MetaClass<music::FollowAction>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D76A0
	template void MetaClass<music::Fade>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D7710
	template const char* MetaClass<music::Time>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7720
	template const char* MetaClass<music::TimeSignature>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7730
	template const char* MetaClass<music::FollowAction>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7740
	template const char* MetaEnum<music::FollowAction::Type>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7750
	template const char* MetaClass<music::Fade>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7760
	template MetaProperty<const unsigned int&>::MetaProperty(MetaTypeBase*, MetaClassBase*, const ClassName&, MetaMethod1Base<void, const unsigned int&>*, MetaMethod0Base<const unsigned int&>*, unsigned int);
	// FUNCTION: ENGINE 0x105D77A0
	template const type_info* MetaProperty<const unsigned int&>::GetValueType();
	// FUNCTION: ENGINE 0x105D77B0
	template MetaProperty<const music::FollowAction::Type&>::MetaProperty(MetaTypeBase*, MetaClassBase*, const ClassName&, MetaMethod1Base<void, const music::FollowAction::Type&>*, MetaMethod0Base<const music::FollowAction::Type&>*, unsigned int);
	// FUNCTION: ENGINE 0x105D77F0
	template const type_info* MetaProperty<const music::FollowAction::Type&>::GetValueType();
	// FUNCTION: ENGINE 0x105D7800
	template MetaProperty<const music::Time&>::MetaProperty(MetaTypeBase*, MetaClassBase*, const ClassName&, MetaMethod1Base<void, const music::Time&>*, MetaMethod0Base<const music::Time&>*, unsigned int);
	// FUNCTION: ENGINE 0x105D7840
	template const type_info* MetaProperty<const music::Time&>::GetValueType();
	// FUNCTION: ENGINE 0x105D7850
	template MetaMethod0Base<const music::Time&>::~MetaMethod0Base();
	// FUNCTION: ENGINE 0x105D7860
	template MetaMethod0Base<const music::FollowAction::Type&>::~MetaMethod0Base();
	// FUNCTION: ENGINE 0x105D7870
	template MetaMethod1Base<void, const unsigned int&>::~MetaMethod1Base();
	// FUNCTION: ENGINE 0x105D7880
	template MetaMethod1Base<void, const music::Time&>::~MetaMethod1Base();
	// FUNCTION: ENGINE 0x105D7890
	template MetaMethod1Base<void, const music::FollowAction::Type&>::~MetaMethod1Base();
	// FUNCTION: ENGINE 0x105D78B0
	template MetaProperty<const unsigned int&>::~MetaProperty();
	// FUNCTION: ENGINE 0x105D78C0
	template MetaProperty<const music::Time&>::~MetaProperty();
	// FUNCTION: ENGINE 0x105D78D0
	template MetaProperty<const music::FollowAction::Type&>::~MetaProperty();
	// FUNCTION: ENGINE 0x105D78E0
	template MetaMethod1Base<void, const unsigned int&>::MetaMethod1Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105D7900
	template MetaMethod0Base<const unsigned int&>::MetaMethod0Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105D7920
	template void MetaProperty<const unsigned int&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D7940
	template MetaMethod1Base<void, const music::FollowAction::Type&>::MetaMethod1Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105D7960
	template MetaMethod0Base<const music::FollowAction::Type&>::MetaMethod0Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105D7980
	template void MetaProperty<const music::Time&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D79A0
	template MetaMethod1Base<void, const music::Time&>::MetaMethod1Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105D79C0
	template MetaMethod0Base<const music::Time&>::MetaMethod0Base(MetaClassBase*, const ClassName&);
	// FUNCTION: ENGINE 0x105D79E0
	template void MetaProperty<const music::FollowAction::Type&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D7AE0
	template const char* MetaMethod1<music::Time, music::Time, void, unsigned int>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7AF0
	template const char* MetaMethod1<music::Time, music::Time, void, bool>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B00
	template const char* MetaMethod0Const<music::Time, music::Time, unsigned int>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B10
	template const char* MetaMethod0Const<music::Time, music::Time, bool>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B20
	template const char* MetaMethod1<music::TimeSignature, music::TimeSignature, void, const unsigned int&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B30
	template const char* MetaMethod0Const<music::TimeSignature, music::TimeSignature, const unsigned int&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B40
	template const char* MetaProperty<const unsigned int&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B50
	template const char* MetaMethod1<music::FollowAction, music::FollowAction, void, const music::FollowAction::Type&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B60
	template const char* MetaMethod0Const<music::FollowAction, music::FollowAction, const music::FollowAction::Type&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B70
	template const char* MetaProperty<const music::FollowAction::Type&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B80
	template const char* MetaMethod1<music::Fade, music::Fade, void, const music::Time&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7B90
	template const char* MetaMethod0Const<music::Fade, music::Fade, const music::Time&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7BA0
	template const char* MetaProperty<const music::Time&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7C50
	template bool ReadBinary<music::FollowAction::Type>(BinaryStream*, music::FollowAction::Type*);
	// FUNCTION: ENGINE 0x105D7C80
	template bool WriteBinary<music::FollowAction::Type>(BinaryStream*, const music::FollowAction::Type&);
	// FUNCTION: ENGINE 0x105D7CB0
	template bool ReadBinary<music::Time>(BinaryStream*, music::Time*);
	// FUNCTION: ENGINE 0x105D7CE0
	template bool WriteBinary<music::Time>(BinaryStream*, const music::Time&);
	// FUNCTION: ENGINE 0x105D7D10
	template const char* DelegateMetaProperty<const unsigned int&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7D20
	template const char* DelegateMetaProperty<const music::FollowAction::Type&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7D30
	template const char* DelegateMetaProperty<const music::Time&>::AllocationTag();
	// FUNCTION: ENGINE 0x105D7D40
	template bool ReadText<music::FollowAction::Type>(const TextValue*, music::FollowAction::Type*);
	// FUNCTION: ENGINE 0x105D7D70
	template void WriteText<music::FollowAction::Type>(TextValue*, const music::FollowAction::Type&);
	// FUNCTION: ENGINE 0x105D7DA0
	template bool ReadText<music::Time>(const TextValue*, music::Time*);
	// FUNCTION: ENGINE 0x105D7DD0
	template void WriteText<music::Time>(TextValue*, const music::Time&);
	// FUNCTION: ENGINE 0x105D7E20
	template int MetaClass<music::Time>::Slot5();
	// FUNCTION: ENGINE 0x105D7E30
	template void MetaClass<music::Time>::Slot6(void*);
	// FUNCTION: ENGINE 0x105D7E60
	template int MetaClass<music::TimeSignature>::Slot5();
	// FUNCTION: ENGINE 0x105D7E70
	template void MetaClass<music::TimeSignature>::Slot6(void*);
	// FUNCTION: ENGINE 0x105D7EA0
	template int MetaClass<music::FollowAction>::Slot5();
	// FUNCTION: ENGINE 0x105D7EB0
	template void MetaClass<music::FollowAction>::Slot6(void*);
	// FUNCTION: ENGINE 0x105D7ED0
	template bool MetaEnum<music::FollowAction::Type>::ReadBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105D7EF0
	template int MetaEnum<music::FollowAction::Type>::Slot5();
	// FUNCTION: ENGINE 0x105D7F00
	template void MetaEnum<music::FollowAction::Type>::Slot6(void*);
	// FUNCTION: ENGINE 0x105D7F30
	template int MetaClass<music::Fade>::Slot5();
	// FUNCTION: ENGINE 0x105D7F40
	template void MetaClass<music::Fade>::Slot6(void*);
	// FUNCTION: ENGINE 0x105D7F80
	template void* MetaClass<music::Time>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D7FA0
	template void* MetaClass<music::TimeSignature>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D7FC0
	template void* MetaClass<music::FollowAction>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D7FE0
	template void* MetaEnum<music::FollowAction::Type>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8000
	template void* MetaClass<music::Fade>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D80E0
	template void* MetaMethod1<music::Time, music::Time, void, unsigned int>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8100
	template MetaMethod1<music::Time, music::Time, void, unsigned int>::MetaMethod1(MetaClassBase*, const ClassName&, void (music::Time::*)(unsigned int));
	// FUNCTION: ENGINE 0x105D8130
	template void MetaMethod1<music::Time, music::Time, void, unsigned int>::Call(void*, unsigned int);
	// FUNCTION: ENGINE 0x105D8150
	template MetaMethod1<music::Time, music::Time, void, unsigned int>::~MetaMethod1();
	// FUNCTION: ENGINE 0x105D8160
	template void MetaMethod1<music::Time, music::Time, void, unsigned int>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8180
	template void* MetaMethod1<music::Time, music::Time, void, bool>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D81A0
	template MetaMethod1<music::Time, music::Time, void, bool>::MetaMethod1(MetaClassBase*, const ClassName&, void (music::Time::*)(bool));
	// FUNCTION: ENGINE 0x105D81D0
	template void MetaMethod1<music::Time, music::Time, void, bool>::Call(void*, bool);
	// FUNCTION: ENGINE 0x105D81F0
	template MetaMethod1<music::Time, music::Time, void, bool>::~MetaMethod1();
	// FUNCTION: ENGINE 0x105D8200
	template void MetaMethod1<music::Time, music::Time, void, bool>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8220
	template void* MetaMethod0Const<music::Time, music::Time, unsigned int>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8240
	template MetaMethod0Const<music::Time, music::Time, unsigned int>::MetaMethod0Const(MetaClassBase*, const ClassName&, unsigned int (music::Time::*)() const);
	// FUNCTION: ENGINE 0x105D8270
	template unsigned int MetaMethod0Const<music::Time, music::Time, unsigned int>::Call(void*);
	// FUNCTION: ENGINE 0x105D8280
	template MetaMethod0Const<music::Time, music::Time, unsigned int>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x105D8290
	template void MetaMethod0Const<music::Time, music::Time, unsigned int>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8350
	template void* MetaMethod0Const<music::Time, music::Time, bool>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8370
	template MetaMethod0Const<music::Time, music::Time, bool>::MetaMethod0Const(MetaClassBase*, const ClassName&, bool (music::Time::*)() const);
	// FUNCTION: ENGINE 0x105D83A0
	template bool MetaMethod0Const<music::Time, music::Time, bool>::Call(void*);
	// FUNCTION: ENGINE 0x105D83B0
	template MetaMethod0Const<music::Time, music::Time, bool>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x105D83C0
	template void MetaMethod0Const<music::Time, music::Time, bool>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D83E0
	template void* MetaMethod1<music::TimeSignature, music::TimeSignature, void, const unsigned int&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8400
	template MetaMethod1<music::TimeSignature, music::TimeSignature, void, const unsigned int&>::MetaMethod1(MetaClassBase*, const ClassName&, void (music::TimeSignature::*)(const unsigned int&));
	// FUNCTION: ENGINE 0x105D8430
	template void MetaMethod1<music::TimeSignature, music::TimeSignature, void, const unsigned int&>::Call(void*, const unsigned int&);
	// FUNCTION: ENGINE 0x105D8450
	template MetaMethod1<music::TimeSignature, music::TimeSignature, void, const unsigned int&>::~MetaMethod1();
	// FUNCTION: ENGINE 0x105D8460
	template void MetaMethod1<music::TimeSignature, music::TimeSignature, void, const unsigned int&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8490
	template void* MetaMethod0Const<music::TimeSignature, music::TimeSignature, const unsigned int&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D84B0
	template MetaMethod0Const<music::TimeSignature, music::TimeSignature, const unsigned int&>::MetaMethod0Const(MetaClassBase*, const ClassName&, const unsigned int& (music::TimeSignature::*)() const);
	// FUNCTION: ENGINE 0x105D84E0
	template const unsigned int& MetaMethod0Const<music::TimeSignature, music::TimeSignature, const unsigned int&>::Call(void*);
	// FUNCTION: ENGINE 0x105D84F0
	template MetaMethod0Const<music::TimeSignature, music::TimeSignature, const unsigned int&>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x105D8500
	template void MetaMethod0Const<music::TimeSignature, music::TimeSignature, const unsigned int&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D85D0
	template void* MetaProperty<const unsigned int&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D85F0
	template void* MetaMethod1<music::FollowAction, music::FollowAction, void, const music::FollowAction::Type&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8610
	template MetaMethod1<music::FollowAction, music::FollowAction, void, const music::FollowAction::Type&>::MetaMethod1(MetaClassBase*, const ClassName&, void (music::FollowAction::*)(const music::FollowAction::Type&));
	// FUNCTION: ENGINE 0x105D8640
	template void MetaMethod1<music::FollowAction, music::FollowAction, void, const music::FollowAction::Type&>::Call(void*, const music::FollowAction::Type&);
	// FUNCTION: ENGINE 0x105D8660
	template MetaMethod1<music::FollowAction, music::FollowAction, void, const music::FollowAction::Type&>::~MetaMethod1();
	// FUNCTION: ENGINE 0x105D8670
	template void MetaMethod1<music::FollowAction, music::FollowAction, void, const music::FollowAction::Type&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8480
	template const char* Garbage<unsigned int>::AllocationTag();
	// FUNCTION: ENGINE 0x105D86A0
	template void* MetaMethod0Const<music::FollowAction, music::FollowAction, const music::FollowAction::Type&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D86C0
	template MetaMethod0Const<music::FollowAction, music::FollowAction, const music::FollowAction::Type&>::MetaMethod0Const(MetaClassBase*, const ClassName&, const music::FollowAction::Type& (music::FollowAction::*)() const);
	// FUNCTION: ENGINE 0x105D86F0
	template const music::FollowAction::Type& MetaMethod0Const<music::FollowAction, music::FollowAction, const music::FollowAction::Type&>::Call(void*);
	// FUNCTION: ENGINE 0x105D8700
	template MetaMethod0Const<music::FollowAction, music::FollowAction, const music::FollowAction::Type&>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x105D8710
	template void MetaMethod0Const<music::FollowAction, music::FollowAction, const music::FollowAction::Type&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8730
	template void* MetaProperty<const music::FollowAction::Type&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8750
	template void* MetaMethod1<music::Fade, music::Fade, void, const music::Time&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8770
	template MetaMethod1<music::Fade, music::Fade, void, const music::Time&>::MetaMethod1(MetaClassBase*, const ClassName&, void (music::Fade::*)(const music::Time&));
	// FUNCTION: ENGINE 0x105D87B0
	template void MetaMethod1<music::Fade, music::Fade, void, const music::Time&>::Call(void*, const music::Time&);
	// FUNCTION: ENGINE 0x105D87D0
	template MetaMethod1<music::Fade, music::Fade, void, const music::Time&>::~MetaMethod1();
	// FUNCTION: ENGINE 0x105D87E0
	template void MetaMethod1<music::Fade, music::Fade, void, const music::Time&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8690
	template const char* Garbage<music::FollowAction::Type>::AllocationTag();
	// FUNCTION: ENGINE 0x105D8830
	template void* MetaMethod0Const<music::Fade, music::Fade, const music::Time&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8850
	template MetaMethod0Const<music::Fade, music::Fade, const music::Time&>::MetaMethod0Const(MetaClassBase*, const ClassName&, const music::Time& (music::Fade::*)() const);
	// FUNCTION: ENGINE 0x105D8880
	template const music::Time& MetaMethod0Const<music::Fade, music::Fade, const music::Time&>::Call(void*);
	// FUNCTION: ENGINE 0x105D8890
	template MetaMethod0Const<music::Fade, music::Fade, const music::Time&>::~MetaMethod0Const();
	// FUNCTION: ENGINE 0x105D88A0
	template void MetaMethod0Const<music::Fade, music::Fade, const music::Time&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D88C0
	template void* MetaProperty<const music::Time&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8BB0
	template bool MetaProperty<const unsigned int&>::SetText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x105D8C40
	template void MetaProperty<const unsigned int&>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x105D8CB0
	template bool MetaProperty<const unsigned int&>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105D8CF0
	template bool MetaProperty<const unsigned int&>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105D8DE0
	template void* DelegateMetaProperty<const unsigned int&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8E00
	template void* DelegateMetaProperty<const music::FollowAction::Type&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8E20
	template void* DelegateMetaProperty<const music::Time&>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8E60
	template Garbage<unsigned int>::Garbage(unsigned int*);
	// FUNCTION: ENGINE 0x105D8E80
	template Garbage<unsigned int>::~Garbage();
	// FUNCTION: ENGINE 0x105D8EA0
	template void Garbage<unsigned int>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8E40
	template void* Garbage<unsigned int>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8EE0
	template Garbage<music::FollowAction::Type>::Garbage(music::FollowAction::Type*);
	// FUNCTION: ENGINE 0x105D8F00
	template Garbage<music::FollowAction::Type>::~Garbage();
	// FUNCTION: ENGINE 0x105D8F20
	template void Garbage<music::FollowAction::Type>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8EC0
	template void* Garbage<music::FollowAction::Type>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D8F60
	template Garbage<music::Time>::Garbage(music::Time*);
	// FUNCTION: ENGINE 0x105D8FA0
	template Garbage<music::Time>::~Garbage();
	// FUNCTION: ENGINE 0x105D8FD0
	template void Garbage<music::Time>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D8FF0
	template DelegateProperty<music::FollowAction::Type>::DelegateProperty();
	// FUNCTION: ENGINE 0x105D9000
	template MetaTypeBase* DelegateProperty<music::FollowAction::Type>::GetMetaType();
	// FUNCTION: ENGINE 0x105D9010
	template DelegateProperty<music::FollowAction::Type>::~DelegateProperty();
	// FUNCTION: ENGINE 0x105D9020
	template DelegateProperty<music::Time>::DelegateProperty();
	// FUNCTION: ENGINE 0x105D9030
	template MetaTypeBase* DelegateProperty<music::Time>::GetMetaType();
	// FUNCTION: ENGINE 0x105D9040
	template DelegateProperty<music::Time>::~DelegateProperty();
	// FUNCTION: ENGINE 0x105D9ED0
	template music::FollowAction::Type* GarbageList::Hold<music::FollowAction::Type>(music::FollowAction::Type*);
	// FUNCTION: ENGINE 0x105D9F20
	template music::Time* GarbageList::Hold<music::Time>(music::Time*);
	// FUNCTION: ENGINE 0x105D9210
	template void MetaClass<music::Time>::Create(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D92D0
	template void MetaClass<music::TimeSignature>::Create(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D9390
	template void MetaClass<music::FollowAction>::Create(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D9450
	template void MetaEnum<music::FollowAction::Type>::Create(const ClassName&);
	// FUNCTION: ENGINE 0x105D94B0
	template void MetaEnum<music::FollowAction::Type>::ReleaseType();
	// FUNCTION: ENGINE 0x105D94E0
	template void MetaEnum<music::FollowAction::Type>::WriteText(TextValue*, const void*);
	// FUNCTION: ENGINE 0x105D94F0
	template void MetaClass<music::Fade>::Create(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D95B0
	template MetaMethod1<music::Time, music::Time, void, unsigned int>* MetaMethod1<music::Time, music::Time, void, unsigned int>::Create(MetaClassBase*, const ClassName&, void (music::Time::*)(unsigned int));
	// FUNCTION: ENGINE 0x105D95F0
	template MetaMethod0Const<music::Time, music::Time, unsigned int>* MetaMethod0Const<music::Time, music::Time, unsigned int>::Create(MetaClassBase*, const ClassName&, unsigned int (music::Time::*)() const);
	// FUNCTION: ENGINE 0x105D9680
	template MetaMethod1<music::Time, music::Time, void, bool>* MetaMethod1<music::Time, music::Time, void, bool>::Create(MetaClassBase*, const ClassName&, void (music::Time::*)(bool));
	// FUNCTION: ENGINE 0x105D96C0
	template MetaMethod0Const<music::Time, music::Time, bool>* MetaMethod0Const<music::Time, music::Time, bool>::Create(MetaClassBase*, const ClassName&, bool (music::Time::*)() const);
	// FUNCTION: ENGINE 0x105D9750
	template MetaMethod1<music::TimeSignature, music::TimeSignature, void, const unsigned int&>* MetaMethod1<music::TimeSignature, music::TimeSignature, void, const unsigned int&>::Create(MetaClassBase*, const ClassName&, void (music::TimeSignature::*)(const unsigned int&));
	// FUNCTION: ENGINE 0x105D9790
	template MetaMethod0Const<music::TimeSignature, music::TimeSignature, const unsigned int&>* MetaMethod0Const<music::TimeSignature, music::TimeSignature, const unsigned int&>::Create(MetaClassBase*, const ClassName&, const unsigned int& (music::TimeSignature::*)() const);
	// FUNCTION: ENGINE 0x105D97D0
	template void MetaProperty<const unsigned int&>::Create(MetaClassBase*, const ClassName&, MetaMethod1Base<void, const unsigned int&>*, MetaMethod0Base<const unsigned int&>*, unsigned int);
	// FUNCTION: ENGINE 0x105D9830
	template MetaMethod1<music::FollowAction, music::FollowAction, void, const music::FollowAction::Type&>* MetaMethod1<music::FollowAction, music::FollowAction, void, const music::FollowAction::Type&>::Create(MetaClassBase*, const ClassName&, void (music::FollowAction::*)(const music::FollowAction::Type&));
	// FUNCTION: ENGINE 0x105D9870
	template MetaMethod0Const<music::FollowAction, music::FollowAction, const music::FollowAction::Type&>* MetaMethod0Const<music::FollowAction, music::FollowAction, const music::FollowAction::Type&>::Create(MetaClassBase*, const ClassName&, const music::FollowAction::Type& (music::FollowAction::*)() const);
	// FUNCTION: ENGINE 0x105D98B0
	template void MetaProperty<const music::FollowAction::Type&>::Create(MetaClassBase*, const ClassName&, MetaMethod1Base<void, const music::FollowAction::Type&>*, MetaMethod0Base<const music::FollowAction::Type&>*, unsigned int);
	// FUNCTION: ENGINE 0x105D9910
	template MetaMethod1<music::Fade, music::Fade, void, const music::Time&>* MetaMethod1<music::Fade, music::Fade, void, const music::Time&>::Create(MetaClassBase*, const ClassName&, void (music::Fade::*)(const music::Time&));
	// FUNCTION: ENGINE 0x105D9950
	template MetaMethod0Const<music::Fade, music::Fade, const music::Time&>* MetaMethod0Const<music::Fade, music::Fade, const music::Time&>::Create(MetaClassBase*, const ClassName&, const music::Time& (music::Fade::*)() const);
	// FUNCTION: ENGINE 0x105D9990
	template void MetaProperty<const music::Time&>::Create(MetaClassBase*, const ClassName&, MetaMethod1Base<void, const music::Time&>*, MetaMethod0Base<const music::Time&>*, unsigned int);
	// FUNCTION: ENGINE 0x105D9AC0
	template bool MetaProperty<const music::FollowAction::Type&>::SetText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x105D9B50
	template void MetaProperty<const music::FollowAction::Type&>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x105D9BE0
	template bool MetaProperty<const music::FollowAction::Type&>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105D9C40
	template bool MetaProperty<const music::FollowAction::Type&>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105D9C80
	template bool MetaProperty<const music::Time&>::SetText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x105D9D20
	template void MetaProperty<const music::Time&>::GetText(TextValue*, void*);
	// FUNCTION: ENGINE 0x105D9DD0
	template bool MetaProperty<const music::Time&>::SetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105D9E40
	template bool MetaProperty<const music::Time&>::GetBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105D9F70
	template DelegateMetaProperty<const unsigned int&>::DelegateMetaProperty(void*, MetaProperty<const unsigned int&>*);
	// FUNCTION: ENGINE 0x105D9FA0
	template void DelegateMetaProperty<const unsigned int&>::SetObject(void*);
	// FUNCTION: ENGINE 0x105D9FB0
	template void DelegateMetaProperty<const unsigned int&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D9FD0
	template DelegateMetaProperty<const unsigned int&>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x105D9FE0
	template unsigned int DelegateMetaProperty<const unsigned int&>::Get();
	// FUNCTION: ENGINE 0x105DA000
	template void DelegateMetaProperty<const unsigned int&>::Set(unsigned int);
	// FUNCTION: ENGINE 0x105DA020
	template DelegateMetaProperty<const music::FollowAction::Type&>::DelegateMetaProperty(void*, MetaProperty<const music::FollowAction::Type&>*);
	// FUNCTION: ENGINE 0x105DA050
	template void DelegateMetaProperty<const music::FollowAction::Type&>::SetObject(void*);
	// FUNCTION: ENGINE 0x105DA060
	template void DelegateMetaProperty<const music::FollowAction::Type&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105DA080
	template DelegateMetaProperty<const music::FollowAction::Type&>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x105DA090
	template music::FollowAction::Type DelegateMetaProperty<const music::FollowAction::Type&>::Get();
	// FUNCTION: ENGINE 0x105DA0B0
	template void DelegateMetaProperty<const music::FollowAction::Type&>::Set(music::FollowAction::Type);
	// FUNCTION: ENGINE 0x105DA0D0
	template DelegateMetaProperty<const music::Time&>::DelegateMetaProperty(void*, MetaProperty<const music::Time&>*);
	// FUNCTION: ENGINE 0x105DA100
	template void DelegateMetaProperty<const music::Time&>::SetObject(void*);
	// FUNCTION: ENGINE 0x105DA110
	template void DelegateMetaProperty<const music::Time&>::operator delete(void*);
	// FUNCTION: ENGINE 0x105DA130
	template DelegateMetaProperty<const music::Time&>::~DelegateMetaProperty();
	// FUNCTION: ENGINE 0x105DA140
	template music::Time DelegateMetaProperty<const music::Time&>::Get();
	// FUNCTION: ENGINE 0x105DA180
	template void DelegateMetaProperty<const music::Time&>::Set(music::Time);
	// FUNCTION: ENGINE 0x105DB630
	template bool MetaEnum<music::FollowAction::Type>::ReadText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x105DB970
	template DelegatePropertyBase* MetaProperty<const unsigned int&>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x105DB9C0
	template DelegatePropertyBase* MetaProperty<const music::FollowAction::Type&>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x105DBA10
	template DelegatePropertyBase* MetaProperty<const music::Time&>::CreateDelegate(void*);
	// FUNCTION: ENGINE 0x105DB800
	template unsigned int* ReadArgument<unsigned int>(BinaryStream*, GarbageList*);
	// FUNCTION: ENGINE 0x105DB860
	template music::FollowAction::Type* ReadArgument<music::FollowAction::Type>(BinaryStream*, GarbageList*);
	// FUNCTION: ENGINE 0x105DB8E0
	template music::Time* ReadArgument<music::Time>(BinaryStream*, GarbageList*);
	// FUNCTION: ENGINE 0x105D82B0
	template void MetaMethod0Const<music::Time, music::Time, unsigned int>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105D8530
	template void MetaMethod0Const<music::TimeSignature, music::TimeSignature, const unsigned int&>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105D99F0
	template void MetaMethod0Const<music::Time, music::Time, bool>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105DB6A0
	template void MetaMethod0Const<music::FollowAction, music::FollowAction, const music::FollowAction::Type&>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105DB750
	template void MetaMethod0Const<music::Fade, music::Fade, const music::Time&>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105DBA60
	template void MetaMethod1<music::Time, music::Time, void, unsigned int>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105DBB40
	template void MetaMethod1<music::Time, music::Time, void, bool>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105DBBF0
	template void MetaMethod1<music::TimeSignature, music::TimeSignature, void, const unsigned int&>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105DBCC0
	template void MetaMethod1<music::FollowAction, music::FollowAction, void, const music::FollowAction::Type&>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);
	// FUNCTION: ENGINE 0x105DBD90
	template void MetaMethod1<music::Fade, music::Fade, void, const music::Time&>::Invoke(void*, unsigned int, unsigned int, unsigned int, unsigned int);

	// FUNCTION: ENGINE 0x105D7560
	int Unknown105D7560()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x105D7570
	void Unknown105D7570()
	{
	}

	// FUNCTION: ENGINE 0x105D7580
	int Unknown105D7580()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x105D7590
	void Unknown105D7590()
	{
	}

	// FUNCTION: ENGINE 0x105D75A0
	int Unknown105D75A0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x105D75B0
	void Unknown105D75B0()
	{
	}

	// FUNCTION: ENGINE 0x105D75C0
	int Unknown105D75C0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x105D75D0
	void Unknown105D75D0()
	{
	}

	// FUNCTION: ENGINE 0x105D75E0
	int Unknown105D75E0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x105D75F0
	void Unknown105D75F0()
	{
	}

	// FUNCTION: ENGINE 0x104951C0
	void Unknown104951C0()
	{
	}
}

namespace om
{
	// FUNCTION: ENGINE 0x105D7C10
	template MetaClassBase* GetCachedClass<music::FollowAction::Type>();
	// FUNCTION: ENGINE 0x105D7C30
	template MetaClassBase* GetCachedClass<music::Time>();
	// FUNCTION: ENGINE 0x105D7E00
	template MetaClassBase* GetRegisteredClass<music::Time>();
	// FUNCTION: ENGINE 0x105D7E40
	template MetaClassBase* GetRegisteredClass<music::TimeSignature>();
	// FUNCTION: ENGINE 0x105D7E80
	template MetaClassBase* GetRegisteredClass<music::FollowAction>();
	// FUNCTION: ENGINE 0x105D7F10
	template MetaClassBase* GetRegisteredClass<music::Fade>();
}

namespace music
{
	// FUNCTION: ENGINE 0x105DB290
	// NONMATCHING: shrink-wrap: the engine saves the callee-saved registers before the first name hash, ours after the first lookup (96.2 %)
#ifdef NONMATCHING
	void RegisterFadeMeta()
	{
		{
			om::String text("MusicFade", false);
			om::MetaClass<Fade>::Create(om::MakeClassName(text), 0);
		}
		{
			om::String getText("GetStart", true);
			om::ClassName getName = om::MakeClassName(getText);
			om::MetaClassBase* getOwner = om::GetRegisteredClass<Fade>();
			om::String setText("SetStart", true);
			om::ClassName setName = om::MakeClassName(setText);
			om::MetaClassBase* setOwner = om::GetRegisteredClassInRegister<Fade>();
			om::String propertyText("Start", true);
			om::ClassName propertyName = om::MakeClassName(propertyText);
			om::MetaClassBase* propertyOwner = om::GetRegisteredClassInRegister<Fade>();
			om::MetaMethod0Const<Fade, Fade, const Time&>* getter = om::MetaMethod0Const<Fade, Fade, const Time&>::Create(getOwner, getName, &Fade::GetStart);
			om::MetaMethod1<Fade, Fade, void, const Time&>* setter = om::MetaMethod1<Fade, Fade, void, const Time&>::Create(setOwner, setName, &Fade::SetStart);
			om::MetaProperty<const Time&>::Create(propertyOwner, propertyName, setter, getter, 3);
		}
		{
			om::String getText("GetLength", true);
			om::ClassName getName = om::MakeClassName(getText);
			om::MetaClassBase* getOwner = om::GetRegisteredClass<Fade>();
			om::String setText("SetLength", true);
			om::ClassName setName = om::MakeClassName(setText);
			om::MetaClassBase* setOwner = om::GetRegisteredClassInRegister<Fade>();
			om::String propertyText("Length", true);
			om::ClassName propertyName = om::MakeClassName(propertyText);
			om::MetaClassBase* propertyOwner = om::GetRegisteredClassInRegister<Fade>();
			om::MetaMethod0Const<Fade, Fade, const Time&>* getter = om::MetaMethod0Const<Fade, Fade, const Time&>::Create(getOwner, getName, &Fade::GetLength);
			om::MetaMethod1<Fade, Fade, void, const Time&>* setter = om::MetaMethod1<Fade, Fade, void, const Time&>::Create(setOwner, setName, &Fade::SetLength);
			om::MetaProperty<const Time&>::Create(propertyOwner, propertyName, setter, getter, 3);
		}
	}
#endif
}

// Kept copies of the scalar deleting destructors the compiler makes for the classes of this unit (their
// annotations stand without a definition)
// FUNCTION: ENGINE 0x105D7A00
// FUNCTION: ENGINE 0x105D7A20
// FUNCTION: ENGINE 0x105D7A40
// FUNCTION: ENGINE 0x105D7A60
// FUNCTION: ENGINE 0x105D7A80
// FUNCTION: ENGINE 0x105D7AA0
// FUNCTION: ENGINE 0x105D7F50
// FUNCTION: ENGINE 0x105D8020
// FUNCTION: ENGINE 0x105D8050
// FUNCTION: ENGINE 0x105D8080
// FUNCTION: ENGINE 0x105D80B0
// FUNCTION: ENGINE 0x105D9050
// FUNCTION: ENGINE 0x105D9090
// FUNCTION: ENGINE 0x105D90D0
// FUNCTION: ENGINE 0x105D9110
// FUNCTION: ENGINE 0x105D9130
// FUNCTION: ENGINE 0x105DA1A0
// FUNCTION: ENGINE 0x105DA1D0
// FUNCTION: ENGINE 0x105DA200
// FUNCTION: ENGINE 0x105D2760
// FUNCTION: ENGINE 0x105D88E0
// FUNCTION: ENGINE 0x105D8910
// FUNCTION: ENGINE 0x105D8940
// FUNCTION: ENGINE 0x105D8970
// FUNCTION: ENGINE 0x105D89A0
// FUNCTION: ENGINE 0x105D89D0
// FUNCTION: ENGINE 0x105D8A00
// FUNCTION: ENGINE 0x105D8A30
// FUNCTION: ENGINE 0x105D8A60
// FUNCTION: ENGINE 0x105D8A90
// FUNCTION: ENGINE 0x105D8AC0
// FUNCTION: ENGINE 0x105D8AF0
// FUNCTION: ENGINE 0x105D8B20

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x105D8810
