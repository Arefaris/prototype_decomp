// The property nodes of the mgraph library (0x10B37990 - 0x10B40000): the constructors, in the order the compiler emitted them.
#include "code/mgraph/propertynodector.h"

#pragma warning(disable: 4661)

namespace om
{
	// Left to the engine (mapped): see propertynode.cpp
	template<> void DynamicArray<mgraph::PropertyChannel<bool>,unsigned short>::FillElements(mgraph::PropertyChannel<bool>*, unsigned short, const mgraph::PropertyChannel<bool>&);
	template<> void DynamicArray<mgraph::PropertyChannel<float>,unsigned short>::FillElements(mgraph::PropertyChannel<float>*, unsigned short, const mgraph::PropertyChannel<float>&);
	template<> void DynamicArray<mgraph::PropertyChannel<Vector>,unsigned short>::FillElements(mgraph::PropertyChannel<Vector>*, unsigned short, const mgraph::PropertyChannel<Vector>&);
}

namespace mgraph
{
	using namespace om;

	// Left to the engine (their symbols are mapped): the slots of these property nodes that do not match
	template<> om::DelegatePropertyBase* mgraph::PropertyNode<mgraph::Packet<bool> >::CreateDelegate(unsigned int);
	template<> om::DelegatePropertyBase* mgraph::PropertyNode<mgraph::Packet<float> >::CreateDelegate(unsigned int);
	template<> om::DelegatePropertyBase* mgraph::PropertyNode<mgraph::Packet<String> >::CreateDelegate(unsigned int);
	template<> om::DelegatePropertyBase* mgraph::PropertyNode<mgraph::Packet<DynamicArray<String,unsigned short> > >::CreateDelegate(unsigned int);
	template<> om::DelegatePropertyBase* mgraph::PropertyNode<mgraph::Packet<Vector> >::CreateDelegate(unsigned int);
	template<> om::DelegatePropertyBase* mgraph::PropertyNode<mgraph::Packet<unsigned int> >::CreateDelegate(unsigned int);
	template<> om::DelegatePropertyBase* mgraph::PropertyNode<mgraph::Packet<unsigned __int64> >::CreateDelegate(unsigned int);
	template<> om::DelegatePropertyBase* mgraph::PropertyNode<mgraph::Packet<Complex> >::CreateDelegate(unsigned int);
	template<> void mgraph::PropertyNode<mgraph::Packet<Complex> >::SetPropertyValue(unsigned int, DynamicPropertyBase const*, int);
	template<> void mgraph::PropertyNode<mgraph::Packet<DynamicArray<String,unsigned short> > >::SetNumChannels(unsigned int);
	template<> void mgraph::PropertyNode<mgraph::Packet<DynamicArray<String,unsigned short> > >::SetPropertyValue(unsigned int, DynamicPropertyBase const*, int);

	// FUNCTION: ENGINE 0x10B37990
	template mgraph::PropertyNode<mgraph::Packet<bool> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
	// FUNCTION: ENGINE 0x10B383E0
	// NONMATCHING: 71 %, the destructor of the temporary array packet stores a zero into its data word before releasing it, the engine's does not
#ifdef NONMATCHING
	template mgraph::PropertyNode<mgraph::Packet<DynamicArray<bool,unsigned short>> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
#endif
	// FUNCTION: ENGINE 0x10B38FD0
	template mgraph::PropertyNode<mgraph::Packet<float> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
	// FUNCTION: ENGINE 0x10B39A60
	// NONMATCHING: 71 %, the destructor of the temporary array packet stores a zero into its data word before releasing it, the engine's does not
#ifdef NONMATCHING
	template mgraph::PropertyNode<mgraph::Packet<DynamicArray<float,unsigned short>> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
#endif
	// FUNCTION: ENGINE 0x10B3A690
	// NONMATCHING: 71 %, the destructor of the temporary array packet stores a zero into its data word before releasing it, the engine's does not
#ifdef NONMATCHING
	template mgraph::PropertyNode<mgraph::Packet<DynamicArray<unsigned int,unsigned short>> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
#endif
	// FUNCTION: ENGINE 0x10B3B350
	// NONMATCHING: 71 %, the destructor of the temporary array packet stores a zero into its data word before releasing it, the engine's does not
#ifdef NONMATCHING
	template mgraph::PropertyNode<mgraph::Packet<DynamicArray<unsigned __int64,unsigned short>> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
#endif
	// FUNCTION: ENGINE 0x10B3C030
	template mgraph::PropertyNode<mgraph::Packet<String> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
	// FUNCTION: ENGINE 0x10B3CB20
	template mgraph::PropertyNode<mgraph::Packet<DynamicArray<String,unsigned short>> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
	// FUNCTION: ENGINE 0x10B3D800
	template mgraph::PropertyNode<mgraph::Packet<Vector> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
	// FUNCTION: ENGINE 0x10B3E3B0
	// NONMATCHING: 71 %, the destructor of the temporary array packet stores a zero into its data word before releasing it, the engine's does not
#ifdef NONMATCHING
	template mgraph::PropertyNode<mgraph::Packet<DynamicArray<Vector,unsigned short>> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
#endif
	// FUNCTION: ENGINE 0x10B3F080
	// NONMATCHING: 71 %, the destructor of the temporary array packet stores a zero into its data word before releasing it, the engine's does not
#ifdef NONMATCHING
	template mgraph::PropertyNode<mgraph::Packet<DynamicArray<mgraph::TriggerData,unsigned short>> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
#endif
	// FUNCTION: ENGINE 0x10B3FD50
	// NONMATCHING: 71 %, the destructor of the temporary array packet stores a zero into its data word before releasing it, the engine's does not
#ifdef NONMATCHING
	template mgraph::PropertyNode<mgraph::Packet<DynamicArray<Complex,unsigned short>> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
#endif
	// FUNCTION: ENGINE 0x10B136A0
	template mgraph::PropertyNode<mgraph::Packet<unsigned int> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
	// FUNCTION: ENGINE 0x10B145C0
	template mgraph::PropertyNode<mgraph::Packet<unsigned __int64> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
	// FUNCTION: ENGINE 0x10B16140
	template mgraph::PropertyNode<mgraph::Packet<Complex> >::PropertyNode(mgraph::Graph*, Name<CaseSensitive64BitKey> const&, mgraph::NodeTypeBase*);
	// FUNCTION: ENGINE 0x10B13860
	template void mgraph::PropertyNode<mgraph::Packet<unsigned int> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B14770
	template void mgraph::PropertyNode<mgraph::Packet<unsigned __int64> >::operator delete(void*);
	// FUNCTION: ENGINE 0x10B16320
	template void mgraph::PropertyNode<mgraph::Packet<Complex> >::operator delete(void*);

	// FUNCTION: ENGINE 0x10B50B20 @ public: virtual void * __thiscall mgraph::PropertyNode<class mgraph::Packet<class om::DynamicArray<class om::String,unsigned short> > >::`scalar deleting destructor'(unsigned int)

	// FUNCTION: ENGINE 0x10B38130 @ public: virtual __thiscall mgraph::PropertyNode<class mgraph::Packet<bool> >::~PropertyNode<class mgraph::Packet<bool> >(void)

	// FUNCTION: ENGINE 0x10B3E0C0 @ public: virtual __thiscall mgraph::PropertyNode<class mgraph::Packet<class om::Vector> >::~PropertyNode<class mgraph::Packet<class om::Vector> >(void)

	// FUNCTION: ENGINE 0x10B14DF0 @ public: virtual __thiscall mgraph::PropertyNode<class mgraph::Packet<unsigned __int64> >::~PropertyNode<class mgraph::Packet<unsigned __int64> >(void)

	// FUNCTION: ENGINE 0x10B169C0 @ public: virtual __thiscall mgraph::PropertyNode<class mgraph::Packet<class om::Complex> >::~PropertyNode<class mgraph::Packet<class om::Complex> >(void)

	// FUNCTION: ENGINE 0x10B416E0 @ public: virtual __thiscall mgraph::PropertyNode<class mgraph::Packet<class om::String> >::~PropertyNode<class mgraph::Packet<class om::String> >(void)
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10B13F50
// FUNCTION: ENGINE 0x10B14040
// FUNCTION: ENGINE 0x10B14EE0
// FUNCTION: ENGINE 0x10B14FC0
// FUNCTION: ENGINE 0x10B16AC0
// FUNCTION: ENGINE 0x10B16BA0
// FUNCTION: ENGINE 0x10B38210
// FUNCTION: ENGINE 0x10B382F0
// FUNCTION: ENGINE 0x10B383A0
// FUNCTION: ENGINE 0x10B39880
// FUNCTION: ENGINE 0x10B39970
// FUNCTION: ENGINE 0x10B39A20
// FUNCTION: ENGINE 0x10B3E370
// FUNCTION: ENGINE 0x10B140F0
// FUNCTION: ENGINE 0x10B15070
// FUNCTION: ENGINE 0x10B16C50
// FUNCTION: ENGINE 0x10B50AE0
// FUNCTION: ENGINE 0x10B15680
// FUNCTION: ENGINE 0x10B41700
