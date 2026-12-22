// More reflected classes of other units that the engine's factories (metafactories.cpp) construct, as in
// reflectedclasses.h: a class is its size, its constructor and the two functions of its reflection, all of them in
// the units of the classes. Replace an entry by the real class when its unit is reconstructed.
#ifndef ENGINE_REFLECTEDCLASSES2_H
#define ENGINE_REFLECTEDCLASSES2_H

#include "code/content/loadinventory.h"
#include "code/engine/contentmanager.h"
#include "code/engine/gameobject/behaviour.h"
#include "code/engine/triggerbehaviour.h"

namespace engine
{
	class BaseAttribute;

	namespace animation
	{
		struct AttachmentPhysicsProperties;
	}

	namespace animation
	{
		// AttachableBehaviour: constructor 0x1083E5C0, reflection 0x1083BBA0 / 0x1083CB80
		class AttachableBehaviour : public engine::Behaviour
		{
		public:
			AttachableBehaviour(engine::GameObject* owner);
			// 0x1083C070 (the deleting destructor is 0x1083C960)
			virtual ~AttachableBehaviour();
			// 0x1083BC90 (name unknown): what the destructor does first
			void Unknown1083BC90();
			static content::ClassInfo* GetClassInfo();
			static content::MemberList* GetMembers();

			// The vftable (0x10E6F74C): slots 1 (0x1083C980), 4 (0x1083E1F0), 5 (0x1083C9A0) and 6 (0x1083E460)
			virtual void Slot1();
			virtual void Update(float dt, unsigned short mask);
			virtual void OnPostedMessage(engine::Message* message);
			virtual void OnMessage(engine::Message* message);

			// 0x1083C3C0 (name guess): the address of the word behind +0x14, plus 4
			int Unknown1083C3C0();
			// 0x1083BE60 (name guess): the handle the object at +0x14 returns through its vftable slot 1
			void* Unknown1083BE60();
			// 0x1083CC30 (name guess)
			void Unknown1083CC30();
			// 0x1083D860 (name guess): takes the time step and the mask (ret 8)
			void Unknown1083D860(float dt, int mask);

			// Slot 1 looks the owner's drawable attribute up (0x1083C980)
			BaseAttribute* drawableAttribute;  // +0xC
			unsigned char unknown10[0x4];
			void* unknown14;  // +0x14
			bool unknown18;  // +0x18
			unsigned char unknown19[0x1F];
			AttachmentPhysicsProperties* physicsProperties;  // +0x38
			unsigned char unknown3C[0x8];
		};
	}

	namespace camera
	{
		// Cinematographer: constructor 0x1084E150, reflection 0x1084DE70 / 0x1084E7E0
		class Cinematographer
		{
		public:
			Cinematographer();
			static content::ClassInfo* GetClassInfo();
			static content::MemberList* GetMembers();

			unsigned char unknown0[0x7B0];
		};
	}

	// HealthBehaviour: constructor 0x10847F30, reflection 0x10847EF0 / 0x108486A0 (the real class: healthbehaviour.h)
	class HealthBehaviour : public engine::Behaviour
	{
	public:
		explicit HealthBehaviour(engine::GameObject* owner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		unsigned char unknownC[0x1C];
	};
}

#include "code/ravenphysics/physicsobjectfactory.h"

#endif
