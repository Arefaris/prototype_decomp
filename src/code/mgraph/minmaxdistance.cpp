// The min-max distance node of the mgraph library (0x10B73A00 - 0x10B748C0): the reflection of the class and the description of its node type, in the order the compiler emitted them (a guess: one translation unit).
#include "code/mgraph/minmaxdistance.h"
#include "code/om/metaclass.h"

#pragma warning(disable: 4661)

namespace engine
{
	namespace driving
	{
		extern const float gOne;
	}
}

namespace mgraph
{
	using namespace om;

}

namespace om
{
	// FUNCTION: ENGINE 0x10B73B70
	template<> void DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::FillElements(mgraph::MinMaxDistance::Channel* destination, unsigned short count, const mgraph::MinMaxDistance::Channel& value)
	{
		for (unsigned short i = 0; i < count; i++)
		{
			if (destination + i != 0)
			{
				::new (destination + i) mgraph::MinMaxDistance::Channel(value);
			}
		}
	}
}

namespace mgraph
{

}

namespace om
{
	// FUNCTION: ENGINE 0x10B73BB0
	template<> void DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::CopyElements(mgraph::MinMaxDistance::Channel* destination, const mgraph::MinMaxDistance::Channel* source, unsigned short count)
	{
		for (unsigned short i = 0; i < count; i++)
		{
			if (destination + i != 0)
			{
				::new (destination + i) mgraph::MinMaxDistance::Channel(source[i]);
			}
		}
	}
}

namespace mgraph
{

	// FUNCTION: ENGINE 0x10B74130
	const char* MinMaxDistance::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10B74150
	inline void* MinMaxDistance::operator new(size_t)
	{
		return Allocate(MinMaxDistance::AllocationTag(), sizeof(MinMaxDistance), __alignof(MinMaxDistance));
	}

	inline void MinMaxDistance::operator delete(void* memory)
	{
		Release(memory, sizeof(MinMaxDistance), __alignof(MinMaxDistance));
	}

	// FUNCTION: ENGINE 0x10B73A20
	MinMaxDistance::Channel::Channel() :
		unknown0(engine::driving::gOne),
		unknown4(100.0f),
		unknown8(0.01f)
	{
	}

	// FUNCTION: ENGINE 0x10B740A0
	void MinMaxDistance::SetNumChannels(unsigned int newCount)
	{
		channels.Resize(newCount, Channel());
		Node::SetNumChannels(newCount);
	}

	// FUNCTION: ENGINE 0x10B747D0
	void RegisterMinMaxDistance()
	{
		String nodeName("MinMaxDistance", 0);
		ClassName name(core::Hash64(nodeName.GetText(), 0));
		String category("Audio", 0);
		unsigned int flags = core::Hash32(category.GetText(), 0);
		NodeType<MinMaxDistance>::RegisterDerived(CachedNodeType<Node>(), flags, name);
	}

	// FUNCTION: ENGINE 0x10B742F0
	MinMaxDistance::MinMaxDistance(Graph* newGraph, const ClassName& newName) :
		Node(CachedNodeType<MinMaxDistance>(), newGraph, newName, 4, 1)
	{
		new InputPin<Packet<float> >(this, &MGRAPH_NAME("min"), 0, 0, Packet<float>());
		new InputPin<Packet<float> >(this, &MGRAPH_NAME("max"), 0, 1, Packet<float>());
		new InputPin<Packet<float> >(this, &MGRAPH_NAME("distance"), 0, 2, Packet<float>());
		new InputPin<Packet<float> >(this, &MGRAPH_NAME("noise_floor"), 0, 3, Packet<float>());
		new OutputPin<Packet<float> >(this, &MGRAPH_NAME("o"), 0, Packet<float>());
	}

	// FUNCTION: ENGINE 0x10B74750
	template<> Node* NodeType<MinMaxDistance>::CreateNode(void* graph, const ClassName* nodeName)
	{
		return new MinMaxDistance(static_cast<Graph*>(graph), *nodeName);
	}

	// FUNCTION: ENGINE 0x10B73A90
	int Unknown10B73A90()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10B73AA0
	void Unknown10B73AA0()
	{
	}

	// FUNCTION: ENGINE 0x104A6330 @ public: void __thiscall om::DynamicArray<struct mgraph::MinMaxDistance::Channel,unsigned short>::ReleaseElements(struct mgraph::MinMaxDistance::Channel *,unsigned short)

	// FUNCTION: ENGINE 0x10B746E0 @ public: virtual __thiscall mgraph::MinMaxDistance::~MinMaxDistance(void)
}

using namespace om;
using namespace mgraph;



	// FUNCTION: ENGINE 0x10B73A50
	template om::MetaClass<mgraph::MinMaxDistance>::MetaClass(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10B73A80
	template type_info const* om::MetaClass<mgraph::MinMaxDistance>::GetType();
	// FUNCTION: ENGINE 0x10B73AC0
	template void om::MetaClass<mgraph::MinMaxDistance>::operator delete(void*);
	// FUNCTION: ENGINE 0x10B73AF0
	template mgraph::NodeTypeBase* mgraph::NodeType<mgraph::MinMaxDistance>::Get();
	// FUNCTION: ENGINE 0x10B73B30
	template char const* mgraph::NodeType<mgraph::MinMaxDistance>::AllocationTag();
	// FUNCTION: ENGINE 0x10B73B40
	template char const* om::MetaClass<mgraph::MinMaxDistance>::AllocationTag();
	// FUNCTION: ENGINE 0x10B73C50
	template int om::MetaClass<mgraph::MinMaxDistance>::Slot5();
	// FUNCTION: ENGINE 0x10B73C60
	template void om::MetaClass<mgraph::MinMaxDistance>::Slot6(void*);
	// FUNCTION: ENGINE 0x10B73C70
	template void* mgraph::NodeType<mgraph::MinMaxDistance>::operator new(size_t);
	// FUNCTION: ENGINE 0x10B73C90
	template void* om::MetaClass<mgraph::MinMaxDistance>::operator new(size_t);
	// FUNCTION: ENGINE 0x10B73F40
	template void om::MetaClass<mgraph::MinMaxDistance>::Create(Name<CaseSensitive64BitKey> const&, MetaClassBase*);
	// FUNCTION: ENGINE 0x10B74070
	template void mgraph::NodeType<mgraph::MinMaxDistance>::Destroy();
	// FUNCTION: ENGINE 0x10B740D0
	template mgraph::NodeType<mgraph::MinMaxDistance>::NodeType(MetaClassBase*, unsigned int const&, Name<CaseSensitive64BitKey> const&);
	// FUNCTION: ENGINE 0x10B74110
	template void mgraph::NodeType<mgraph::MinMaxDistance>::operator delete(void*);
	// FUNCTION: ENGINE 0x10B74140
	template void mgraph::NodeType<mgraph::MinMaxDistance>::ForgetNodeType();
	// FUNCTION: ENGINE 0x10B74170
	template MetaTypeBase* mgraph::NodeType<mgraph::MinMaxDistance>::FindMetaType();
	// FUNCTION: ENGINE 0x10B74190
	template MetaTypeBase* mgraph::NodeType<mgraph::MinMaxDistance>::GetMetaType();
	// FUNCTION: ENGINE 0x10B741B0
	// EQUIVALENT: shrink-wrap: the engine saves esi before testing the cached type, ours behind it (87.5 %)
	template void mgraph::NodeType<mgraph::MinMaxDistance>::ReleaseMetaType();
	// FUNCTION: ENGINE 0x10B74200
	template mgraph::NodeType<mgraph::MinMaxDistance>::~NodeType();
	// FUNCTION: ENGINE 0x10B74780
	template void mgraph::NodeType<mgraph::MinMaxDistance>::RegisterDerived(mgraph::NodeTypeBase*, unsigned int const&, Name<CaseSensitive64BitKey> const&);

	// FUNCTION: ENGINE 0x10B73C20
	template char const* om::DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::AllocationTag();
	// FUNCTION: ENGINE 0x10B73D60
	template mgraph::MinMaxDistance::Channel* om::DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::Allocate(unsigned short);
	// FUNCTION: ENGINE 0x10B73FB0
	template void om::DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::Resize(unsigned short, mgraph::MinMaxDistance::Channel const&);

	// FUNCTION: ENGINE 0x10B73AE0
	template om::DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::DynamicArray();
	// FUNCTION: ENGINE 0x10B73B50
	template void om::DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::DestroyElements(mgraph::MinMaxDistance::Channel*, unsigned short);
	// FUNCTION: ENGINE 0x10B73B60
	template mgraph::MinMaxDistance::Channel& om::DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::operator[](unsigned short);
	// FUNCTION: ENGINE 0x10B73BF0
	template void om::DynamicArray<String,unsigned short>::ReleaseElements(String*, unsigned short);
	// FUNCTION: ENGINE 0x10B73CE0
	template om::DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::~DynamicArray();
	// FUNCTION: ENGINE 0x10B73D00
	template mgraph::MinMaxDistance::Channel const& om::DynamicArray<mgraph::MinMaxDistance::Channel,unsigned short>::operator[](unsigned short) const;

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10B73CB0
// FUNCTION: ENGINE 0x10B74270
// FUNCTION: ENGINE 0x10B74710
// FUNCTION: ENGINE 0x10B73C30
