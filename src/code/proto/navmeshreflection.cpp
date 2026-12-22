#include "code/proto/navmeshreflection.h"

namespace content
{
	static const EnumValue sAreaTypeValues[] =
	{
		{ "unknown", 0 },
		{ "intersection", 1 },
		{ "road", 2 },
		{ "crosswalk", 3 },
		{ "sidewalk", 4 },
		{ "crosswalkCorner", 5 },
		{ "Allyway", 6 },
		{ "rooftop", 7 },
		{ "stairway", 8 },
		{ "NoSpawn", 9 }
	};

	// FUNCTION: ENGINE 0x10567E10
	template<> void EnumInfo<proto::Area::AreaType>::Get(const char** name, const EnumValue** values, int* count,
		const char** code)
	{
		*name = "proto::Area::AreaType";
		*code = "p";
		*values = sAreaTypeValues;
		*count = 10;
	}

	// FUNCTION: ENGINE 0x10568720
	void Unknown10568720()
	{
	}

	// FUNCTION: ENGINE 0x105687B0
	void Unknown105687B0()
	{
	}

	// FUNCTION: ENGINE 0x10568830
	void Unknown10568830()
	{
	}

	// FUNCTION: ENGINE 0x105688B0
	void Unknown105688B0()
	{
	}

	// FUNCTION: ENGINE 0x1056A020
	void Unknown1056A020()
	{
	}

	// FUNCTION: ENGINE 0x1056A030
	void Unknown1056A030()
	{
	}

	// FUNCTION: ENGINE 0x1056A040
	void Unknown1056A040()
	{
	}

	// FUNCTION: ENGINE 0x10568E00
	bool Unknown10568E00()
	{
		return false;
	}

	// FUNCTION: ENGINE 0x10568E10
	void Unknown10568E10()
	{
	}

	// FUNCTION: ENGINE 0x10568E20
	void Unknown10568E20()
	{
	}

	// FUNCTION: ENGINE 0x10568E30
	void Unknown10568E30()
	{
	}
}

namespace proto
{
#define PROTO_OFFSET(type, member) 	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x10567D90
	content::ClassInfo* HackVector::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HackVector";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10567E50
	content::ClassInfo* Area::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::Area";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10567DD0
	content::ClassInfo* AmbientNavMesh::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::AmbientNavMesh";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10567E90
	content::ClassInfo* LaneData::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::LaneData";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10567ED0
	content::ClassInfo* Edge::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::Edge";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10567F10
	void Unknown10567F10()
	{
	}
}

namespace proto
{
	// FUNCTION: ENGINE 0x1056AB70
	content::MemberList* HackVector::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<HackVector, float, 0>("p"), PROTO_OFFSET(HackVector, x), "x" },
			{ content::GetMemberPrimitiveMetaType<HackVector, float, 1>("p"), PROTO_OFFSET(HackVector, y), "y" },
			{ content::GetMemberPrimitiveMetaType<HackVector, float, 2>("p"), PROTO_OFFSET(HackVector, z), "z" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1056CB40
	content::MemberList* Edge::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<Edge, unsigned short, 0>("p"), PROTO_OFFSET(Edge, start), "start" },
			{ content::GetMemberPrimitiveMetaType<Edge, unsigned short, 1>("p"), PROTO_OFFSET(Edge, ajacentArea),
				"ajacentArea" },
			{ content::GetMemberPrimitiveMetaType<Edge, unsigned short, 2>("p"), PROTO_OFFSET(Edge, intersectionIndex),
				"intersectionIndex" },
			{ content::GetMemberPrimitiveMetaType<Edge, unsigned char, 3>("p"), PROTO_OFFSET(Edge, numLanes),
				"numLanes" },
			{ content::GetArrayDynamicMetaType<Edge, LaneDataArray>(content::GetClassMetaType<LaneData>(), "p"),
				PROTO_OFFSET(Edge, laneData), "laneData" }
		};
		sList.members = sMembers;
		sList.count = 5;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1056D7F0
	content::MemberList* Area::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<Area, unsigned short, 0>("p"), PROTO_OFFSET(Area, index), "index" },
			{ content::GetEnumMetaType<AreaType>(), 0x20, "type" },
			{ content::GetArrayDynamicMetaType<Area, EdgeArray>(content::GetClassMetaType<Edge>(), "p"),
				PROTO_OFFSET(Area, edges), "edges" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1056DFA0
	content::MemberList* AmbientNavMesh::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetArrayDynamicMetaType<AmbientNavMesh, HackVectorArray>(content::GetClassMetaType<HackVector>(),
				"p"), PROTO_OFFSET(AmbientNavMesh, vertices), "vertices" },
			{ content::GetArrayDynamicMetaType<AmbientNavMesh, JointNameArray>(
				content::GetNameMetaType<AmbientNavMesh>(true, true, "p"), "p"),
				PROTO_OFFSET(AmbientNavMesh, intersectionNames), "intersectionNames" },
			{ content::GetArrayDynamicMetaType<AmbientNavMesh, AreaArray>(content::GetClassMetaType<Area>(), "p"),
				PROTO_OFFSET(AmbientNavMesh, areas), "areas" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10567F20
	LaneData::LaneData() : currentLane(0), nextEdge(0), nextLane(0), nextLightIndex(0), active(1)
	{
	}

	// FUNCTION: ENGINE 0x10567F40
	void LaneData::SetNextLightIndex(char value)
	{
		nextLightIndex = value;
	}

	// FUNCTION: ENGINE 0x10567F60
	char LaneData::GetNextLightIndex() const
	{
		return nextLightIndex;
	}

	// FUNCTION: ENGINE 0x10567F70
	void LaneData::SetActive(bool value)
	{
		active = value;
	}

	// FUNCTION: ENGINE 0x10567F90
	bool LaneData::GetActive() const
	{
		return active;
	}

	// FUNCTION: ENGINE 0x1056C190
	content::MemberList* LaneData::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<LaneData, char, 0>("p"), PROTO_OFFSET(LaneData, currentLane),
				"currentLane" },
			{ content::GetMemberPrimitiveMetaType<LaneData, char, 1>("p"), PROTO_OFFSET(LaneData, nextEdge),
				"nextEdge" },
			{ content::GetMemberPrimitiveMetaType<LaneData, char, 2>("p"), PROTO_OFFSET(LaneData, nextLane),
				"nextLane" },
			{ content::GetMemberMetaType<LaneData, char>(&LaneData::GetNextLightIndex, &LaneData::SetNextLightIndex, "p"),
				0, "nextLightIndex" },
			{ content::GetMemberMetaType<LaneData, bool>(&LaneData::GetActive, &LaneData::SetActive, "p"), 0,
				"active" }
		};
		sList.members = sMembers;
		sList.count = 5;
		return &sList;
	}
}

namespace content
{
#define PROTO_NAV_HELPER_SLOTS(ArrayType) 	int ArrayDynamicHelper<ArrayType>::Size(void* array) 	{ 		return ((ArrayType*)array)->Size(); 	} 	void* ArrayDynamicHelper<ArrayType>::Get(void* array, int index) 	{ 		return ((ArrayType*)array)->begin + index; 	} 	void* ArrayDynamicHelper<ArrayType>::GetConst(void* array, int index) 	{ 		return ((ArrayType*)array)->begin + index; 	} 	int ArrayDynamicHelper<ArrayType>::Capacity(void* array) 	{ 		return ((ArrayType*)array)->Capacity(); 	}

#define PROTO_NAV_HELPER_EXPAND(ArrayType, allocate) 	void ArrayDynamicHelper<ArrayType>::Expand(void* array, unsigned int count) 	{ 		ArrayType* a = (ArrayType*)array; 		if (a->Capacity() == 0) 		{ 			allocate; 		} 		else if (count + a->Size() > a->Capacity()) 		{ 			a->Reserve(count + a->Size()); 		} 	}

	PROTO_NAV_HELPER_EXPAND(proto::LaneDataArray, a->Allocate(count))
	PROTO_NAV_HELPER_EXPAND(proto::EdgeArray, a->Create(count))
	PROTO_NAV_HELPER_EXPAND(proto::AreaArray, a->Allocate(count))
	PROTO_NAV_HELPER_EXPAND(proto::HackVectorArray, a->Allocate(count))

	PROTO_NAV_HELPER_SLOTS(proto::LaneDataArray)
	PROTO_NAV_HELPER_SLOTS(proto::EdgeArray)
	PROTO_NAV_HELPER_SLOTS(proto::AreaArray)
	PROTO_NAV_HELPER_SLOTS(proto::HackVectorArray)
}

namespace container
{
	template<> struct ArrayEraseInline<proto::LaneData>
	{
		enum
		{
			value = 3
		};
	};

	template<> struct ArrayEraseInline<proto::HackVector>
	{
		enum
		{
			value = 3
		};
	};

	template<> struct ArrayEraseInline<proto::Edge>
	{
		enum
		{
			value = 4
		};
	};

	template<> struct ArrayEraseInline<proto::Area>
	{
		enum
		{
			value = 4
		};
	};

	// The insertion of these two calls the engine's own ShiftUp
	template<> void ArrayDynamic<proto::HackVector, AllocatorNew>::ShiftUp(proto::HackVector* position, int count);
	template<> void ArrayDynamic<proto::Edge, AllocatorNew>::ShiftUp(proto::Edge* position, int count);

	// The engine's own copy loops of the edges
	template<> proto::Edge* CopyRangeEnd<proto::Edge>(proto::Edge* first, proto::Edge* last, proto::Edge* dest);
	template<> proto::Edge* ConstructFill<proto::Edge>(proto::Edge* first, unsigned int count, const proto::Edge& value);
}

namespace content
{
#define PROTO_NAV_HELPER_ERASE(ArrayType) \
	void ArrayDynamicHelper<ArrayType>::Erase(void* array, int index, int unused) \
	{ \
		ArrayType* a = (ArrayType*)array; \
		a->Erase(a->begin + index); \
	}

	// FUNCTION: ENGINE 0x1056BCF0
	PROTO_NAV_HELPER_ERASE(proto::LaneDataArray)

	// FUNCTION: ENGINE 0x1056C840
	PROTO_NAV_HELPER_ERASE(proto::HackVectorArray)

	// FUNCTION: ENGINE 0x1056E0F0
	PROTO_NAV_HELPER_ERASE(proto::EdgeArray)

	// FUNCTION: ENGINE 0x1056EA30
	void ArrayDynamicHelper<proto::AreaArray>::Erase(void* array, int index, int unused)
	{
		proto::AreaArray* a = (proto::AreaArray*)array;
		proto::Area* position = a->begin + index;
		container::CopyRangeEnd(position + 1, a->end, position);
		a->end--;
		container::Destroy(a->end);
	}

	// FUNCTION: ENGINE 0x1056D520
	void ArrayDynamicHelper<proto::LaneDataArray>::Insert(void* array, int index, int unused)
	{
		proto::LaneDataArray* a = (proto::LaneDataArray*)array;
		if (a->Size() >= a->Capacity())
		{
			a->Reserve(a->Size() + 1);
		}
		proto::LaneData* position = a->begin + index;
		static proto::LaneData sDefault;
		proto::LaneData* from = a->end;
		if (from + 1 <= a->capacity)
		{
			proto::LaneData* to = from + 1;
			a->end = to;
			while (from != position)
			{
				from--;
				to--;
				if (to != 0)
				{
					*to = *from;
				}
			}
			if (position != 0)
			{
				*position = sDefault;
			}
		}
	}

	// FUNCTION: ENGINE 0x1056DB00
	void ArrayDynamicHelper<proto::HackVectorArray>::Insert(void* array, int index, int unused)
	{
		proto::HackVectorArray* a = (proto::HackVectorArray*)array;
		if (a->Size() >= a->Capacity())
		{
			a->Reserve(a->Size() + 1);
		}
		proto::HackVector* position = a->begin + index;
		static proto::HackVector sDefault;
		a->Insert(position, sDefault);
	}

	// FUNCTION: ENGINE 0x1056E680
	void ArrayDynamicHelper<proto::EdgeArray>::Insert(void* array, int index, int unused)
	{
		proto::EdgeArray* a = (proto::EdgeArray*)array;
		if (a->Size() >= a->Capacity())
		{
			a->Reserve(a->Size() + 1);
		}
		proto::Edge* position = a->begin + index;
		static proto::Edge sDefault;
		a->Insert(position, 1, sDefault);
	}
}

// Kept copies (template instances and wrappers of this unit):
// FUNCTION: ENGINE 0x10569E60
// FUNCTION: ENGINE 0x10569EA0
// FUNCTION: ENGINE 0x10569EE0
// FUNCTION: ENGINE 0x1056A6E0
// FUNCTION: ENGINE 0x1056A700
// FUNCTION: ENGINE 0x1056A720
// FUNCTION: ENGINE 0x1056A740
// FUNCTION: ENGINE 0x1056A760
// FUNCTION: ENGINE 0x1056A780
// FUNCTION: ENGINE 0x1056B880
// FUNCTION: ENGINE 0x1056B900
// FUNCTION: ENGINE 0x10569D60
// FUNCTION: ENGINE 0x10569DA0
// FUNCTION: ENGINE 0x10569DE0
// FUNCTION: ENGINE 0x10569F20
// FUNCTION: ENGINE 0x10569F60
// FUNCTION: ENGINE 0x10569FA0
// FUNCTION: ENGINE 0x10569FE0
// FUNCTION: ENGINE 0x10569E20
// FUNCTION: ENGINE 0x10568920
// FUNCTION: ENGINE 0x10568940
// FUNCTION: ENGINE 0x10568960
// FUNCTION: ENGINE 0x105688C0
// FUNCTION: ENGINE 0x10568910
// FUNCTION: ENGINE 0x105688D0
// FUNCTION: ENGINE 0x10568590
// FUNCTION: ENGINE 0x1056B980
// FUNCTION: ENGINE 0x1056B820
// FUNCTION: ENGINE 0x1056B700
// FUNCTION: ENGINE 0x1056B760
// FUNCTION: ENGINE 0x1056B7C0
// FUNCTION: ENGINE 0x1056B670
// FUNCTION: ENGINE 0x1056C7D0
// FUNCTION: ENGINE 0x1056A4F0
// FUNCTION: ENGINE 0x1056A510
// FUNCTION: ENGINE 0x1056A7E0
// FUNCTION: ENGINE 0x1056A800
// FUNCTION: ENGINE 0x1056A450
// FUNCTION: ENGINE 0x1056A4A0
// FUNCTION: ENGINE 0x1056A480
// FUNCTION: ENGINE 0x1056A6B0
// FUNCTION: ENGINE 0x1056A210
// FUNCTION: ENGINE 0x1056A250
// FUNCTION: ENGINE 0x1056A230
// FUNCTION: ENGINE 0x1056A690
// FUNCTION: ENGINE 0x1056A610
// FUNCTION: ENGINE 0x1056A080
// FUNCTION: ENGINE 0x1056A640
// FUNCTION: ENGINE 0x1056A660
// FUNCTION: ENGINE 0x105689B0
// FUNCTION: ENGINE 0x105689E0
// FUNCTION: ENGINE 0x10568A20
// FUNCTION: ENGINE 0x10568DF0
// FUNCTION: ENGINE 0x1056C910
// FUNCTION: ENGINE 0x1056E400
// FUNCTION: ENGINE 0x1056EC00
// FUNCTION: ENGINE 0x1056C8A0
// FUNCTION: ENGINE 0x1056A270
// FUNCTION: ENGINE 0x1056A530
// FUNCTION: ENGINE 0x1056BD40
// FUNCTION: ENGINE 0x1056A280
// FUNCTION: ENGINE 0x10568730
// FUNCTION: ENGINE 0x1056A130
// FUNCTION: ENGINE 0x1056A100
// FUNCTION: ENGINE 0x1056A0A0
// FUNCTION: ENGINE 0x10568570
// FUNCTION: ENGINE 0x1056A310
// FUNCTION: ENGINE 0x1056A2B0
// FUNCTION: ENGINE 0x1056A050
// FUNCTION: ENGINE 0x1056A200
// FUNCTION: ENGINE 0x1056A440
// FUNCTION: ENGINE 0x1056A4E0

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x102EA830
// FUNCTION: ENGINE 0x102EA850
// FUNCTION: ENGINE 0x102EA870
// FUNCTION: ENGINE 0x102EAAD0
// FUNCTION: ENGINE 0x102ECE00
// FUNCTION: ENGINE 0x102ED230
// FUNCTION: ENGINE 0x102ED5A0
// Kept copies of inline, template and compiler-generated functions of this unit:
// FUNCTION: ENGINE 0x10568950
// FUNCTION: ENGINE 0x1056E4F0
// FUNCTION: ENGINE 0x1056DAC0
// FUNCTION: ENGINE 0x102930B0
// FUNCTION: ENGINE 0x10293160
// FUNCTION: ENGINE 0x1056C020
// FUNCTION: ENGINE 0x1056E2E0
// FUNCTION: ENGINE 0x1056E760
