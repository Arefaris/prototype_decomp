// proto::MotherHealthBehaviour (RTTI and reflection names; base proto::AdvancedHealthBehaviour): the health of the mother,
// which hands part of the damage it takes on (redirectMultiplier) and may keep the damage for itself (alwaysDoOwn). Unit
// 0x102BFF80 - 0x102C0B20 (no assert path; the file name is a guess). The reflected names are original, the rest is
// guessed; only the member reflection is reconstructed.
#ifndef PROTO_BEHAVIOURS_MOTHERHEALTHBEHAVIOUR_H
#define PROTO_BEHAVIOURS_MOTHERHEALTHBEHAVIOUR_H

#include "code/content/metatype.h"
#include "code/container/arrayfixed.h"
#include "code/engine/gameobject/gameobjecthandle.h"
#include "code/proto/behaviours/advancedhealthbehaviour.h"

namespace proto
{
	class MotherHealthBehaviour : public AdvancedHealthBehaviour
	{
	public:
		// 0x102BFF80
		static content::ClassInfo* GetClassInfo();
		// 0x102C02F0
		static content::MemberList* GetMembers();

		// OnMessage 0x102C0950, Slot10 0x102C0120, Slot11 0x102C0AA0
		virtual void OnMessage(engine::Message* message);
		virtual ~MotherHealthBehaviour();
		virtual void Slot10(CheckpointStream* stream);
		virtual void Slot11(CheckpointStream* stream);

		container::ArrayFixed<engine::GameObjectHandle, 3> parts;  // +0x1A4
		float redirectMultiplier;  // +0x1B4
		bool alwaysDoOwn;  // +0x1B8
	};
}

#endif
