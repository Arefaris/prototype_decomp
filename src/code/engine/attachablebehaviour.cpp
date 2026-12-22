// engine::animation::AttachableBehaviour (the physics attachment of a game object to another; unit 0x1083B960 -
// 0x1083E670, no assert path; the file name is a guess): only the functions that do not depend on the attachment
// records are reconstructed so far.
#include "code/engine/fight/effecttrack.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/core/refptr.h"
#include "code/engine/reflectedclasses.h"
#include "code/engine/reflectedclasses2.h"

#define ENGINE_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

namespace engine
{
	namespace animation
	{
		// FUNCTION: ENGINE 0x1083C070
		AttachableBehaviour::~AttachableBehaviour()
		{
			Unknown1083BC90();
			core::SafeRelease(physicsProperties);
		}

		// FUNCTION: ENGINE 0x1083C980
		void AttachableBehaviour::Slot1()
		{
			drawableAttribute = owner->FindAttribute(proto::gDrawableAttributeName);
		}

		namespace
		{
			// The message of type 0xF that the attachments answer with a word at +0xC (name guess)
			struct AttachmentMessage : public Message
			{
				int value;  // +0xC
			};
		}

		// FUNCTION: ENGINE 0x1083C3C0
		int AttachableBehaviour::Unknown1083C3C0()
		{
			return reinterpret_cast<int>(unknown14) + 4;
		}

		// FUNCTION: ENGINE 0x1083C9A0
		void AttachableBehaviour::OnPostedMessage(Message* message)
		{
			if (message->type == 0xF)
			{
				switch (static_cast<unsigned short>(message->id))
				{
				case 6:
					static_cast<AttachmentMessage*>(message)->value = Unknown1083C3C0();
					break;
				case 8:
					static_cast<AttachmentMessage*>(message)->value = reinterpret_cast<int>(physicsProperties);
					break;
				}
			}
		}

		// FUNCTION: ENGINE 0x1083E1F0
		// NONMATCHING: 50.8 %; the engine passes the mask's dword as it lies on the stack (mov), ours zero-extends the word (movzx)
#ifdef NONMATCHING
		void AttachableBehaviour::Update(float dt, unsigned short mask)
		{
			if (unknown18)
			{
				void* handle = Unknown1083BE60();
				if (reinterpret_cast<GameObjectHandle*>(handle)->Unknown107FC6D0())
				{
					Unknown1083D860(dt, mask);
					return;
				}
				Unknown1083CC30();
			}
		}
#endif
	}

	// FUNCTION: ENGINE 0x1083CB80
	content::MemberList* animation::AttachableBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<Behaviour>();
		static content::BaseClassCasterImpl<Behaviour, AttachableBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetReferenceMetaType<AttachableBehaviour, AttachmentPhysicsProperties>("pn"),
				ENGINE_OFFSET(AttachableBehaviour, physicsProperties), "physicsProperties" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1083BBA0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	content::ClassInfo* animation::AttachableBehaviour::GetClassInfo()
	{
		static content::ClassInfo sClassInfo;
		sClassInfo.version = 1;
		sClassInfo.name = "AttachableBehaviour";
		sClassInfo.code = "";
		return &sClassInfo;
	}
#endif
}

// Kept copies (the meta type of the member, a template instance of this unit):
// FUNCTION: ENGINE 0x1083CAD0

// Kept copies (compiler-generated and template members this unit emits):
// FUNCTION: ENGINE 0x1083C000
// FUNCTION: ENGINE 0x1083C7D0
// FUNCTION: ENGINE 0x1083BE90
// FUNCTION: ENGINE 0x1083BEA0
// FUNCTION: ENGINE 0x1083BFF0
// FUNCTION: ENGINE 0x1083C7C0
