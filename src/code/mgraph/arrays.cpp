// The arrays of the mgraph library (0x10B00DC0 - 0x10B5xxxx): the member functions of om::DynamicArray<E> that the nodes, pins and
// property nodes use, for the packets and channels of the engine's packet types, in the order the compiler emitted them (a guess:
// one translation unit).
#include "code/mgraph/nodes.h"
#include "code/mgraph/throw.h"
#include "code/mgraph/propertynode.h"

#pragma warning(disable: 4661 4345)

namespace mgraph
{
	using namespace om;

	// FUNCTION: ENGINE 0x10B33E60
	template mgraph::Packet<unsigned int>::Packet(mgraph::Packet<unsigned int> const&);
	// FUNCTION: ENGINE 0x10B04A20
	template mgraph::Packet<unsigned int>::Packet(unsigned int const&);
}

namespace om
{
	using namespace mgraph;

	// FUNCTION: ENGINE 0x10B00DC0
	template DynamicArray<mgraph::Packet<bool>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B30390
	template char const* DynamicArray<mgraph::Packet<bool>,unsigned short>::AllocationTag();
	// FUNCTION: ENGINE 0x10B011F0
	template DynamicArray<mgraph::Packet<mgraph::TriggerData>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B024E0
	template char const* DynamicArray<mgraph::Packet<mgraph::TriggerData>,unsigned short>::AllocationTag();
	// FUNCTION: ENGINE 0x10B04A00
	template DynamicArray<mgraph::Packet<unsigned int>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B0C570
	template char const* DynamicArray<mgraph::Packet<unsigned int>,unsigned short>::AllocationTag();
	// FUNCTION: ENGINE 0x10B07200
	template DynamicArray<unsigned __int64,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B07360
	template DynamicArray<unsigned __int64,unsigned short>& DynamicArray<unsigned __int64,unsigned short>::operator=(DynamicArray<unsigned __int64,unsigned short> const&);
	// FUNCTION: ENGINE 0x10B08BB0
	template DynamicArray<Vector,unsigned short>& DynamicArray<Vector,unsigned short>::operator=(DynamicArray<Vector,unsigned short> const&);
	// FUNCTION: ENGINE 0x10B0A4D0
	template DynamicArray<Complex,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B0A630
	template DynamicArray<Complex,unsigned short>& DynamicArray<Complex,unsigned short>::operator=(DynamicArray<Complex,unsigned short> const&);
	// FUNCTION: ENGINE 0x10B11120
	template DynamicArray<mgraph::EnvelopeData,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B11150
	template void DynamicArray<mgraph::EnvelopeData,unsigned short>::Clear();
	// FUNCTION: ENGINE 0x10B11190
	template mgraph::EnvelopeData& DynamicArray<mgraph::EnvelopeData,unsigned short>::Append();
	// FUNCTION: ENGINE 0x10B11210
	template DynamicArray<mgraph::EnvelopeData,unsigned short>& DynamicArray<mgraph::EnvelopeData,unsigned short>::operator=(DynamicArray<mgraph::EnvelopeData,unsigned short> const&);
	// FUNCTION: ENGINE 0x10B11290
	template void DynamicArray<mgraph::EnvelopeData,unsigned short>::Empty();
	// FUNCTION: ENGINE 0x10B13080
	template DynamicArray<mgraph::PropertyChannel<float>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B13090
	template void DynamicArray<mgraph::PropertyChannel<float>,unsigned short>::DestroyElements(mgraph::PropertyChannel<float>*, unsigned short);
	// FUNCTION: ENGINE 0x10B130A0
	template void DynamicArray<Vector,unsigned short>::ReleaseElements(Vector*, unsigned short);
	// FUNCTION: ENGINE 0x10B130E0
	template DynamicArray<mgraph::PropertyChannel<float>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B13510
	template DynamicArray<mgraph::PropertyChannel<unsigned int>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B13520
	template void DynamicArray<mgraph::PropertyChannel<unsigned int>,unsigned short>::DestroyElements(mgraph::PropertyChannel<unsigned int>*, unsigned short);
	// FUNCTION: ENGINE 0x10B13570
	template DynamicArray<mgraph::PropertyChannel<unsigned int>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B13A80
	template String& DynamicArray<String,unsigned short>::operator[](unsigned short);
	// FUNCTION: ENGINE 0x10B14430
	template DynamicArray<mgraph::PropertyChannel<unsigned __int64>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B14440
	template void DynamicArray<mgraph::PropertyChannel<unsigned __int64>,unsigned short>::DestroyElements(mgraph::PropertyChannel<unsigned __int64>*, unsigned short);
	// FUNCTION: ENGINE 0x10B14490
	template DynamicArray<mgraph::PropertyChannel<unsigned __int64>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B149E0
	template mgraph::PropertyChannel<unsigned __int64> const& DynamicArray<mgraph::PropertyChannel<unsigned __int64>,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B158A0
	template DynamicArray<mgraph::PropertyChannel<Vector>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B158B0
	template void DynamicArray<mgraph::PropertyChannel<Vector>,unsigned short>::DestroyElements(mgraph::PropertyChannel<Vector>*, unsigned short);
	// FUNCTION: ENGINE 0x10B158C0
	template void DynamicArray<mgraph::PropertyChannel<Vector>,unsigned short>::ReleaseElements(mgraph::PropertyChannel<Vector>*, unsigned short);
	// FUNCTION: ENGINE 0x10B15900
	template DynamicArray<mgraph::PropertyChannel<Vector>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B15FC0
	template void DynamicArray<mgraph::PropertyChannel<Complex>,unsigned short>::DestroyElements(mgraph::PropertyChannel<Complex>*, unsigned short);
	// FUNCTION: ENGINE 0x10B16010
	template DynamicArray<mgraph::PropertyChannel<Complex>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B165C0
	template mgraph::PropertyChannel<Complex> const& DynamicArray<mgraph::PropertyChannel<Complex>,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B16D00
	template DynamicArray<mgraph::PropertyChannel<Complex>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B16F90
	template DynamicArray<mgraph::PropertyChannel<mgraph::EnvelopeData>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B16FA0
	template void DynamicArray<mgraph::PropertyChannel<mgraph::EnvelopeData>,unsigned short>::ReleaseElements(mgraph::PropertyChannel<mgraph::EnvelopeData>*, unsigned short);
	// FUNCTION: ENGINE 0x10B2BD00
	template DynamicArray<mgraph::PropertyChannel<String>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B2D260
	template DynamicArray<mgraph::PropertyChannel<mgraph::EnvelopeData>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B2D290
	template DynamicArray<mgraph::EnvelopeData,unsigned short>::DynamicArray(DynamicArray<mgraph::EnvelopeData,unsigned short> const&);
	// FUNCTION: ENGINE 0x10B37D80
	template mgraph::PropertyChannel<bool> const& DynamicArray<mgraph::PropertyChannel<bool>,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B38600
	template char const* DynamicArray<mgraph::PropertyChannel<DynamicArray<bool,unsigned short> >,unsigned short>::AllocationTag();
	// FUNCTION: ENGINE 0x10B38740
	template mgraph::PropertyChannel<DynamicArray<bool,unsigned short> > const& DynamicArray<mgraph::PropertyChannel<DynamicArray<bool,unsigned short> >,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B393A0
	template mgraph::PropertyChannel<float> const& DynamicArray<mgraph::PropertyChannel<float>,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B3A9F0
	template mgraph::PropertyChannel<DynamicArray<float,unsigned short> > const& DynamicArray<mgraph::PropertyChannel<DynamicArray<float,unsigned short> >,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B3B580
	template char const* DynamicArray<mgraph::PropertyChannel<DynamicArray<unsigned __int64,unsigned short> >,unsigned short>::AllocationTag();
	// FUNCTION: ENGINE 0x10B3C2B0
	template char const* DynamicArray<mgraph::PropertyChannel<String>,unsigned short>::AllocationTag();
	// FUNCTION: ENGINE 0x10B3C420
	template mgraph::PropertyChannel<String> const& DynamicArray<mgraph::PropertyChannel<String>,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B3DC50
	template mgraph::PropertyChannel<Vector> const& DynamicArray<mgraph::PropertyChannel<Vector>,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B0C530
	template unsigned short DynamicArray<mgraph::Packet<unsigned int >,unsigned short>::GetSize() const;
	// FUNCTION: ENGINE 0x10B0C540
	template mgraph::Packet<unsigned int >* DynamicArray<mgraph::Packet<unsigned int >,unsigned short>::GetData() const;
	// FUNCTION: ENGINE 0x10B0C550
	template mgraph::Packet<unsigned int >& DynamicArray<mgraph::Packet<unsigned int >,unsigned short>::operator[](unsigned short);
	// FUNCTION: ENGINE 0x10B0C5B0
	template mgraph::Packet<unsigned int > const& DynamicArray<mgraph::Packet<unsigned int >,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B024A0
	template unsigned short DynamicArray<mgraph::Packet<mgraph::TriggerData >,unsigned short>::GetSize() const;
	// FUNCTION: ENGINE 0x10B024B0
	template mgraph::Packet<mgraph::TriggerData >* DynamicArray<mgraph::Packet<mgraph::TriggerData >,unsigned short>::GetData() const;
	// FUNCTION: ENGINE 0x10B024C0
	template mgraph::Packet<mgraph::TriggerData >& DynamicArray<mgraph::Packet<mgraph::TriggerData >,unsigned short>::operator[](unsigned short);
	// FUNCTION: ENGINE 0x10B02520
	template mgraph::Packet<mgraph::TriggerData > const& DynamicArray<mgraph::Packet<mgraph::TriggerData >,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B0D360
	template unsigned short DynamicArray<mgraph::Packet<unsigned __int64 >,unsigned short>::GetSize() const;
	// FUNCTION: ENGINE 0x10B0D370
	template mgraph::Packet<unsigned __int64 >* DynamicArray<mgraph::Packet<unsigned __int64 >,unsigned short>::GetData() const;
	// FUNCTION: ENGINE 0x10B0D380
	template mgraph::Packet<unsigned __int64 >& DynamicArray<mgraph::Packet<unsigned __int64 >,unsigned short>::operator[](unsigned short);
	// FUNCTION: ENGINE 0x10B0D3E0
	template mgraph::Packet<unsigned __int64 > const& DynamicArray<mgraph::Packet<unsigned __int64 >,unsigned short>::operator[](unsigned short) const;
	// FUNCTION: ENGINE 0x10B0F7F0
	template unsigned short DynamicArray<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >,unsigned short>::GetSize() const;
	// FUNCTION: ENGINE 0x10B0F800
	template mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >* DynamicArray<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >,unsigned short>::GetData() const;
	// FUNCTION: ENGINE 0x10B0F810
	template mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >& DynamicArray<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >,unsigned short>::operator[](unsigned short);
	// FUNCTION: ENGINE 0x10B0F870
	template mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> > const& DynamicArray<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >,unsigned short>::operator[](unsigned short) const;

	// FUNCTION: ENGINE 0x10ADD370 @ public: void __thiscall om::DynamicArray<class om::Vector,unsigned short>::CopyElements(class om::Vector *,class om::Vector const *,unsigned short)

	// FUNCTION: ENGINE 0x104A4780 @ public: __thiscall mgraph::PropertyChannel<class mgraph::EnvelopeData>::~PropertyChannel<class mgraph::EnvelopeData>(void)

	// FUNCTION: ENGINE 0x10AB1F80 @ public: __thiscall om::DynamicArray<class om::VectorT<float,2>,unsigned short>::DynamicArray<class om::VectorT<float,2>,unsigned short>(class om::DynamicArray<class om::VectorT<float,2>,unsigned short> const &)

	// FUNCTION: ENGINE 0x10AA6120 @ public: __thiscall om::DynamicArray<float,unsigned short>::DynamicArray<float,unsigned short>(class om::DynamicArray<float,unsigned short> const &)

	// FUNCTION: ENGINE 0x10AEEE60 @ public: void * __thiscall mgraph::EnvelopeData::`scalar deleting destructor'(unsigned int)
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10B06260
// FUNCTION: ENGINE 0x10AFE730
