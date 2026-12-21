#include "code/proto/behaviours/anchortogroundbehaviour.h"
#include "code/engine/physics/physicsmessages.h"
#include "code/ravenphysics/constraints/constraints.h"
#include "code/ravenphysics/context.h"

namespace engine
{
	extern content::ObjectName gPhysicsObjectAttributeName;
}

namespace proto
{
	extern content::ObjectName gDrawableAttributeName;

#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)
#define PROTO_NAME_OFFSET(type, member) \
	content::MemberOffset((core::Name<core::CaseSensitiveKey>*)&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x10061490
	AnchorToGroundBehaviour::AnchorToGroundBehaviour(engine::GameObject* newOwner) : engine::Behaviour(newOwner),
		physicsObjectAttribute(0), drawableAttribute(0), offset(math::kZeroVector), unknown20(math::kZeroVector),
		unknown2C(math::kZeroVector), stayAnchored(false), anchorToJointOrientationOffset(0.0f)
	{
		Listen(0x2f, true);
		Listen(2, true);
		Listen(0x1a, true);
	}

	// FUNCTION: ENGINE 0x10060530
	void AnchorToGroundBehaviour::WakeUp()
	{
		engine::PhysicsWakeUpMessage message(false);
		owner->SendMessage(&message);
	}

	// FUNCTION: ENGINE 0x10060580
	void AnchorToGroundBehaviour::ResetIntersection(bool keep)
	{
		if (!keep)
		{
			engine::SetIntersectionPropertiesMessage message(0, false, 1, false);
			owner->SendMessage(&message);
		}
	}

	// FUNCTION: ENGINE 0x10061110
	void AnchorToGroundBehaviour::SetPhysicsEnabled(bool enabled)
	{
		engine::PhysicsSetEnabledMessage message(enabled);
		owner->SendMessage(&message);
		if (enabled)
		{
			WakeUp();
		}
	}

	// FUNCTION: ENGINE 0x100605E0
	// NONMATCHING: the engine ends with a jump to SetPointA that reuses the incoming argument; ours pushes the argument
	// before the lookup of the constraint and calls (60.5 %)
#ifdef NONMATCHING
	void AnchorToGroundBehaviour::SetAnchorPoint(const math::Vector* point)
	{
		if (ballInSocketHandle.IsValid())
		{
			ravenphysics::ConstraintBallInSocket* ball = static_cast<ravenphysics::ConstraintBallInSocket*>(ballInSocketHandle.GetObject());
			ball->SetPointA(point);
		}
	}
#endif

	// FUNCTION: ENGINE 0x10060450
	// NONMATCHING: the engine keeps the handle in esi and the context in edi in all three blocks, ours swaps them in the
	// second and the third (91.1 %)
#ifdef NONMATCHING
	void AnchorToGroundBehaviour::ReleaseConstraints()
	{
		ravenphysics::CollisionHandle* handle = &alignHandleA;
		if (handle->IsValid())
		{
			ravenphysics::Context* context = ravenphysics::gContext;
			if (context)
			{
				ravenphysics::CollisionHandle copy = *handle;
				context->RemoveCollisionObject(copy.GetObject());
			}
			handle->Destroy();
		}
		handle = &alignHandleB;
		if (handle->IsValid())
		{
			ravenphysics::Context* context = ravenphysics::gContext;
			if (context)
			{
				ravenphysics::CollisionHandle copy = *handle;
				context->RemoveCollisionObject(copy.GetObject());
			}
			handle->Destroy();
		}
		handle = &ballInSocketHandle;
		if (handle->IsValid())
		{
			ravenphysics::Context* context = ravenphysics::gContext;
			if (context)
			{
				ravenphysics::CollisionHandle copy = *handle;
				context->RemoveCollisionObject(copy.GetObject());
			}
			handle->Destroy();
		}
	}
#endif

	// FUNCTION: ENGINE 0x100610C0
	AnchorToGroundBehaviour::~AnchorToGroundBehaviour()
	{
		ReleaseConstraints();
	}

	// FUNCTION: ENGINE 0x10061A30
	void AnchorToGroundBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 0x2f:
			switch ((unsigned short)message->id)
			{
			case 0xe:
				ApplyAnchor(static_cast<AnchorToGroundStateChangeMessage*>(message)->anchor,
					static_cast<AnchorToGroundStateChangeMessage*>(message)->zeroHeight);
				break;
			case 0xf:
				static_cast<IsAnchoredStateChangeMessage*>(message)->anchored = ballInSocketHandle.IsValid();
				break;
			}
			break;
		case 0x1a:
			if (stayAnchored)
			{
				ApplyAnchor(true, false);
			}
			break;
		}
	}

	// FUNCTION: ENGINE 0x100615D0
	void AnchorToGroundBehaviour::Slot1()
	{
		physicsObjectAttribute = owner->FindAttribute(engine::gPhysicsObjectAttributeName);
		drawableAttribute = owner->FindAttribute(gDrawableAttributeName);
	}

	// FUNCTION: ENGINE 0x10060430
	void AnchorToGroundBehaviour::OnActiveChanged(bool active)
	{
		engine::Behaviour::OnActiveChanged(active);
	}

	// FUNCTION: ENGINE 0x10060440
	void AnchorToGroundBehaviour::Update(float dt, unsigned short mask)
	{
	}

	// FUNCTION: ENGINE 0x100603D0
	content::ClassInfo* AnchorToGroundBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::AnchorToGroundBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10061360
	content::MemberList* AnchorToGroundBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, AnchorToGroundBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberVectorMetaType<AnchorToGroundBehaviour, 0>("p"),
				0x14, "offset" },
			{ content::GetMemberPrimitiveMetaType<AnchorToGroundBehaviour, bool, 0>("p"),
				PROTO_OFFSET(AnchorToGroundBehaviour, stayAnchored), "stayAnchored" },
			{ content::GetMemberPrimitiveMetaType<AnchorToGroundBehaviour, float, 0>("p"),
				PROTO_OFFSET(AnchorToGroundBehaviour, anchorToJointOrientationOffset), "anchorToJointOrientationOffset" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10060180
// FUNCTION: ENGINE 0x10060410
// FUNCTION: ENGINE 0x10060610
// FUNCTION: ENGINE 0x10060670
// FUNCTION: ENGINE 0x100606C0
// FUNCTION: ENGINE 0x100606D0
// FUNCTION: ENGINE 0x100606E0
// FUNCTION: ENGINE 0x10060AC0
// FUNCTION: ENGINE 0x10061060
// FUNCTION: ENGINE 0x10061070
// FUNCTION: ENGINE 0x10061240
// FUNCTION: ENGINE 0x10061280

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10060420
// FUNCTION: ENGINE 0x100610F0
// FUNCTION: ENGINE 0x100615A0

// Kept copies (inline members and template instances of this unit):
// FUNCTION: ENGINE 0x100602A0
// FUNCTION: ENGINE 0x100602D0
// FUNCTION: ENGINE 0x100602E0
// FUNCTION: ENGINE 0x10060310
// FUNCTION: ENGINE 0x10060FD0
// FUNCTION: ENGINE 0x10061000
// FUNCTION: ENGINE 0x10061030
