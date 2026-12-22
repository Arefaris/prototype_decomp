// Classes of the proto game that the factory registrations create (MetaObjectFactory, MetaInstanceCreatorImpl and
// MetaBehaviourCreatorImpl instances) and whose layout is not recovered yet: each has its base class from the RTTI,
// the constructor the factory calls, the reflection entry points and the rest of its bytes as one unknown block. A unit
// that reconstructs a class replaces its declaration here with the real one.
#ifndef PROTO_REFLECTEDSTUBS_H
#define PROTO_REFLECTEDSTUBS_H

#include "code/proto/behaviours/drivablevehiclehealthmodifier.h"
#include "code/proto/navmeshreflection.h"
#include "code/proto/coopbehaviour.h"
#include "code/proto/shaders/shaderpalette.h"
#include "code/proto/behaviours/powerwheelbehaviour.h"
#include "code/proto/behaviours/fedisplaybehaviour.h"
#include "code/proto/behaviours/consumablebehaviour.h"
#include "code/content/loadinventory.h"
#include "code/engine/fight/branch.h"
#include "code/engine/gameobject/behaviour.h"
#include "code/content/loadinventory.h"
#include "code/engine/fight/behaviours/fighttreebehaviour.h"
#include "code/engine/gameobject/behaviour.h"
#include "code/engine/propbehaviour.h"
#include "code/engine/reflectedclasses2.h"
#include "code/proto/ai/ambientmanager/ambientexclusionvolume.h"
#include "code/proto/ai/ambientmanager/ambientspawners.h"
#include "code/proto/ai/ambientmanager/behaviours/vehiclebehaviourambient.h"
#include "code/proto/webofintrigue/webnodelocator.h"
#include "code/proto/ai/ambientmanager/intersectionbehaviour.h"
#include "code/proto/ai/ambientmanager/intersectiondata.h"
#include "code/proto/ai/ambientmanager/behaviours/pedalertreaction.h"
#include "code/proto/behaviours/aiflyingpatrolbehaviour.h"
#include "code/proto/behaviours/randomdeadpedbehaviour.h"
#include "code/proto/behaviours/alertbehaviour.h"
#include "code/proto/behaviours/disguisebehaviour.h"
#include "code/proto/behaviours/testwalkbehaviour.h"
#include "code/proto/behaviours/threatbehaviour.h"
#include "code/proto/behaviours/threatreceiverbehaviour.h"
#include "code/proto/behaviours/tokenbehaviour.h"
#include "code/proto/behaviours/watertowerbehaviour.h"
#include "code/proto/characterbudgetpolicy.h"
#include "code/proto/heightmap.h"
#include "code/proto/helipathfindingloader.h"
#include "code/proto/behaviours/addtoheightmapbehaviour.h"
#include "code/proto/behaviours/aimbehaviour.h"
#include "code/proto/behaviours/aitreebehaviour.h"
#include "code/proto/disguiseconfig.h"
#include "code/proto/behaviours/bloodtoxbehaviour.h"
#include "code/proto/behaviours/driverbehaviour.h"
#include "code/proto/behaviours/emotionalstatebehaviour.h"
#include "code/proto/behaviours/scarymonsterbehaviour.h"
#include "code/proto/behaviours/camerafloorbehaviour.h"
#include "code/proto/behaviours/tanksolver.h"
#include "code/proto/behaviours/vehicleconstraints.h"
#include "code/proto/behaviours/wheelconstraint.h"
#include "code/proto/behaviours/helicopterrotor.h"
#include "code/proto/behaviours/helicoptersolverproperties.h"
#include "code/proto/behaviours/cloudbehaviour.h"
#include "code/proto/behaviours/stayonnavmeshbehaviour.h"
#include "code/proto/behaviours/squadmemberbehaviour.h"
#include "code/proto/behaviours/squadblackboardbehaviour.h"
#include "code/proto/worldboundary.h"
#include "code/proto/tunnelvolume.h"
#include "code/proto/worldtriggers.h"

namespace ravenphysics
{
	class AbstractPhysicsObjectFactory;
	class PhysicsObjectFactory;
}

namespace engine
{
	class StreamPackage;
	struct SupportingLimbDefinitionList;
}

namespace ravenphysics
{
	class PhysicsObject;
	class SimplePhysicsObjectFactory;
}

namespace proto
{
	struct TargetSelectionWeights;

	class Power;

	class TransformationDescription : public content::MetaLoadObject
	{
	public:
		TransformationDescription();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		core::Name<core::CaseSensitiveKey> name;  // +0x8
		engine::StreamPackage* streamPackage;  // +0x10
		unsigned char unknown14[0x18 - 0x14];
		core::Name<core::CaseSensitiveKey> drawable;  // +0x18
		core::Name<core::CaseSensitiveKey> bodyTemplate;  // +0x20
		core::Name<core::CaseSensitiveKey> bodyGrabSlot;  // +0x28
		core::Name<core::CaseSensitiveKey> overrideLeftArmTemplate;  // +0x30
		bool leftArmNeeded;  // +0x38
		ravenphysics::PhysicsObject* physicsObject;  // +0x3C
		ravenphysics::SimplePhysicsObjectFactory* physicsObjectFactory;  // +0x40
		engine::SupportingLimbDefinitionList* supportingLimbListObject;  // +0x44
		Power* power;  // +0x48
		unsigned char unknown4C[0x50 - 0x4C];
		unsigned char faction[0x58 - 0x50];  // +0x50 (a Faction)
		float healthDamageScale;  // +0x58
		float damageMultiplier;  // +0x5C
		float damageAttackerAmount;  // +0x60
		int hudPower;  // +0x64 (a HUDPower)
	};

	class NPCAnimation : public content::MetaLoadObject
	{
	public:
		NPCAnimation();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x30 - sizeof(content::MetaLoadObject)];
	};

	class NPCAnimationList : public content::MetaLoadObject
	{
	public:
		NPCAnimationList();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0xFC - sizeof(content::MetaLoadObject)];
	};

	class NPCDrawable : public content::MetaLoadObject
	{
	public:
		NPCDrawable();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x10 - sizeof(content::MetaLoadObject)];
	};

	class NPCInstancePool : public content::MetaLoadObject
	{
	public:
		NPCInstancePool();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x3C - sizeof(content::MetaLoadObject)];
	};

	class NPCRender : public content::MetaLoadObject
	{
	public:
		NPCRender();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x14 - sizeof(content::MetaLoadObject)];
	};

	class NPCType : public proto::NPCRender
	{
	public:
		NPCType();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x38 - sizeof(proto::NPCRender)];
	};

	struct BulletTracerProfile : public content::MetaLoadObject
	{
	public:
		BulletTracerProfile();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0xD8 - sizeof(content::MetaLoadObject)];
	};

	class LightDecalInfo : public content::MetaLoadObject
	{
	public:
		LightDecalInfo();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// A drawable the decal light is for (reflected name; the only member is the name)
		class DrawableInfo
		{
		public:
			static content::ClassInfo* GetClassInfo();
			static content::MemberList* GetMembers();

			core::Name<core::CaseSensitiveKey> name;
		};

		core::Name<core::CaseSensitiveKey> lightName;  // +0x8
		container::ArrayDynamic<DrawableInfo, container::AllocatorNew> drawables;  // +0x10
		unsigned char unknownTail[0x10 - sizeof(container::ArrayDynamic<DrawableInfo, container::AllocatorNew>)];
	};

	// One light of the decal light behaviour (reflected name)
	struct ProtoLightManagerDecalLight
	{
		// 0x102F0390
		ProtoLightManagerDecalLight();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		math::Matrix transform;
		math::Colour128 colour;  // +0x40
		float intensity;  // +0x50
		float umbra;  // +0x54
		float penumbra;  // +0x58
		float innerDecay;  // +0x5C
		float outerDecay;  // +0x60
		float ambientShade;  // +0x64
	};

	class PedBehaviourTunables : public content::MetaLoadObject
	{
	public:
		PedBehaviourTunables();
		// 0x10434640: releases the factories and templates the object holds
		~PedBehaviourTunables();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// 0x1108BC2C: the object that was made last (its constructor stores itself there)
		static PedBehaviourTunables* sInstance;

		PedAlertReactionTable pedAlertReactionTable;  // +8
		content::MetaObjectTemplate* pedestrianAlertTemplate;  // +0x488
		unsigned char unknown48C[0x518 - 0x48C];
		float unknown518;  // +0x518
		float characterFadeTime;  // +0x51C
		unsigned char unknown520[8];
		TargetSelectionWeights* weights;  // +0x528
		ravenphysics::AbstractPhysicsObjectFactory* alivePedestrianPhysicsObjectFactory;  // +0x52C
		ravenphysics::AbstractPhysicsObjectFactory* deadPedestrianPhysicsObjectFactory;  // +0x530
		ravenphysics::AbstractPhysicsObjectFactory* targetingPhysicsObjectFactory;  // +0x534
		float impulseScale;  // +0x538
		ravenphysics::PhysicsObjectFactory* maleRagdollFactory;  // +0x53C
		ravenphysics::PhysicsObjectFactory* femaleRagdollFactory;  // +0x540
		content::MetaObjectTemplate* pedestrianTemplate;  // +0x544
	};

	struct WeaponUserProfile : public content::MetaLoadObject
	{
	public:
		WeaponUserProfile();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x88 - sizeof(content::MetaLoadObject)];
	};

	struct AmmoProfileBase : public content::MetaLoadObject
	{
	public:
	};

	struct GunAmmoProfile : public proto::AmmoProfileBase
	{
	public:
		GunAmmoProfile();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x70 - sizeof(proto::AmmoProfileBase)];
	};

	struct MissileProfile : public proto::AmmoProfileBase
	{
	public:
		MissileProfile();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0xC8 - sizeof(proto::AmmoProfileBase)];
	};

	struct MissileSpin : public content::MetaLoadObject
	{
	public:
		MissileSpin();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x34 - sizeof(content::MetaLoadObject)];
	};

	struct MissileSpawnProfile : public content::MetaLoadObject
	{
	public:
		MissileSpawnProfile();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x20 - sizeof(content::MetaLoadObject)];
	};

	class FadeoutBehaviourProperties : public content::MetaLoadObject
	{
	public:
		FadeoutBehaviourProperties();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x14 - sizeof(content::MetaLoadObject)];
	};


	struct MissileSpawnDrawSwap
	{
	public:
		MissileSpawnDrawSwap();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknown0[0x28];
	};

	class PatrolPoint
	{
	public:
		PatrolPoint();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		void* unknown0;
		math::Vector pos;  // +4
		math::Vector ori;  // +0x10
		container::StringC<64> text;  // +0x1C
	};


	class MovementBehaviour : public engine::Behaviour
	{
	public:
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// 0x103EC700 / 0x103EDE60 / 0x103ED760
		virtual void Slot1();
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);
		virtual ~MovementBehaviour();
		// The movement of one update pass, by moveState (the derived classes; names unknown). Slot9 0x103ED260,
		// Slot10 0x103EDF40, Slot11 0x103EC730, Slot12 0x103EC5C0, Slot13 0x103EC7E0, Slot14 0x103D80E0
		virtual void Slot8(float dt) = 0;
		virtual void Slot9(float dt);
		virtual void Slot10();
		virtual void Slot11(const math::Vector* destination, float maxSpeed, bool newBrake, bool newFlag);
		virtual void Slot12(int value);
		virtual void Slot13(float distanceSquared, math::Vector* velocity);
		virtual void Slot14();

		// 0x103EC5D0 / 0x103ED370 (names unknown)
		void Unknown103EC5D0();
		void Unknown103ED370();

		unsigned char unknownC[0x18 - sizeof(engine::Behaviour)];
		math::Vector destination;  // +0x18
		float maxSpeedSquared;  // +0x24
		int moveState;  // +0x28
		float speed;  // +0x2C
		float brakingDistance;
		bool brake;  // +0x34
		bool unknown35;
		bool stopped;  // +0x36
		engine::GameObjectHandle followTarget;  // +0x38
		unsigned char unknown3C[0xF9 - 0x3C];
		bool following;  // +0xF9
		bool softRestriction;  // +0xFA
		bool unknownFB;
		bool unknownFC;
		unsigned char unknownFD[0xFF - 0xFD];
		bool unknownFF;
		unsigned char unknown100[0x104 - 0x100];
		bool suspended;  // +0x104
		bool started;  // +0x105
		bool unknown106;
		unsigned char unknown107[0x10C - 0x107];
		int unknown10C;
	};

	class FlyingBehaviour : public proto::MovementBehaviour
	{
	public:
		explicit FlyingBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// Slot1 0x103D7A40, OnActiveChanged 0x103D78C0, Update 0x103D78F0, OnMessage 0x103D9B80
		virtual void Slot1();
		virtual void OnActiveChanged(bool active);
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);
		virtual ~FlyingBehaviour();
		// Slot8 0x103D9E70, Slot9 0x103D7B90, Slot10 0x103D7C00, Slot11 0x103D80F0, Slot12 0x103D7910, Slot15
		// 0x103D7CA0
		virtual void Slot8(float dt);
		virtual void Slot9(float dt);
		virtual void Slot10();
		virtual void Slot11(const math::Vector* destination, float maxSpeed, bool newBrake, bool newFlag);
		virtual void Slot12(int value);
		virtual void Slot15(float speedScale, const math::Vector* position);
	
		unsigned char unknown110[0x1D0 - sizeof(proto::MovementBehaviour)];
		float minHeight;  // +0x1D0
		float unknown1D4;
		float unknown1D8;
		float unknown1DC;
		float unknown1E0;
		float unknown1E4;
		float targetHeight;  // +0x1E8
		unsigned char unknown1EC[0x23C - 0x1EC];
		math::Vector positionSamples[31];  // +0x23C
		math::Vector velocitySamples[31];  // +0x3B0
		int unknown524;
		math::Vector velocity;  // +0x528
	};

	class WeaponBehaviour : public engine::Behaviour
	{
	public:
	};

	class GunBehaviour : public proto::WeaponBehaviour
	{
	public:
		explicit GunBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x84 - sizeof(proto::WeaponBehaviour)];
	};

	class HelicopterSolverGenericProperties;
	class HelicopterSolverProperties;

	class HelicopterSolverBehaviour : public engine::Behaviour
	{
	public:
		explicit HelicopterSolverBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownC[0x84 - sizeof(engine::Behaviour)];
		HelicopterSolverGenericProperties* genericProperties;  // +0x84
		HelicopterSolverProperties* humanProperties;  // +0x88
		HelicopterSolverProperties* aiProperties;  // +0x8C
		unsigned char unknown90[0xE8 - 0x90];
		ravenphysics::AbstractPhysicsObjectFactory* rotorPhysicsObject;  // +0xE8
		unsigned char unknownEC[0xF0 - 0xEC];
		core::Name<core::CaseSensitiveKey> rotorJointName;  // +0xF0
		unsigned char unknownF4[0xFC - 0xF0 - sizeof(core::Name<core::CaseSensitiveKey>)];
		unsigned char wheels[0x128 - 0xFC];  // +0xFC (a WheelWeightDistributionContainer)
		core::Name<core::CaseSensitiveKey> rotorPitchControlJointName;  // +0x128
		unsigned char unknownTail[0x180 - 0x128 - sizeof(core::Name<core::CaseSensitiveKey>)];
	};

	class LODAIBehaviour : public engine::Behaviour
	{
	public:
		explicit LODAIBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		void* drawable;  // +0xC
		void* drawableMediumLOD;  // +0x10
		unsigned char unknown14[0x40 - 0x14];
		int numLODs;  // +0x40
		float stickToGroundPeriod;  // +0x44
		float stickToGroundLength;  // +0x48
		unsigned char unknown4C[0x4D - 0x4C];
		bool copyPose;  // +0x4D
		bool copyPhysicsVelocity;  // +0x4E
		bool ignorePatrolInLOD;  // +0x4F
		unsigned char unknown50[0x70 - 0x50];
		float frozenSpeed;  // +0x70
		float frozenVerticalSpeed;  // +0x74
		bool horizontalPatrol;  // +0x78
		unsigned char unknownTail[0xAC - 0x79];
	};

	// One drawable of the billboard behaviour (reflected name; the members are not recovered)
	struct AttachBillboardBehaviourData
	{
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		unsigned char unknown0[0x40];
	};

	class AttachBillboardBehaviour : public engine::Behaviour
	{
	public:
		explicit AttachBillboardBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownC[0x10 - sizeof(engine::Behaviour)];
		container::ArrayDynamic<AttachBillboardBehaviourData, container::AllocatorNew> drawables;  // +0x10
		unsigned char unknown1C[0x20 - 0x10 - sizeof(container::ArrayDynamic<AttachBillboardBehaviourData,
			container::AllocatorNew>)];
		core::Name<core::CaseSensitiveKey> sourcePackage;  // +0x20
		unsigned char unknown28[0x34 - 0x20 - sizeof(core::Name<core::CaseSensitiveKey>)];
		bool disableOnDeform;  // +0x34
		unsigned char unknownTail[0x38 - 0x35];
	};

	class LightDecalBehaviour : public engine::Behaviour
	{
	public:
		explicit LightDecalBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		container::ArrayDynamic<ProtoLightManagerDecalLight, container::AllocatorNew> lights;  // +0xC
		unsigned char unknownTail[0x20 - sizeof(engine::Behaviour) -
			sizeof(container::ArrayDynamic<ProtoLightManagerDecalLight, container::AllocatorNew>)];
	};

	class MissileBehaviour : public proto::WeaponBehaviour
	{
	public:
		explicit MissileBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x108 - sizeof(proto::WeaponBehaviour)];
	};

	class BombBehaviour : public proto::MissileBehaviour
	{
	public:
		explicit BombBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x118 - sizeof(proto::MissileBehaviour)];
	};

	class DiscardedFirearmBehaviour : public engine::Behaviour
	{
	public:
		explicit DiscardedFirearmBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x20 - sizeof(engine::Behaviour)];
	};

	class JavelinMissileBehaviour : public proto::MissileBehaviour
	{
	public:
		explicit JavelinMissileBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x12C - sizeof(proto::MissileBehaviour)];
	};

	class MissileSpawnerBehaviour : public proto::WeaponBehaviour
	{
	public:
		explicit MissileSpawnerBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x88 - sizeof(proto::WeaponBehaviour)];
	};

	class PedBehaviour : public engine::Behaviour
	{
	public:
		explicit PedBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// vftable slot 1 (0x10433280): nothing to do
		virtual void Slot1();
		// vftable slot 3 (0x10433290): also listens to message type 4 while active
		virtual void OnActiveChanged(bool active);
		// vftable slots 8 .. 20 (the pedestrian's own; the arguments of the ones not reconstructed are unknown)
		// 0x1042FC10: how fast the pedestrian moves
		virtual float GetSpeed();
		// 0x1042FC20
		virtual bool Slot9();
		virtual void Slot10();
		// 0x1043B700 / 0x1043C570
		virtual bool Slot11();
		virtual void Slot12();
		virtual void Slot13();
		virtual void Slot14();
		virtual void Slot15();
		// 0x10435360
		virtual void Slot16();
		// 0x1043BD30: takes the new state
		virtual void SetState(int newState);
		// 0x10433370: which kind of pedestrian this is (0 pedestrian, 1 cop, 2 infected, 3 soldier)
		virtual int GetPedType();
		virtual void Slot19();
		virtual void Slot20();

		unsigned char unknownC[0x18 - sizeof(engine::Behaviour)];
		int unknown18;  // +0x18
		unsigned char unknown1C[0x5C - 0x1C];
		float speed;  // +0x5C
		int unknown60;  // +0x60
		int state;  // +0x64
		unsigned char unknown68[0xE4 - 0x68];

		// Accessors the engine keeps out of line (names guessed)
		// 0x10433AF0 / 0x10433A50
		int GetCloudState();
		void SetCloudState(int newState);
		// 0x104335E0
		int GetState();
		// 0x104335D0 / 0x104335C0
		int GetAlertState();
		void SetAlertState(int newState);
		// 0x104333F0
		bool GetLowMorale();
		// 0x104335F0
		int GetAnimationVersion();

	public:
		void* Unknown10433380();
		int Unknown104333E0();
		int Unknown10433400();
	};

	class CharacterPedBehaviour : public engine::Behaviour
	{
	public:
		explicit CharacterPedBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x18 - sizeof(engine::Behaviour)];

		// 0x10433B30 (name guess)
		bool GetFirstFrameUpgraded();
	};

	class InfectedPedBehaviour : public proto::PedBehaviour
	{
	public:
		explicit InfectedPedBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// 0x1042FC40 / 0x1042FC80
		virtual int GetPedType();
		virtual void SetState(int newState);
	
		unsigned char unknownTail[0xE4 - sizeof(proto::PedBehaviour)];

	public:
		void Unknown1042FC70(int a0);
	};

	class CopPedBehaviour : public proto::PedBehaviour
	{
	public:
		explicit CopPedBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// the overrides: 0x1042F040, 0x1042F070, 0x1042F090, 0x1042EFE0, 0x1042F0D0, 0x1042EFF0, 0x1042EFD0
		virtual float GetSpeed();
		virtual bool Slot9();
		virtual bool Slot11();
		virtual void Slot12();
		virtual void Slot16();
		virtual void SetState(int newState);
		virtual int GetPedType();

		bool unknownE4;  // +0xE4
		unsigned char unknownE5[3];
		int unknownE8;
	};

	class SoldierPedBehaviour : public proto::CopPedBehaviour
	{
	public:
		explicit SoldierPedBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// 0x1042EF60
		virtual int GetPedType();
	
		unsigned char unknownTail[0xEC - sizeof(proto::CopPedBehaviour)];
	};

	class PerceptionBehaviour : public engine::Behaviour
	{
	public:
		explicit PerceptionBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x15C - sizeof(engine::Behaviour)];
	};

	class SquadCommanderBehaviour : public engine::Behaviour
	{
	public:
		explicit SquadCommanderBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0xA0 - sizeof(engine::Behaviour)];
	};

	class ThreatBallBehaviour : public engine::TriggerBehaviour
	{
	public:
		explicit ThreatBallBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
		// vftable slot 1 (0x10407590)
		virtual void Slot1();
	
		unsigned char unknownC[0xB0 - sizeof(engine::TriggerBehaviour)];
		engine::HandleBase unknownB0;  // +0xB0
		unsigned char unknownTail[0x100 - 0xB4];
	};

	class TransformationBehaviour : public engine::Behaviour
	{
	public:
		explicit TransformationBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x1F8 - sizeof(engine::Behaviour)];
	};

	class VehicleBehaviourAICharacter : public proto::VehicleBehaviour
	{
	public:
		explicit VehicleBehaviourAICharacter(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0xD0 - sizeof(proto::VehicleBehaviour)];
	};

	class WalkingBehaviour : public proto::MovementBehaviour
	{
	public:
		explicit WalkingBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// Slot1 0x104053E0, OnActiveChanged 0x10405EE0, Update 0x10405450, OnMessage 0x104055B0
		virtual void Slot1();
		virtual void OnActiveChanged(bool active);
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);
		virtual ~WalkingBehaviour();
		// Slot8 0x10406330, Slot9 0x10405470, Slot10 0x104054C0
		virtual void Slot8(float dt);
		virtual void Slot9(float dt);
		virtual void Slot10();
	
		unsigned char unknownC[0x240 - sizeof(proto::MovementBehaviour)];
		float minHeight;  // +0x240
		float maxHeight;  // +0x244
		float width;  // +0x248
		float radius;  // +0x24C
		float maxTimeBlocked;  // +0x250
		float unknown254;
		float unknown258;
		float unknown25C;
		unsigned char unknown260[0x268 - 0x260];
		void* intersectionProperties;  // +0x268
		unsigned char unknownTail[0x558 - 0x26C];
	};

	class TankMovementBehaviour : public proto::MovementBehaviour
	{
	public:
		explicit TankMovementBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// Slot1 0x103FC4F0, OnActiveChanged 0x103FDDB0, Update 0x103FC9A0, OnMessage 0x103FC690
		virtual void Slot1();
		virtual void OnActiveChanged(bool active);
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);
		virtual ~TankMovementBehaviour();
		// Slot8 0x103FE5E0, Slot9 0x103FCCF0, Slot14 0x103FD6C0
		virtual void Slot8(float dt);
		virtual void Slot9(float dt);
		virtual void Slot14();
	
		unsigned char unknownC[0x23C - sizeof(proto::MovementBehaviour)];
		float minHeight;  // +0x23C
		float maxHeight;
		float radius;
		float width;
		float lookAheadDistance;  // +0x24C
		int unknown250;
		float maxTimeBlocked;  // +0x254
		unsigned char unknown258[0x26C - 0x258];
		math::Vector positionSamples[61];  // +0x26C
		math::Vector velocitySamples[61];  // +0x548
		unsigned char unknown824[0x828 - 0x824];
		void* combatIntersectionProperties;  // +0x828
		void* idleIntersectionProperties;
		unsigned char unknownTail[0x848 - 0x830];
	};

	class HelicopterMovementBehaviour : public proto::FlyingBehaviour
	{
	public:
		explicit HelicopterMovementBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// Slot1 0x103DDE00, OnActiveChanged 0x103E0CB0, Update 0x103DDEE0, OnMessage 0x103E33F0
		virtual void Slot1();
		virtual void OnActiveChanged(bool active);
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);
		virtual ~HelicopterMovementBehaviour();
		// Slot8 0x103E0DC0, Slot9 0x103DE1F0, Slot11 0x103DDA10, Slot15 0x103DE430. The engine's vftable holds
		// MovementBehaviour::Slot10 in slot 10.
		virtual void Slot8(float dt);
		virtual void Slot9(float dt);
		virtual void Slot11(const math::Vector* destination, float maxSpeed, bool newBrake, bool newFlag);
		virtual void Slot15(float speedScale, const math::Vector* position);
		// 0x103DD8B0 (name unknown)
		void Unknown103DD8B0(float dt);
	
		// 0x103DDCC0 / 0x103DDCE0: the angle as degrees
		float GetMinAngleToOrient() const;
		void SetMinAngleToOrient(float degrees);

		bool unknown534;  // +0x534
		bool canOrientBeforeMoving;  // +0x535
		unsigned char unknown536[0x5D4 - 0x536];
		float turnFactor;  // +0x5D4
		float lookAheadDistance;  // +0x5D8
		float avoidObstaclesLookAhead;  // +0x5DC
		float defaultTurnFactor;  // +0x5E0
		float recoverTurnFactorAcceleration;  // +0x5E4
		float sprintTurnAccelerationScale;  // +0x5E8
		float heightMovementScale;  // +0x5EC
		bool dragBrake;  // +0x5F0
		bool avoidObstacles;  // +0x5F1
		float maxMotionAngle;  // +0x5F4
		float minAngleToOrientCos;  // +0x5F8
		unsigned char unknownTail[0x618 - 0x5FC];
	};

	class HunterMovementBehaviour : public proto::MovementBehaviour
	{
	public:
		explicit HunterMovementBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// Slot1 0x103E4400, OnActiveChanged 0x103E5A20, Update 0x103E4A20, OnMessage 0x103E4620
		virtual void Slot1();
		virtual void OnActiveChanged(bool active);
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);
		virtual ~HunterMovementBehaviour();
		// Slot8 0x103E6C90, Slot9 0x103E3870, Slot10 0x103E3890
		virtual void Slot8(float dt);
		virtual void Slot9(float dt);
		virtual void Slot10();
		// 0x103E4F50 / 0x103E4B80 / 0x103E6250 / 0x103E69A0 (names unknown)
		void Unknown103E4F50();
		void Unknown103E4B80();
		void Unknown103E6250(float dt);
		void Unknown103E69A0(float dt);
	
		// 0x103E3D60 / 0x103E51E0: the fight branch played when the hunter jumps (watched, so that it is released)
		void SetJumpToBranch(fight::Branch* branch);
		fight::Branch* GetJumpToBranch() const;
		// 0x103E37F0 / 0x103E37D0 and 0x103E3810 / 0x103E37E0
		void SetJumpVerticalThreshold(float threshold);
		float GetJumpVerticalThreshold() const;
		void SetJumpHorizontalThreshold(float threshold);
		float GetJumpHorizontalThreshold() const;

		fight::BranchWatch jumpToBranch;  // +0x110
		unsigned char unknownAfterBranch[0x12C - 0x110 - sizeof(fight::BranchWatch)];
		float jumpHorizontalThreshold;  // +0x12C
		float jumpVerticalThreshold;  // +0x130
		unsigned char unknown134[0x5B8 - 0x134];
		float minHeight;  // +0x5B8
		float maxHeight;  // +0x5BC
		float width;  // +0x5C0
		float radius;  // +0x5C4
		float maxTimeBlocked;  // +0x5C8
		unsigned char unknown5CC[0x5DB - 0x5CC];
		bool useShortRangePathfinder;  // +0x5DB
		unsigned char unknown5DC[0x5E8 - 0x5DC];
		float volumeRadius;  // +0x5E8
		float volumeVerticalOffset;  // +0x5EC
		ravenphysics::IntersectionPropertiesLoader* intersectionProperties;  // +0x5F0
	};


	class HydraMovementBehaviour : public proto::MovementBehaviour
	{
	public:
		explicit HydraMovementBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// Slot1 0x103E6FB0, Update 0x103E70C0, OnMessage 0x103E82E0, Slot8 0x103E7AD0, Slot9 0x103E70E0
		virtual void Slot1();
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);
		virtual ~HydraMovementBehaviour();
		virtual void Slot8(float dt);
		virtual void Slot9(float dt);
	
		unsigned char unknown110[0x120 - sizeof(proto::MovementBehaviour)];
		float timeInPosition;  // +0x120
		unsigned char unknown124[0x128 - 0x124];
		float maxTimeInPosition;  // +0x128
		float minTimeInPosition;  // +0x12C
		float weightTimeInPosition;  // +0x130
		float weightHysteresis;  // +0x134
		float weightDistance;  // +0x138
		float preferredDistance;  // +0x13C
		float maxDistance;  // +0x140
		float maxReach;  // +0x144
		float weightTargetInReach;  // +0x148
		float weightOtherEnemyInReach;  // +0x14C
		float maxReachThrow;  // +0x150
		float weightTargetInReachThrow;  // +0x154
		float weightOtherEnemyInReachThrow;  // +0x158
		float maxDistComingOutAttack;  // +0x15C
		float weightComingOutAttackTarget;  // +0x160
	};

	class NPCRenderBehaviour : public engine::Behaviour
	{
	public:
		explicit NPCRenderBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x38 - sizeof(engine::Behaviour)];
	};

	class FormationBehaviour : public proto::SquadCommanderBehaviour
	{
	public:
		explicit FormationBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0xE4 - sizeof(proto::SquadCommanderBehaviour)];
	};

	class WeaponConfigurationBehaviour : public engine::Behaviour
	{
	public:
		explicit WeaponConfigurationBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x20 - sizeof(engine::Behaviour)];
	};

	class MusicTreeBehaviour : public engine::FightTreeBehaviour
	{
	public:
		explicit MusicTreeBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x70 - sizeof(engine::FightTreeBehaviour)];
	};

	class FadeoutBehaviour : public engine::Behaviour
	{
	public:
		explicit FadeoutBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x14 - sizeof(engine::Behaviour)];
	};

	class FadeBehaviour : public engine::Behaviour
	{
	public:
		explicit FadeBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x20 - sizeof(engine::Behaviour)];
	};

	class FreeAimingBehaviour : public engine::Behaviour
	{
	public:
		explicit FreeAimingBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		unsigned char unknownTail[0x20 - sizeof(engine::Behaviour)];
	};

	class BridgeCameraBehaviour : public engine::Behaviour
	{
	public:
		explicit BridgeCameraBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	
		math::Vector cameraPosition;  // +0xC
		float cameraFOV;  // +0x18
	};

}

#endif
