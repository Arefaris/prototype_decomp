#include "code/proto/behaviours/grabbehaviour.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/proto/fightitems/ai/aicodemessages.h"
#include "code/engine/gameobject/gameobjectspawner.h"
#include "code/core/refptr.h"
#include "code/ravenphysics/context.h"

namespace engine
{
	// RTTI: engine::AttachmentParentTeleportedMessage: the attachments of a teleported object hear of it
	struct AttachmentParentTeleportedMessage : public IntrusiveMessage
	{
		AttachmentParentTeleportedMessage() : IntrusiveMessage(0xf, 0xa)
		{
		}
	};
}

namespace proto
{
	// RTTI: the grab messages the behaviour answers (members at the offsets the handlers use; names guessed)
	struct GetGrabSlotsMessage : public GrabMessage
	{
		GrabBehaviour::SlotArray* slots;  // +0xC
	};

	struct GetMountableSlotNameMessage : public GrabMessage
	{
		int unknownC;
		core::Name<core::CaseSensitiveKey> slot;  // +0x10
	};

	struct GetSlotNameForGrabbedObjectMessage : public GrabMessage
	{
		engine::HandleBase object;  // +0xC
		core::Name<core::CaseSensitiveKey> slot;  // +0x10
	};

	struct ReleaseGrabbedObjectMessage : public GrabMessage
	{
		engine::HandleBase object;  // +0xC
	};

	struct SetGrabbedObjectMessage : public GrabMessage
	{
	};

	struct SwapGrabSlotsMessage : public GrabMessage
	{
	};

	// Only its type is looked for here
	class LODAIBehaviour : public engine::Behaviour
	{
	};

#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)
#define PROTO_NAME_OFFSET(type, member) \
	content::MemberOffset((core::Name<core::CaseSensitiveKey>*)&((type*)0)->member, (int)&((type*)0)->member)

	// This unit's own copy of core::RefAssign for the spawn template (the engine keeps one per unit)
	struct SpawnTemplateRef
	{
		static void Assign(content::MetaObjectTemplate*& pointer, content::MetaObjectTemplate* object);
	};

	// FUNCTION: ENGINE 0x102C6DE0
	void SpawnTemplateRef::Assign(content::MetaObjectTemplate*& pointer, content::MetaObjectTemplate* object)
	{
		if (object != 0)
		{
			object->AddRef();
		}
		if (pointer != 0)
		{
			pointer->Release();
		}
		pointer = object;
	}

	// FUNCTION: ENGINE 0x102C7000
	GrabSpawnListEntry::GrabSpawnListEntry() : spawnTemplate(0)
	{
	}

	// FUNCTION: ENGINE 0x102C7880
	GrabSpawnListEntry::GrabSpawnListEntry(const GrabSpawnListEntry& other) : spawnTemplate(0)
	{
		*this = other;
	}

	// FUNCTION: ENGINE 0x102C7040
	GrabSpawnListEntry::~GrabSpawnListEntry()
	{
		core::SafeRelease(spawnTemplate);
	}

	// FUNCTION: ENGINE 0x102C7050
	GrabSpawnListEntry& GrabSpawnListEntry::operator=(const GrabSpawnListEntry& other)
	{
		grabSlot = other.grabSlot;
		SpawnTemplateRef::Assign(spawnTemplate, other.spawnTemplate);
		parentJoint = other.parentJoint;
		parentPositionOffset.x = other.parentPositionOffset.x;
		parentPositionOffset.y = other.parentPositionOffset.y;
		parentPositionOffset.z = other.parentPositionOffset.z;
		parentRotationOffset.x = other.parentRotationOffset.x;
		parentRotationOffset.y = other.parentRotationOffset.y;
		parentRotationOffset.z = other.parentRotationOffset.z;
		childJoint = other.childJoint;
		childPositionOffset.x = other.childPositionOffset.x;
		childPositionOffset.y = other.childPositionOffset.y;
		childPositionOffset.z = other.childPositionOffset.z;
		childRotationOffset.x = other.childRotationOffset.x;
		childRotationOffset.y = other.childRotationOffset.y;
		childRotationOffset.z = other.childRotationOffset.z;
		initialPlaybackNode = other.initialPlaybackNode;
		aICharacter = other.aICharacter;
		return *this;
	}

	// FUNCTION: ENGINE 0x102C68D0
	content::ClassInfo* GrabSpawnListEntry::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::GrabSpawnListEntry";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102C6910
	content::ClassInfo* GrabBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "GrabBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102C6950
	content::ClassInfo* GrabAutoSpawnBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::GrabAutoSpawnBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102CA0F0
	content::ClassInfo* GrabSlot::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::GrabSlot";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102CA310
	content::ClassInfo* GrabSelectionBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::GrabSelectionBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102C84D0
	content::MemberList* GrabSpawnListEntry::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetNameMetaType<GrabSpawnListEntry>(true, true, "p"),
				PROTO_NAME_OFFSET(GrabSpawnListEntry, grabSlot), "grabSlot" },
			{ content::GetReferenceMetaType<GrabSpawnListEntry, content::MetaObjectTemplate>("p"),
				PROTO_OFFSET(GrabSpawnListEntry, spawnTemplate), "spawnTemplate" },
			{ content::GetMemberNameMetaType<GrabSpawnListEntry, 1>(true, true, "p"),
				PROTO_NAME_OFFSET(GrabSpawnListEntry, parentJoint), "parentJoint" },
			{ content::GetMemberVectorMetaType<GrabSpawnListEntry, 0>("p"), 0x18, "parentPositionOffset" },
			{ content::GetMemberVectorMetaType<GrabSpawnListEntry, 1>("p"), 0x24, "parentRotationOffset" },
			{ content::GetMemberNameMetaType<GrabSpawnListEntry, 2>(true, true, "p"),
				PROTO_NAME_OFFSET(GrabSpawnListEntry, childJoint), "childJoint" },
			{ content::GetMemberVectorMetaType<GrabSpawnListEntry, 2>("p"), 0x38, "childPositionOffset" },
			{ content::GetMemberVectorMetaType<GrabSpawnListEntry, 3>("p"), 0x44, "childRotationOffset" },
			{ content::GetMemberPrimitiveMetaType<GrabSpawnListEntry, bool, 0>("p"),
				PROTO_OFFSET(GrabSpawnListEntry, aICharacter), "aICharacter" },
			{ content::GetMemberNameMetaType<GrabSpawnListEntry, 3>(true, true, "p"),
				PROTO_NAME_OFFSET(GrabSpawnListEntry, initialPlaybackNode), "initialPlaybackNode" }
		};
		sList.members = sMembers;
		sList.count = 10;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102C8730
	content::MemberList* GrabBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, GrabBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetArrayDynamicMetaType<GrabBehaviour, SlotArray>(content::GetClassMetaType<GrabSlot>(), "pn"),
				PROTO_OFFSET(GrabBehaviour, grabSlots), "grabSlots" },
			{ content::GetNameMetaType<GrabBehaviour>(true, true, "p"),
				PROTO_NAME_OFFSET(GrabBehaviour, mountableSlot), "mountableSlot" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102C9800
	content::MemberList* GrabAutoSpawnBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, GrabAutoSpawnBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetArrayDynamicMetaType<GrabAutoSpawnBehaviour, SpawnArray>(
				content::GetClassMetaType<GrabSpawnListEntry>(), "p"),
				PROTO_OFFSET(GrabAutoSpawnBehaviour, autoSpawnList), "autoSpawnList" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102CA1F0
	content::MemberList* GrabSlot::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetNameMetaType<GrabSlot>(true, true, "pn"), PROTO_NAME_OFFSET(GrabSlot, name), "name" },
			{ content::GetMemberPrimitiveMetaType<GrabSlot, bool, 0>("pn"), PROTO_OFFSET(GrabSlot, temporary),
				"temporary" },
			{ content::GetMemberPrimitiveMetaType<GrabSlot, bool, 1>("pn"), PROTO_OFFSET(GrabSlot, wakeUpPhysics),
				"wakeUpPhysics" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102CB320
	content::MemberList* GrabSelectionBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<GrabBehaviour>();
		static content::BaseClassCasterImpl<GrabBehaviour, GrabSelectionBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<GrabSelectionBehaviour, float, 0>("p"),
				PROTO_OFFSET(GrabSelectionBehaviour, range), "range" },
			{ content::GetMemberPrimitiveMetaType<GrabSelectionBehaviour, unsigned int, 0>("p"),
				PROTO_OFFSET(GrabSelectionBehaviour, allowedNavmeshAreas), "allowedNavmeshAreas" },
			{ content::GetReferenceMetaType<GrabSelectionBehaviour, ravenphysics::IntersectionPropertiesLoader>("p"),
				PROTO_OFFSET(GrabSelectionBehaviour, grabbableIntersectionProperties),
				"grabbableIntersectionProperties" },
			{ content::GetMemberVectorMetaType<GrabSelectionBehaviour, 0>("p"), 0x40, "closeRangeOffset" },
			{ content::GetMemberVectorMetaType<GrabSelectionBehaviour, 1>("p"), 0x4C, "longRangeOffset" },
			{ content::GetMemberPrimitiveMetaType<GrabSelectionBehaviour, float, 1>("p"),
				PROTO_OFFSET(GrabSelectionBehaviour, minimumMassToGrab), "minimumMassToGrab" }
		};
		sList.members = sMembers;
		sList.count = 6;
		return &sList;
	}
	// FUNCTION: ENGINE 0x102C9E60
	GrabAutoSpawnBehaviour::GrabAutoSpawnBehaviour(engine::GameObject* newOwner) : engine::Behaviour(newOwner)
	{
		Listen(0x1F, true);
		Listen(0x2F, true);
	}

	// FUNCTION: ENGINE 0x102C9EB0
	GrabAutoSpawnBehaviour::~GrabAutoSpawnBehaviour()
	{
		int count = autoSpawnList.Size();
		for (int i = 0; i < count; i++)
		{
			GrabSpawnListEntry* entry = autoSpawnList.begin + i;
			if (entry->aICharacter)
			{
				GetGrabbedObjectMessage message(&entry->grabSlot);
				owner->SendMessage(&message);
				engine::GameObjectHandle handle = message.grabbed;
				if (handle.IsValid())
				{
					handle.DeferUpdate(false);
				}
			}
		}
	}

	// FUNCTION: ENGINE 0x102C9BB0
	GrabBehaviour::GrabBehaviour(engine::GameObject* newOwner) : engine::Behaviour(newOwner)
	{
		Listen(0x1F, true);
		Listen(2, true);
		Listen(0xF, true);
		Listen(0x1A, true);
		Listen(0x19, true);
		Listen(7, true);
	}

	// FUNCTION: ENGINE 0x102CA590
	GrabSelectionBehaviour::~GrabSelectionBehaviour()
	{
		core::SafeRelease(grabbableIntersectionProperties);
	}

	// FUNCTION: ENGINE 0x102CA3B0
	void GrabSelectionBehaviour::ClearTarget()
	{
		unknown28.index = 0xFFFF;
		unknown28.serial = 0;
	}

	// FUNCTION: ENGINE 0x102CA4F0
	// NONMATCHING: the members are stored in the engine's order, but it clears eax after the first store and moves this into
	// ecx just before the last one (55.9 %)
#ifdef NONMATCHING
	GrabSelectionBehaviour::GrabSelectionBehaviour(engine::GameObject* newOwner) : GrabBehaviour(newOwner)
	{
		range = gTen;
		timer = 0.0f;
		unknown34 = false;
		grabbableIntersectionProperties = 0;
		allowedNavmeshAreas = 0;
		closeRangeOffset.x = 0.0f;
		closeRangeOffset.y = 0.0f;
		closeRangeOffset.z = 0.0f;
		longRangeOffset.x = 0.0f;
		longRangeOffset.y = 0.0f;
		longRangeOffset.z = 0.0f;
		minimumMassToGrab = 0.0f;
		ClearTarget();
		Listen(0x1F, true);
		Listen(2, true);
	}
#endif

	// FUNCTION: ENGINE 0x102CA360
	void GrabSelectionBehaviour::Update(float dt, unsigned short mask)
	{
		float previous = timer;
		timer = previous - dt;
		if (previous - dt < 0.0f)
		{
			timer = 0.0f;
			Listen2(4, false);
		}
	}

	// FUNCTION: ENGINE 0x102C7120
	int GrabBehaviour::FindSlot(const core::Name<core::CaseSensitiveKey>& name)
	{
		int count = grabSlots.Size();
		int i = 0;
		if (0 < count)
		{
			GrabSlot* slot = grabSlots.begin;
			do
			{
				if (slot->name == name)
				{
					return i;
				}
				i++;
				slot++;
			}
			while (i < count);
		}
		return -1;
	}

	// FUNCTION: ENGINE 0x102C7180
	engine::HandleBase GrabBehaviour::GetSlotHandle(const core::Name<core::CaseSensitiveKey>& name)
	{
		int index = FindSlot(name);
		if (index >= 0 && index < (int)grabSlots.Size())
		{
			return grabSlots[index].held;
		}
		return engine::HandleBase();
	}

	// FUNCTION: ENGINE 0x102C6990
	void GrabBehaviour::GetGrabSlots(GetGrabSlotsMessage* message)
	{
		message->slots = &grabSlots;
	}

	// FUNCTION: ENGINE 0x102C71E0
	void GrabBehaviour::GetGrabbedObject(GetGrabbedObjectMessage* message)
	{
		message->grabbed = (const engine::GameObjectHandle&)GetSlotHandle(*message->slot);
	}

	// FUNCTION: ENGINE 0x102C7270
	void GrabBehaviour::GetMountableSlotName(GetMountableSlotNameMessage* message)
	{
		message->slot = mountableSlot;
	}

	// FUNCTION: ENGINE 0x102C7210
	void GrabBehaviour::GetSlotNameForGrabbedObject(GetSlotNameForGrabbedObjectMessage* message)
	{
		int count = grabSlots.Size();
		for (int i = 0; i < count; i++)
		{
			if (grabSlots[i].held == message->object)
			{
				message->slot = grabSlots[i].name;
				return;
			}
		}
	}

	// FUNCTION: ENGINE 0x102C7ED0
	void GrabBehaviour::ReleaseGrabbedObject(ReleaseGrabbedObjectMessage* message)
	{
		GrabSlot* end = grabSlots.end;
		engine::HandleBase object = message->object;
		int index = 0;
		for (GrabSlot* slot = grabSlots.begin; slot != end; slot++, index++)
		{
			if (slot->held == object)
			{
				Release(index, true);
			}
		}
		Unknown102C78D0();
	}

	// FUNCTION: ENGINE 0x102C8070
	void GrabBehaviour::ReleaseTemporary()
	{
		int count = grabSlots.Size();
		for (int i = 0; i < count; i++)
		{
			if (grabSlots[i].temporary)
			{
				Release(i, false);
			}
		}
		Unknown102C78D0();
	}

	// FUNCTION: ENGINE 0x102C8140
	void GrabBehaviour::SendToHeldWithoutLod(engine::Message* message)
	{
		for (GrabSlot* slot = grabSlots.begin; slot != grabSlots.end; slot++)
		{
			engine::GameObject* object = ((const engine::GameObjectHandle&)slot->held).Get();
			if (object != 0 && !object->behaviours.IsActiveOfType(typeid(LODAIBehaviour)))
			{
				object->SendMessage(message);
			}
		}
	}

	// FUNCTION: ENGINE 0x102C8840
	void GrabBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 0x1f:
			switch ((unsigned short)message->id)
			{
			case 0:
				GetGrabbedObject(static_cast<GetGrabbedObjectMessage*>(message));
				break;
			case 1:
				SetGrabbedObject(static_cast<SetGrabbedObjectMessage*>(message));
				break;
			case 2:
				ReleaseGrabbedObject(static_cast<ReleaseGrabbedObjectMessage*>(message));
				break;
			case 3:
				GetGrabSlots(static_cast<GetGrabSlotsMessage*>(message));
				break;
			case 4:
				GetMountableSlotName(static_cast<GetMountableSlotNameMessage*>(message));
				break;
			case 5:
				GetSlotNameForGrabbedObject(static_cast<GetSlotNameForGrabbedObjectMessage*>(message));
				break;
			case 6:
				SwapGrabSlots(static_cast<SwapGrabSlotsMessage*>(message));
				break;
			}
			break;
		case 0xf:
			switch (message->id)
			{
			case 4:
			{
				engine::IntrusiveMessage forward(0xf, 5);
				SendToHeld(&forward);
				SendToHeld(message);
				break;
			}
			}
			break;
		case 0x1a:
		{
			engine::AttachmentParentTeleportedMessage forward;
			SendToHeld(&forward);
			break;
		}
		case 2:
			ReleaseTemporary();
			break;
		case 0x19:
			SendToHeld(message);
			break;
		case 7:
			if (message->id == 7)
			{
				SendToHeld(message);
			}
			else if (message->id == 6)
			{
				SendToHeldWithoutLod(message);
			}
			break;
		}
	}

	// FUNCTION: ENGINE 0x102C80D0
	void GrabBehaviour::SendToHeld(engine::Message* message)
	{
		for (GrabSlot* slot = grabSlots.begin; slot != grabSlots.end; slot++)
		{
			engine::GameObject* object = ((const engine::GameObjectHandle&)slot->held).Get();
			if (object != 0)
			{
				object->SendMessage(message);
			}
		}
	}

	// FUNCTION: ENGINE 0x102C98E0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void GrabAutoSpawnBehaviour::Slot1()
	{
		Unknown102C8A50();
	}
#endif

	// FUNCTION: ENGINE 0x102C6B70
	void Unknown102C6B70()
	{
	}

	// FUNCTION: ENGINE 0x102C76A0
	void Unknown102C76A0()
	{
	}

	// FUNCTION: ENGINE 0x102C82E0
	void Unknown102C82E0()
	{
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x102C69E0
// FUNCTION: ENGINE 0x102C6A20
// FUNCTION: ENGINE 0x102C6AF0
// FUNCTION: ENGINE 0x102C6B80
// FUNCTION: ENGINE 0x102C6BC0
// FUNCTION: ENGINE 0x102C6C00
// FUNCTION: ENGINE 0x102C6C40
// FUNCTION: ENGINE 0x102C6C80
// FUNCTION: ENGINE 0x102C6CC0
// FUNCTION: ENGINE 0x102C6D00
// FUNCTION: ENGINE 0x102C6D40
// FUNCTION: ENGINE 0x102C6D80
// FUNCTION: ENGINE 0x102C6D90
// FUNCTION: ENGINE 0x102C6DD0
// FUNCTION: ENGINE 0x102C6E20
// FUNCTION: ENGINE 0x102C6E30
// FUNCTION: ENGINE 0x102C6F80
// FUNCTION: ENGINE 0x102C6F90
// FUNCTION: ENGINE 0x102C6FC0
// FUNCTION: ENGINE 0x102C6FD0
// FUNCTION: ENGINE 0x102C7110
// FUNCTION: ENGINE 0x102C7380
// FUNCTION: ENGINE 0x102C73C0
// FUNCTION: ENGINE 0x102C73D0
// FUNCTION: ENGINE 0x102C73F0
// FUNCTION: ENGINE 0x102C7410
// FUNCTION: ENGINE 0x102C7430
// FUNCTION: ENGINE 0x102C7490
// FUNCTION: ENGINE 0x102C74A0
// FUNCTION: ENGINE 0x102C74D0
// FUNCTION: ENGINE 0x102C7500
// FUNCTION: ENGINE 0x102C7520
// FUNCTION: ENGINE 0x102C7530
// FUNCTION: ENGINE 0x102C7560
// FUNCTION: ENGINE 0x102C7580
// FUNCTION: ENGINE 0x102C75E0
// FUNCTION: ENGINE 0x102C7630
// FUNCTION: ENGINE 0x102C7650
// FUNCTION: ENGINE 0x102C7670
// FUNCTION: ENGINE 0x102C76B0
// FUNCTION: ENGINE 0x102C76F0
// FUNCTION: ENGINE 0x102C7750
// FUNCTION: ENGINE 0x102C7790
// FUNCTION: ENGINE 0x102C81C0
// FUNCTION: ENGINE 0x102C8220
// FUNCTION: ENGINE 0x102C8280
// FUNCTION: ENGINE 0x102C82F0
// FUNCTION: ENGINE 0x102C83F0
// FUNCTION: ENGINE 0x102C8460
// FUNCTION: ENGINE 0x102C94E0
// FUNCTION: ENGINE 0x102C9580
// FUNCTION: ENGINE 0x102C95B0
// FUNCTION: ENGINE 0x102C96F0
// FUNCTION: ENGINE 0x102C9950
// FUNCTION: ENGINE 0x102C99A0
// FUNCTION: ENGINE 0x102C9CD0
// FUNCTION: ENGINE 0x102C9D80
// FUNCTION: ENGINE 0x102C9DF0
// FUNCTION: ENGINE 0x102C9FF0
// FUNCTION: ENGINE 0x102CA130
// FUNCTION: ENGINE 0x102CA170
// FUNCTION: ENGINE 0x102CA1B0
// FUNCTION: ENGINE 0x102CA3F0
// FUNCTION: ENGINE 0x102CA430
// FUNCTION: ENGINE 0x102CA4B0
// FUNCTION: ENGINE 0x102CA4C0
// FUNCTION: ENGINE 0x102CA980
// FUNCTION: ENGINE 0x102CA9C0
// FUNCTION: ENGINE 0x102CAA00
// FUNCTION: ENGINE 0x102CB2C0

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x102C7350
// FUNCTION: ENGINE 0x102C7360
// FUNCTION: ENGINE 0x102C77F0
// FUNCTION: ENGINE 0x102C8450
// FUNCTION: ENGINE 0x102C9550
// FUNCTION: ENGINE 0x102C96B0
// FUNCTION: ENGINE 0x102C97A0
// FUNCTION: ENGINE 0x102C9C90
// FUNCTION: ENGINE 0x102CA0C0

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x102C7370
// FUNCTION: ENGINE 0x102C98F0
// FUNCTION: ENGINE 0x102C9E30
// FUNCTION: ENGINE 0x10D82950
// FUNCTION: ENGINE 0x10D82960

// Kept copies this unit emits
// FUNCTION: ENGINE 0x102CAA40
// FUNCTION: ENGINE 0x102C9740
// FUNCTION: ENGINE 0x102C9910
// FUNCTION: ENGINE 0x102C6890
