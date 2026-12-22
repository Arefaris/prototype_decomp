// Pin and packet array members of the mgraph library that the engine keeps once in the translation units of the nodes (0x10B00000 - 0x10B14000):
// the allocation operators of the pins, the element release and allocation of the packet arrays.
#include "code/mgraph/nodes.h"
#include "code/mgraph/packetimpl.h"
#include "code/mgraph/throw.h"
#include "code/mgraph/propertynode.h"

#pragma warning(disable: 4661 4345)

namespace om
{
	// The engine takes the packets out of these arrays without the virtual dispatch
	template<> void DynamicArray<mgraph::Packet<unsigned __int64>,unsigned short>::DestroyElements(mgraph::Packet<unsigned __int64>* elements, unsigned short count)
	{
		if (count > 0)
		{
			unsigned int remaining = count;
			do
			{
				elements->mgraph::Packet<unsigned __int64>::~Packet();
				elements++;
				remaining--;
			}
			while (remaining != 0);
		}
	}
	template<> void DynamicArray<mgraph::Packet<Vector>,unsigned short>::DestroyElements(mgraph::Packet<Vector>* elements, unsigned short count)
	{
		if (count > 0)
		{
			unsigned int remaining = count;
			do
			{
				elements->mgraph::Packet<Vector>::~Packet();
				elements++;
				remaining--;
			}
			while (remaining != 0);
		}
	}
	template<> void DynamicArray<mgraph::Packet<Complex>,unsigned short>::DestroyElements(mgraph::Packet<Complex>* elements, unsigned short count)
	{
		if (count > 0)
		{
			unsigned int remaining = count;
			do
			{
				elements->mgraph::Packet<Complex>::~Packet();
				elements++;
				remaining--;
			}
			while (remaining != 0);
		}
	}
	// FUNCTION: ENGINE 0x10B07BA0
	template<> void DynamicArray<mgraph::Packet<String>,unsigned short>::DestroyElements(mgraph::Packet<String>* elements, unsigned short count)
	{
		if (count > 0)
		{
			unsigned int remaining = count;
			do
			{
				elements->mgraph::Packet<String>::~Packet();
				elements++;
				remaining--;
			}
			while (remaining != 0);
		}
	}
}

namespace mgraph
{
	using namespace om;

	// FUNCTION: ENGINE 0x10B04CB0
	template mgraph::Packet<bool >::~Packet();
	// FUNCTION: ENGINE 0x10B04CE0
	template mgraph::Throw<mgraph::Packet<bool > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B05870
	template mgraph::Packet<float >::~Packet();
	// FUNCTION: ENGINE 0x10B058A0
	template mgraph::Throw<mgraph::Packet<float > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B06150
	template mgraph::Packet<unsigned int >::~Packet();
	// FUNCTION: ENGINE 0x10B06180
	template mgraph::Throw<mgraph::Packet<unsigned int > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B06D40
	template mgraph::Packet<unsigned __int64 >::~Packet();
	// FUNCTION: ENGINE 0x10B06CC0
	template mgraph::Throw<mgraph::Packet<unsigned __int64 > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B085E0
	template mgraph::Packet<Vector >::~Packet();
	// FUNCTION: ENGINE 0x10B08610
	template mgraph::Throw<mgraph::Packet<Vector > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B091C0
	template mgraph::Packet<mgraph::TriggerData >::~Packet();
	// FUNCTION: ENGINE 0x10B091F0
	template mgraph::Throw<mgraph::Packet<mgraph::TriggerData > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B0A020
	template mgraph::Packet<Complex >::~Packet();
	// FUNCTION: ENGINE 0x10B09FB0
	template mgraph::Throw<mgraph::Packet<Complex > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B0AC60
	template mgraph::Throw<mgraph::Packet<mgraph::EnvelopeData > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B07990
	template mgraph::Throw<mgraph::Packet<String > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B05110
	template mgraph::Throw<mgraph::Packet<DynamicArray<bool,unsigned short> > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B05C90
	template mgraph::Throw<mgraph::Packet<DynamicArray<float,unsigned short> > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B065B0
	template mgraph::Throw<mgraph::Packet<DynamicArray<unsigned int,unsigned short> > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B07F10
	template mgraph::Throw<mgraph::Packet<DynamicArray<String,unsigned short> > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B08A50
	template mgraph::Throw<mgraph::Packet<DynamicArray<Vector,unsigned short> > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B09830
	template mgraph::Throw<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B0B170
	template mgraph::Throw<mgraph::Packet<DynamicArray<mgraph::EnvelopeData,unsigned short> > >::ChannelStorage::ChannelStorage();
	// FUNCTION: ENGINE 0x10B00E70
	template void* mgraph::OutputPin<mgraph::Packet<bool> >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B012C0
	template void* mgraph::OutputPin<mgraph::Packet<mgraph::TriggerData> >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B04B40
	template void* mgraph::OutputPin<mgraph::Packet<unsigned int> >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B06FF0
	template void* mgraph::OutputPin<mgraph::Packet<unsigned __int64> >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B07D00
	template void* mgraph::OutputPin<mgraph::Packet<String> >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B08430
	template void* mgraph::OutputPin<mgraph::Packet<DynamicArray<String,unsigned short> > >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B0A2C0
	template void* mgraph::OutputPin<mgraph::Packet<Complex> >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B0B2B0
	template void* mgraph::InputPin<mgraph::Packet<DynamicArray<mgraph::EnvelopeData,unsigned short> > >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B05150
	template char const* mgraph::InputPin<mgraph::Packet<DynamicArray<bool,unsigned short> > >::AllocationTag();
	// FUNCTION: ENGINE 0x10B05250
	template void* mgraph::InputPin<mgraph::Packet<DynamicArray<bool,unsigned short> > >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B065F0
	template char const* mgraph::InputPin<mgraph::Packet<DynamicArray<unsigned int,unsigned short> > >::AllocationTag();
	// FUNCTION: ENGINE 0x10B066F0
	template void* mgraph::InputPin<mgraph::Packet<DynamicArray<unsigned int,unsigned short> > >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B07240
	template char const* mgraph::InputPin<mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> > >::AllocationTag();
	// FUNCTION: ENGINE 0x10B07340
	template void* mgraph::InputPin<mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> > >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B07F50
	template char const* mgraph::InputPin<mgraph::Packet<DynamicArray<String,unsigned short> > >::AllocationTag();
	// FUNCTION: ENGINE 0x10B08050
	template void* mgraph::InputPin<mgraph::Packet<DynamicArray<String,unsigned short> > >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B08A90
	template char const* mgraph::InputPin<mgraph::Packet<DynamicArray<Vector,unsigned short> > >::AllocationTag();
	// FUNCTION: ENGINE 0x10B08B90
	template void* mgraph::InputPin<mgraph::Packet<DynamicArray<Vector,unsigned short> > >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B09870
	template char const* mgraph::InputPin<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> > >::AllocationTag();
	// FUNCTION: ENGINE 0x10B09970
	template void* mgraph::InputPin<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> > >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B0A510
	template char const* mgraph::InputPin<mgraph::Packet<DynamicArray<Complex,unsigned short> > >::AllocationTag();
	// FUNCTION: ENGINE 0x10B0A610
	template void* mgraph::InputPin<mgraph::Packet<DynamicArray<Complex,unsigned short> > >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B0AED0
	template char const* mgraph::OutputPin<mgraph::Packet<mgraph::EnvelopeData> >::AllocationTag();
	// FUNCTION: ENGINE 0x10B0AF60
	template void* mgraph::OutputPin<mgraph::Packet<mgraph::EnvelopeData> >::operator new(size_t);
	// FUNCTION: ENGINE 0x10B050E0
	template mgraph::PacketBlock<DynamicArray<bool,unsigned short> >::PacketBlock();
	// FUNCTION: ENGINE 0x10B05140
	template char const* mgraph::PacketBlock<DynamicArray<bool,unsigned short> >::AllocationTag();
	// FUNCTION: ENGINE 0x10B05210
	template DynamicArray<bool,unsigned short>* mgraph::Packet<DynamicArray<bool,unsigned short> >::GetData();
	// FUNCTION: ENGINE 0x10B05220
	template DynamicArray<bool,unsigned short> const* mgraph::Packet<DynamicArray<bool,unsigned short> >::GetData() const;
	// FUNCTION: ENGINE 0x10B05230
	template void* mgraph::PacketBlock<DynamicArray<bool,unsigned short> >::operator new(size_t, om::Allocator*);
	// FUNCTION: ENGINE 0x10B053E0
	template void mgraph::Packet<DynamicArray<bool,unsigned short> >::Slot0(int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B05430
	template void mgraph::Packet<DynamicArray<bool,unsigned short> >::Assign(mgraph::Packet<DynamicArray<bool,unsigned short> > const&, int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B06580
	template mgraph::PacketBlock<DynamicArray<unsigned int,unsigned short> >::PacketBlock();
	// FUNCTION: ENGINE 0x10B065E0
	template char const* mgraph::PacketBlock<DynamicArray<unsigned int,unsigned short> >::AllocationTag();
	// FUNCTION: ENGINE 0x10B066B0
	template DynamicArray<unsigned int,unsigned short>* mgraph::Packet<DynamicArray<unsigned int,unsigned short> >::GetData();
	// FUNCTION: ENGINE 0x10B066C0
	template DynamicArray<unsigned int,unsigned short> const* mgraph::Packet<DynamicArray<unsigned int,unsigned short> >::GetData() const;
	// FUNCTION: ENGINE 0x10B066D0
	template void* mgraph::PacketBlock<DynamicArray<unsigned int,unsigned short> >::operator new(size_t, om::Allocator*);
	// FUNCTION: ENGINE 0x10B06810
	template void mgraph::Packet<DynamicArray<unsigned int,unsigned short> >::Slot0(int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B06860
	template void mgraph::Packet<DynamicArray<unsigned int,unsigned short> >::Assign(mgraph::Packet<DynamicArray<unsigned int,unsigned short> > const&, int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B071D0
	template mgraph::PacketBlock<DynamicArray<unsigned __int64,unsigned short> >::PacketBlock();
	// FUNCTION: ENGINE 0x10B07230
	template char const* mgraph::PacketBlock<DynamicArray<unsigned __int64,unsigned short> >::AllocationTag();
	// FUNCTION: ENGINE 0x10B07300
	template DynamicArray<unsigned __int64,unsigned short>* mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >::GetData();
	// FUNCTION: ENGINE 0x10B07310
	template DynamicArray<unsigned __int64,unsigned short> const* mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >::GetData() const;
	// FUNCTION: ENGINE 0x10B07320
	template void* mgraph::PacketBlock<DynamicArray<unsigned __int64,unsigned short> >::operator new(size_t, om::Allocator*);
	// FUNCTION: ENGINE 0x10B074D0
	template void mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >::Slot0(int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B07520
	template void mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >::Assign(mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> > const&, int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B07EE0
	template mgraph::PacketBlock<DynamicArray<String,unsigned short> >::PacketBlock();
	// FUNCTION: ENGINE 0x10B07F40
	template char const* mgraph::PacketBlock<DynamicArray<String,unsigned short> >::AllocationTag();
	// FUNCTION: ENGINE 0x10B08010
	template DynamicArray<String,unsigned short>* mgraph::Packet<DynamicArray<String,unsigned short> >::GetData();
	// FUNCTION: ENGINE 0x10B08020
	template DynamicArray<String,unsigned short> const* mgraph::Packet<DynamicArray<String,unsigned short> >::GetData() const;
	// FUNCTION: ENGINE 0x10B08030
	template void* mgraph::PacketBlock<DynamicArray<String,unsigned short> >::operator new(size_t, om::Allocator*);
	// FUNCTION: ENGINE 0x10B08160
	template void mgraph::Packet<DynamicArray<String,unsigned short> >::Slot0(int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B081B0
	template void mgraph::Packet<DynamicArray<String,unsigned short> >::Assign(mgraph::Packet<DynamicArray<String,unsigned short> > const&, int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B08A20
	template mgraph::PacketBlock<DynamicArray<Vector,unsigned short> >::PacketBlock();
	// FUNCTION: ENGINE 0x10B08A80
	template char const* mgraph::PacketBlock<DynamicArray<Vector,unsigned short> >::AllocationTag();
	// FUNCTION: ENGINE 0x10B08B50
	template DynamicArray<Vector,unsigned short>* mgraph::Packet<DynamicArray<Vector,unsigned short> >::GetData();
	// FUNCTION: ENGINE 0x10B08B60
	template DynamicArray<Vector,unsigned short> const* mgraph::Packet<DynamicArray<Vector,unsigned short> >::GetData() const;
	// FUNCTION: ENGINE 0x10B08B70
	template void* mgraph::PacketBlock<DynamicArray<Vector,unsigned short> >::operator new(size_t, om::Allocator*);
	// FUNCTION: ENGINE 0x10B08D20
	template void mgraph::Packet<DynamicArray<Vector,unsigned short> >::Slot0(int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B08D70
	template void mgraph::Packet<DynamicArray<Vector,unsigned short> >::Assign(mgraph::Packet<DynamicArray<Vector,unsigned short> > const&, int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B09800
	template mgraph::PacketBlock<DynamicArray<mgraph::TriggerData,unsigned short> >::PacketBlock();
	// FUNCTION: ENGINE 0x10B09860
	template char const* mgraph::PacketBlock<DynamicArray<mgraph::TriggerData,unsigned short> >::AllocationTag();
	// FUNCTION: ENGINE 0x10B09930
	template DynamicArray<mgraph::TriggerData,unsigned short>* mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >::GetData();
	// FUNCTION: ENGINE 0x10B09940
	template DynamicArray<mgraph::TriggerData,unsigned short> const* mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >::GetData() const;
	// FUNCTION: ENGINE 0x10B09950
	template void* mgraph::PacketBlock<DynamicArray<mgraph::TriggerData,unsigned short> >::operator new(size_t, om::Allocator*);
	// FUNCTION: ENGINE 0x10B09B00
	template void mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >::Slot0(int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B09B50
	template void mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >::Assign(mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> > const&, int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B0A4A0
	template mgraph::PacketBlock<DynamicArray<Complex,unsigned short> >::PacketBlock();
	// FUNCTION: ENGINE 0x10B0A500
	template char const* mgraph::PacketBlock<DynamicArray<Complex,unsigned short> >::AllocationTag();
	// FUNCTION: ENGINE 0x10B0A5D0
	template DynamicArray<Complex,unsigned short>* mgraph::Packet<DynamicArray<Complex,unsigned short> >::GetData();
	// FUNCTION: ENGINE 0x10B0A5E0
	template DynamicArray<Complex,unsigned short> const* mgraph::Packet<DynamicArray<Complex,unsigned short> >::GetData() const;
	// FUNCTION: ENGINE 0x10B0A5F0
	template void* mgraph::PacketBlock<DynamicArray<Complex,unsigned short> >::operator new(size_t, om::Allocator*);
	// FUNCTION: ENGINE 0x10B0A7A0
	template void mgraph::Packet<DynamicArray<Complex,unsigned short> >::Slot0(int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B0A7F0
	template void mgraph::Packet<DynamicArray<Complex,unsigned short> >::Assign(mgraph::Packet<DynamicArray<Complex,unsigned short> > const&, int, om::Allocator*);
	// FUNCTION: ENGINE 0x10B04D30
	template void mgraph::Packet<bool >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B058F0
	template void mgraph::Packet<float >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B061D0
	template void mgraph::Packet<unsigned int >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B06D20
	template void mgraph::Packet<unsigned __int64 >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B079F0
	template void mgraph::Packet<String >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B08670
	template void mgraph::Packet<Vector >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B09240
	template void mgraph::Packet<mgraph::TriggerData >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B0A000
	template void mgraph::Packet<Complex >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B0ACC0
	template void mgraph::Packet<mgraph::EnvelopeData >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B05390
	template void mgraph::Packet<DynamicArray<bool,unsigned short> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B05CE0
	template void mgraph::Packet<DynamicArray<float,unsigned short> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B067C0
	template void mgraph::Packet<DynamicArray<unsigned int,unsigned short> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B07480
	template void mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B08120
	template void mgraph::Packet<DynamicArray<String,unsigned short> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B08CD0
	template void mgraph::Packet<DynamicArray<Vector,unsigned short> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B09AB0
	template void mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B0A750
	template void mgraph::Packet<DynamicArray<Complex,unsigned short> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B0B1E0
	template void mgraph::Packet<DynamicArray<mgraph::EnvelopeData,unsigned short> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B06570
	template void mgraph::PacketBlock<DynamicArray<unsigned int,unsigned short> >::operator delete(void*, om::Allocator*);
	// FUNCTION: ENGINE 0x10B071C0
	template void mgraph::PacketBlock<DynamicArray<unsigned __int64,unsigned short> >::operator delete(void*, om::Allocator*);
	// FUNCTION: ENGINE 0x10B07ED0
	template void mgraph::PacketBlock<DynamicArray<String,unsigned short> >::operator delete(void*, om::Allocator*);
	// FUNCTION: ENGINE 0x10B08A10
	template void mgraph::PacketBlock<DynamicArray<Vector,unsigned short> >::operator delete(void*, om::Allocator*);
	// FUNCTION: ENGINE 0x10B097F0
	template void mgraph::PacketBlock<DynamicArray<mgraph::TriggerData,unsigned short> >::operator delete(void*, om::Allocator*);
	// FUNCTION: ENGINE 0x10B0A490
	template void mgraph::PacketBlock<DynamicArray<Complex,unsigned short> >::operator delete(void*, om::Allocator*);
	// FUNCTION: ENGINE 0x10B0B130
	template void mgraph::PacketBlock<DynamicArray<mgraph::EnvelopeData,unsigned short> >::operator delete(void*, om::Allocator*);
	// FUNCTION: ENGINE 0x10B05640
	const char* Unknown10B05640()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10B06A70
	const char* Unknown10B06A70()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10B07740
	const char* Unknown10B07740()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10B08F90
	const char* Unknown10B08F90()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10B0B410
	const char* Unknown10B0B410()
	{
		return "";
	}

}

namespace om
{
	using namespace mgraph;


	// FUNCTION: ENGINE 0x10B05630
	template DynamicArray<mgraph::Packet<DynamicArray<bool,unsigned short> >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B05160
	template void DynamicArray<mgraph::Packet<DynamicArray<bool,unsigned short> >,unsigned short>::ReleaseElements(mgraph::Packet<DynamicArray<bool,unsigned short> >*, unsigned short);
	// FUNCTION: ENGINE 0x10B05CC0
	template void DynamicArray<mgraph::Packet<DynamicArray<float,unsigned short> >,unsigned short>::ReleaseElements(mgraph::Packet<DynamicArray<float,unsigned short> >*, unsigned short);
	// FUNCTION: ENGINE 0x10B06A60
	template DynamicArray<mgraph::Packet<DynamicArray<unsigned int,unsigned short> >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B06600
	template void DynamicArray<mgraph::Packet<DynamicArray<unsigned int,unsigned short> >,unsigned short>::ReleaseElements(mgraph::Packet<DynamicArray<unsigned int,unsigned short> >*, unsigned short);
	// FUNCTION: ENGINE 0x10B07730
	template DynamicArray<mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B07250
	template void DynamicArray<mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >,unsigned short>::ReleaseElements(mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >*, unsigned short);
	// FUNCTION: ENGINE 0x10B083A0
	template DynamicArray<mgraph::Packet<DynamicArray<String,unsigned short> >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B07F60
	template void DynamicArray<mgraph::Packet<DynamicArray<String,unsigned short> >,unsigned short>::ReleaseElements(mgraph::Packet<DynamicArray<String,unsigned short> >*, unsigned short);
	// FUNCTION: ENGINE 0x10B08F80
	template DynamicArray<mgraph::Packet<DynamicArray<Vector,unsigned short> >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B08AA0
	template void DynamicArray<mgraph::Packet<DynamicArray<Vector,unsigned short> >,unsigned short>::ReleaseElements(mgraph::Packet<DynamicArray<Vector,unsigned short> >*, unsigned short);
	// FUNCTION: ENGINE 0x10B09D50
	template DynamicArray<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B09880
	template void DynamicArray<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >,unsigned short>::ReleaseElements(mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >*, unsigned short);
	// FUNCTION: ENGINE 0x10B0B400
	template DynamicArray<mgraph::Packet<DynamicArray<mgraph::EnvelopeData,unsigned short> >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B0B1C0
	template void DynamicArray<mgraph::Packet<DynamicArray<mgraph::EnvelopeData,unsigned short> >,unsigned short>::ReleaseElements(mgraph::Packet<DynamicArray<mgraph::EnvelopeData,unsigned short> >*, unsigned short);
	// FUNCTION: ENGINE 0x10B04800
	template DynamicArray<mgraph::Packet<float >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B06F50
	template DynamicArray<mgraph::Packet<unsigned __int64 >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B0A230
	template DynamicArray<mgraph::Packet<Complex >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B0AEC0
	template DynamicArray<mgraph::Packet<mgraph::EnvelopeData >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B09FE0
	template void DynamicArray<mgraph::Packet<Complex >,unsigned short>::ReleaseElements(mgraph::Packet<Complex >*, unsigned short);
	// FUNCTION: ENGINE 0x10B12C00
	template DynamicArray<mgraph::PropertyChannel<bool>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B12C10
	template void DynamicArray<mgraph::PropertyChannel<bool>,unsigned short>::DestroyElements(mgraph::PropertyChannel<bool>*, unsigned short);
	// FUNCTION: ENGINE 0x10B12C20
	template void DynamicArray<mgraph::PropertyChannel<bool>,unsigned short>::ReleaseElements(mgraph::PropertyChannel<bool>*, unsigned short);
	// FUNCTION: ENGINE 0x10B12C60
	template DynamicArray<mgraph::PropertyChannel<bool>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B02530
	template mgraph::Packet<mgraph::TriggerData>* DynamicArray<mgraph::Packet<mgraph::TriggerData>,unsigned short>::Allocate(unsigned short);
	// FUNCTION: ENGINE 0x10B0C5C0
	template mgraph::Packet<unsigned int>* DynamicArray<mgraph::Packet<unsigned int>,unsigned short>::Allocate(unsigned short);
	// FUNCTION: ENGINE 0x10B06CF0
	template void DynamicArray<mgraph::Packet<unsigned __int64>,unsigned short>::ReleaseElements(mgraph::Packet<unsigned __int64>*, unsigned short);
	// FUNCTION: ENGINE 0x10B08640
	template void DynamicArray<mgraph::Packet<Vector>,unsigned short>::ReleaseElements(mgraph::Packet<Vector>*, unsigned short);
	// FUNCTION: ENGINE 0x10B0AC90
	template void DynamicArray<mgraph::Packet<mgraph::EnvelopeData>,unsigned short>::ReleaseElements(mgraph::Packet<mgraph::EnvelopeData>*, unsigned short);
	// FUNCTION: ENGINE 0x10B07C60
	template DynamicArray<mgraph::Packet<String>,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B07CB0
	template void DynamicArray<mgraph::Packet<String>,unsigned short>::ReleaseElements(mgraph::Packet<String>*, unsigned short);
	// FUNCTION: ENGINE 0x10B0E250
	template char const* DynamicArray<mgraph::Packet<String>,unsigned short>::AllocationTag();
	// FUNCTION: ENGINE 0x10B153C0
	template DynamicArray<mgraph::Packet<DynamicArray<Complex,unsigned short> >,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B153D0
	template void DynamicArray<mgraph::Packet<DynamicArray<Complex,unsigned short> >,unsigned short>::ReleaseElements(mgraph::Packet<DynamicArray<Complex,unsigned short> >*, unsigned short);
	// FUNCTION: ENGINE 0x10B10D20
	template DynamicArray<mgraph::Packet<unsigned __int64>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B10DF0
	template DynamicArray<mgraph::Packet<String>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B10EB0
	template DynamicArray<mgraph::Packet<Vector>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B11050
	template DynamicArray<mgraph::Packet<Complex>,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B05270
	template DynamicArray<bool,unsigned short>& DynamicArray<bool,unsigned short>::operator=(DynamicArray<bool,unsigned short> const&);
	// FUNCTION: ENGINE 0x10B09990
	template DynamicArray<mgraph::TriggerData,unsigned short>& DynamicArray<mgraph::TriggerData,unsigned short>::operator=(DynamicArray<mgraph::TriggerData,unsigned short> const&);
	// FUNCTION: ENGINE 0x10B09D60
	template char const* DynamicArray<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >,unsigned short>::AllocationTag();
	// FUNCTION: ENGINE 0x10B0BD00
	template void DynamicArray<mgraph::Packet<DynamicArray<bool,unsigned short> >,unsigned short>::CopyElements(mgraph::Packet<DynamicArray<bool,unsigned short> >*, mgraph::Packet<DynamicArray<bool,unsigned short> > const*, unsigned short);
	// FUNCTION: ENGINE 0x10B0BFA0
	template void DynamicArray<mgraph::Packet<DynamicArray<float,unsigned short> >,unsigned short>::CopyElements(mgraph::Packet<DynamicArray<float,unsigned short> >*, mgraph::Packet<DynamicArray<float,unsigned short> > const*, unsigned short);
	// FUNCTION: ENGINE 0x10B0CDD0
	template void DynamicArray<mgraph::Packet<DynamicArray<unsigned int,unsigned short> >,unsigned short>::CopyElements(mgraph::Packet<DynamicArray<unsigned int,unsigned short> >*, mgraph::Packet<DynamicArray<unsigned int,unsigned short> > const*, unsigned short);
	// FUNCTION: ENGINE 0x10B0DC30
	template void DynamicArray<mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >,unsigned short>::CopyElements(mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> >*, mgraph::Packet<DynamicArray<unsigned __int64,unsigned short> > const*, unsigned short);
	// FUNCTION: ENGINE 0x10B0EAE0
	template void DynamicArray<mgraph::Packet<DynamicArray<String,unsigned short> >,unsigned short>::CopyElements(mgraph::Packet<DynamicArray<String,unsigned short> >*, mgraph::Packet<DynamicArray<String,unsigned short> > const*, unsigned short);
	// FUNCTION: ENGINE 0x10B0F250
	template void DynamicArray<mgraph::Packet<DynamicArray<Vector,unsigned short> >,unsigned short>::CopyElements(mgraph::Packet<DynamicArray<Vector,unsigned short> >*, mgraph::Packet<DynamicArray<Vector,unsigned short> > const*, unsigned short);
	// FUNCTION: ENGINE 0x10B0F9A0
	template void DynamicArray<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >,unsigned short>::CopyElements(mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> >*, mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short> > const*, unsigned short);
	// FUNCTION: ENGINE 0x10B10830
	template void DynamicArray<mgraph::Packet<DynamicArray<Complex,unsigned short> >,unsigned short>::CopyElements(mgraph::Packet<DynamicArray<Complex,unsigned short> >*, mgraph::Packet<DynamicArray<Complex,unsigned short> > const*, unsigned short);

	// FUNCTION: ENGINE 0x10AA69B0 @ public: class om::DynamicArray<unsigned int,unsigned short> & __thiscall om::DynamicArray<unsigned int,unsigned short>::operator=(class om::DynamicArray<unsigned int,unsigned short> const &)
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10B05520
// FUNCTION: ENGINE 0x10B05E60
// FUNCTION: ENGINE 0x10B06950
// FUNCTION: ENGINE 0x10B07610
// FUNCTION: ENGINE 0x10B07AA0
// FUNCTION: ENGINE 0x10B082A0
// FUNCTION: ENGINE 0x10B08E60
// FUNCTION: ENGINE 0x10B09C40
// FUNCTION: ENGINE 0x10B0A8E0
