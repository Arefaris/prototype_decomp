#include "code/proto/behaviours/tunnelingbehaviour.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/proto/behaviours/fightvariablesbehaviour.h"
#include "code/engine/nis/nis.h"
#include "code/proto/behaviours/anchortogroundbehaviour.h"
#include "code/proto/fightitems/motion/motion_underground.h"
#include "code/proto/fightitems/motion/motionmessages.h"
#include "code/proto/messages/airequestmessages.h"
#include "code/ravenphysics/collision/collisionobject.h"
#include "code/ravenphysics/physicsobject.h"

namespace choreo
{
	extern const float gMinusOne;
}

namespace engine
{
	extern content::ObjectName gPuppetAttributeName;
	extern content::ObjectName gPhysicsObjectAttributeName;

	namespace driving
	{
		extern const float gZero;
	}
}

namespace proto
{
#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)
#define PROTO_NAME_OFFSET(type, member) \
	content::MemberOffset((core::Name<core::CaseSensitiveKey>*)&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x10079130
	// EQUIVALENT: the stores of the constants and of the last words are scheduled differently (83.0 %)
	TunnelingBehaviour::TunnelingBehaviour(engine::GameObject* newOwner) : engine::Behaviour(newOwner), state(1),
		unknown10(math::kZeroVector), ground(math::kZeroVector), aim(math::kZeroVector),
		depthUnderground(20.0f), offsetOverground(0.0f), unknown3C(-1), unknown40(-1), unknown44(-1), puppetAttribute(0),
		locked(false), timer(choreo::gMinusOne)
	{
		Listen(0x1a, true);
		Listen(0x2f, true);
		Listen(2, true);
		Listen(0x39, true);
	}

	// FUNCTION: ENGINE 0x10078AC0
	void TunnelingBehaviour::OnActiveChanged(bool active)
	{
		engine::Behaviour::OnActiveChanged(active);
	}

	// FUNCTION: ENGINE 0x10079270
	void TunnelingBehaviour::Slot1()
	{
		Listen2(0x10, true);
		state = 1;
		puppetAttribute = owner->FindAttribute(engine::gPuppetAttributeName);
	}

	TunnelingBehaviour::~TunnelingBehaviour()
	{
	}

	// FUNCTION: ENGINE 0x10078AE0
	// NONMATCHING: the engine loads the height after the copy of the third component, ours before it (76.6 %)
#ifdef NONMATCHING
	void TunnelingBehaviour::StartSinking()
	{
		if (state != STATE_UNDERGROUND)
		{
			const math::Vector& source = ground;
			math::Vector& target = aim;
			target.x = source.x;
			target.y = source.y;
			target.z = source.z;
			target.y = target.y - depthUnderground;
			state = STATE_SUBMERGING;
		}
	}
#endif

	// FUNCTION: ENGINE 0x10078B20
	void TunnelingBehaviour::SetOverground()
	{
		state = STATE_OVERGROUND;
		timer = 3.0f;
	}

	// FUNCTION: ENGINE 0x10078B40
	void TunnelingBehaviour::SetUnderground()
	{
		state = STATE_UNDERGROUND;
	}

	// FUNCTION: ENGINE 0x10078B60
	void TunnelingBehaviour::Save(CheckpointStream* stream)
	{
		int saved = state;
		stream->WriteInt(&saved);
		stream->WriteBool(&locked);
	}

	// FUNCTION: ENGINE 0x10078E10
	void TunnelingBehaviour::SinkNow()
	{
		if (state != STATE_UNDERGROUND)
		{
			StartSinking();
			owner->SetPosition(aim);
			SetUnderground();
		}
	}

	// FUNCTION: ENGINE 0x10078E40
	// NONMATCHING: the engine reads the transform through the owner once; register use differs (41.7 %)
#ifdef NONMATCHING
	bool TunnelingBehaviour::ReachedAim()
	{
		float height = owner->transform->value.m[3][1] - aim.y;
		if (state == STATE_SUBMERGING)
		{
			if (height < 0.75f)
			{
				return true;
			}
		}
		else if (state == STATE_EMERGING)
		{
			if (height > -0.75f)
			{
				return true;
			}
		}
		return false;
	}
#endif

	// FUNCTION: ENGINE 0x10078E90
	// NONMATCHING: the engine loads the three components of the translation before it stores them (37.0 %)
#ifdef NONMATCHING
	void TunnelingBehaviour::FindGround()
	{
		math::Matrix& transform = owner->transform->value;
		ground.x = transform.m[3][0];
		ground.y = transform.m[3][1];
		ground.z = transform.m[3][2];
		ground.y = 0.0f;
		fightitems::motion::FindGroundHeight(&ground, &ground.y, 0);
	}
#endif

	// FUNCTION: ENGINE 0x10079500
	// NONMATCHING: the copy of the ground point and the height scheduling differ (58.6 %)
#ifdef NONMATCHING
	void TunnelingBehaviour::StartRising()
	{
		if (state != STATE_OVERGROUND && state != STATE_EMERGING)
		{
			FindGround();
			aim = ground;
			aim.y = offsetOverground + aim.y;
			math::Vector start(ground.x, ground.y - depthUnderground, ground.z);
			owner->SetPosition(start);
			state = STATE_EMERGING;
			Listen(4, true);
			unknown54.z = 0.0f;
			unknown54.y = 0.0f;
			unknown54.x = 0.0f;
		}
	}
#endif

	// FUNCTION: ENGINE 0x100795C0
	// NONMATCHING: the copy of the ground point and the height scheduling differ (21.1 %)
#ifdef NONMATCHING
	void TunnelingBehaviour::Emerge(bool instantly)
	{
		if (state == STATE_OVERGROUND)
		{
			FindGround();
			aim = ground;
			aim.y = offsetOverground + aim.y;
			if (instantly)
			{
				owner->SetPosition(aim);
				return;
			}
			state = STATE_EMERGING;
			Listen(4, true);
			unknown54.z = 0.0f;
			unknown54.y = 0.0f;
			unknown54.x = 0.0f;
		}
	}
#endif

	// FUNCTION: ENGINE 0x10079650
	// NONMATCHING: the copy of the ground point and the height scheduling differ (30.0 %)
#ifdef NONMATCHING
	void TunnelingBehaviour::EmergeNow()
	{
		FindGround();
		aim = ground;
		aim.y = offsetOverground + aim.y;
		owner->SetPosition(aim);
		SetOverground();
	}
#endif

	// FUNCTION: ENGINE 0x100796B0
	// NONMATCHING: the copy of the ground point and the height scheduling differ (29.5 %)
#ifdef NONMATCHING
	void TunnelingBehaviour::SubmergeNow()
	{
		FindGround();
		aim = ground;
		aim.y = aim.y - depthUnderground;
		owner->SetPosition(aim);
		state = STATE_UNDERGROUND;
	}
#endif

	// FUNCTION: ENGINE 0x10079700
	void TunnelingBehaviour::SurfaceNow()
	{
		if (state != STATE_OVERGROUND)
		{
			StartRising();
			owner->SetPosition(aim);
			SetOverground();
		}
	}

	// FUNCTION: ENGINE 0x100792A0
	// NONMATCHING: the engine loads the address of the matrix before the owner for every SetTransform call (92.2 %)
#ifdef NONMATCHING
	void TunnelingBehaviour::Update(float dt, unsigned short mask)
	{
		if (dt != engine::driving::gZero)
		{
			if (!locked)
			{
				if (puppetAttribute == 0)
				{
					return;
				}
				math::Matrix* puppet = static_cast<engine::ConstAttribute<math::Matrix*>*>(puppetAttribute)->value;
				if (puppet == 0)
				{
					return;
				}
				math::Matrix transform;
				transform.Multiply(*puppet, owner->transform->value);
				switch (state)
				{
				case STATE_OVERGROUND:
					if (0.0f < timer)
					{
						timer = timer - dt;
						if (timer <= 0.0f)
						{
							Listen(4, false);
							unknown54.z = 0.0f;
							unknown54.y = 0.0f;
							unknown54.x = 0.0f;
							owner->SetTransform(transform);
							return;
						}
					}
					break;
				case STATE_UNDERGROUND:
					{
						float height = 0.0f;
						math::Vector probe(transform.m[3][0], transform.m[3][1], transform.m[3][2]);
						if (fightitems::motion::FindGroundHeight(&probe, &height, 0))
						{
							transform.m[3][1] = height - depthUnderground;
							owner->SetTransform(transform);
							return;
						}
					}
					break;
				case STATE_EMERGING:
					if (ReachedAim())
					{
						SetOverground();
						owner->SetTransform(transform);
						return;
					}
					break;
				case STATE_SUBMERGING:
					if (ReachedAim())
					{
						SetUnderground();
					}
					break;
				}
				owner->SetTransform(transform);
				return;
			}
		}
		else if (!locked)
		{
			return;
		}
		engine::BaseAttribute* attribute = owner->FindAttribute(engine::gPhysicsObjectAttributeName);
		if (attribute != 0)
		{
			ravenphysics::ObjectHandle* value = &static_cast<engine::ConstAttribute<ravenphysics::ObjectHandle>*>(attribute)->value;
			if (value != 0)
			{
				ravenphysics::ObjectHandle handle = *value;
				if (handle.IsValid())
				{
					handle.GetObject()->SetCollisionMode(2);
				}
			}
		}
	}
#endif

	// FUNCTION: ENGINE 0x10079BD0
	void TunnelingBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 0x1a:
			if (state == STATE_UNDERGROUND)
			{
				engine::NISTransform transform(reinterpret_cast<engine::NISTransform&>(owner->transform->value));
				float height = 0.0f;
				math::Vector probe(transform.rows[3].x, transform.rows[3].y, transform.rows[3].z);
				if (fightitems::motion::FindGroundHeight(&probe, &height, 0))
				{
					transform.rows[3].y = height - depthUnderground;
				}
				reinterpret_cast<engine::NISTransform&>(owner->transform->Get()) = transform;
			}
			break;
		case 0x39:
			switch ((unsigned short)message->id)
			{
			case 1:
				Load(static_cast<UnserializeCharacterCheckpointMessage*>(message)->stream);
				break;
			case 0:
				Save(static_cast<SerializeCharacterCheckpointMessage*>(message)->stream);
				break;
			}
			break;
		case 0x2f:
			switch ((unsigned short)message->id)
			{
			case 5:
				StartSinking();
				break;
			case 6:
				if (!locked)
				{
					StartRising();
				}
				break;
			case 7:
				if (!locked)
				{
					SinkNow();
				}
				break;
			case 8:
				if (!locked)
				{
					SurfaceNow();
				}
				break;
			case 0xb:
				Emerge(static_cast<AdjustPositionOutsideStateChangeMessage*>(message)->unknownC);
				break;
			case 0xc:
				EmergeNow();
				break;
			case 0xd:
				SubmergeNow();
				break;
			case 9:
				static_cast<GetTunnelingStateStateChangeMessage*>(message)->state = state;
				break;
			case 10:
				static_cast<GetAnchorPointStateChangeMessage*>(message)->point.x = ground.x;
				static_cast<GetAnchorPointStateChangeMessage*>(message)->point.y = ground.y;
				static_cast<GetAnchorPointStateChangeMessage*>(message)->point.z = ground.z;
				break;
			case 0xe:
				locked = static_cast<AnchorToGroundStateChangeMessage*>(message)->anchor;
				break;
			}
			break;
		case 4:
			OnPhysicsMessage(message);
			break;
		}
	}

	// FUNCTION: ENGINE 0x10079B40
	void TunnelingBehaviour::Load(CheckpointStream* stream)
	{
		int saved;
		stream->ReadInt(&saved);
		stream->ReadBool(&locked);
		state = -1;
		FindGround();
		switch (saved)
		{
		case 0:
			SurfaceNow();
			break;
		case 2:
			StartRising();
			break;
		case 3:
			StartSinking();
			break;
		default:
			SinkNow();
			break;
		}
	}

	// FUNCTION: ENGINE 0x10078A70
	content::ClassInfo* TunnelingBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::TunnelingBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10079020
	content::MemberList* TunnelingBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, TunnelingBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<TunnelingBehaviour, float, 0>("p"),
				PROTO_OFFSET(TunnelingBehaviour, depthUnderground), "depthUnderground" },
			{ content::GetMemberPrimitiveMetaType<TunnelingBehaviour, float, 1>("p"),
				PROTO_OFFSET(TunnelingBehaviour, offsetOverground), "offsetOverground" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10078AD0
	void Unknown10078AD0()
	{
	}

	// FUNCTION: ENGINE 0x10078B50
	void TunnelingBehaviour::Unknown10078B50(int a0)
	{
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10078D90
// FUNCTION: ENGINE 0x10078DA0
// FUNCTION: ENGINE 0x10078EE0
// FUNCTION: ENGINE 0x10078F20

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10078AB0
// FUNCTION: ENGINE 0x10078DD0
// FUNCTION: ENGINE 0x10071800
