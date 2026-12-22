// The actions of the effect level-of-detail tracks (unit 0x108B95D0 - 0x108BA6F0, no assert path; file name guessed).
#include "code/engine/fight/lodactions.h"
#include "code/core/refptr.h"
#include "code/engine/effectparams.h"
#include "code/engine/render/effectlod.h"
#include "code/engine/render/effectmanager.h"
#include "code/engine/system/enginememory.h"

namespace engine
{
	// Copies three floats (by value, which keeps the engine's loads before its stores; name guessed)
	inline void CopyVector(math::Vector from, math::Vector* to)
	{
		to->Set(from.x, from.y, from.z);
	}

	// Adds a record for the effect (the handle passes by value, which lets it share a stack slot; name guessed)
	inline void AddEffectLOD(unsigned int effect, EffectLOD* lod)
	{
		render::GetEffectManager()->AddLOD(&effect, lod);
	}

	// What the tracks run for, seen the way the bias and disable actions test it: an IRefCount-derived object whose
	// kind says where its owner is kept (the engine's class is not named)
	struct LodOwner : core::IRefCount
	{
		int unknown4;
		int kind;  // +0x8
	};

	// The owner when it is a set of effect parameters (a kind in 0x30000 - 0x3FFFF), else none
	inline core::IRefCount* AsParamsOwner(core::IRefCount* owner)
	{
		LodOwner* lodOwner = (LodOwner*)owner;
		if (lodOwner == 0)
		{
			return 0;
		}
		int kind = lodOwner->kind;
		return (kind >= 0x30000 && kind < 0x40000) ? owner : 0;
	}

	// FUNCTION: ENGINE 0x108B9700
	EffectLODDisableAction::EffectLODDisableAction(fight::Track* listener, EffectLODDisableTrack* newTrack, core::IRefCount* owner)
		: fight::Action(0xE00), watch(listener), link(newTrack), unknown34(0)
	{
		AssignSharedRef(&unknown34, AsParamsOwner(owner));
	}

	// FUNCTION: ENGINE 0x108B9660
	EffectLODDisableAction::~EffectLODDisableAction()
	{
		ReleaseSharedRef(unknown34);
		sequencer.End();
	}

	// FUNCTION: ENGINE 0x108B95D0
	void EffectLODDisableAction::Slot6()
	{
		sequencer.Reset();
	}

	// FUNCTION: ENGINE 0x108B97D0
	bool EffectLODDisableAction::Slot5(int arg, float value)
	{
		if (unknown34 != 0)
		{
			float elapsed = ((EffectParams*)unknown34)->unknown10;
			float start = link.object->lodStartDistance;
			EffectLOD* lod = new (10) EffectLODDisable(start + elapsed);
			AddEffectLOD(((EffectParams*)unknown34)->unknownC, lod);
		}
		return false;
	}

	// FUNCTION: ENGINE 0x108B98C0
	void EffectLODSwitchAction::Slot6()
	{
	}

	// FUNCTION: ENGINE 0x108BA160
	bool EffectLODBiasAction::Slot5(int arg, float value)
	{
		if (unknown28 != 0)
		{
			float elapsed = ((EffectParams*)unknown28)->unknown10;
			float start = link.object->lodStartDistance;
			EffectLODBias* lod = new (10) EffectLODBias(start + elapsed, link.object->lodUpdateRateMilliseconds);
			if (link.object->biases)
			{
				lod->hasBiases = true;
				lod->biases.values[0] = link.object->biasesEmissionRate;
				lod->biases.values[1] = link.object->biasesSize1D;
				lod->biases.values[2] = link.object->biasesGeneratorWidth;
				lod->biases.values[3] = link.object->biasesGeneratorHeight;
				lod->biases.values[4] = link.object->biasesLifeSpan;
				lod->biases.values[5] = link.object->biasesSpeed;
				lod->biases.values[6] = link.object->biasesSpin1D;
				lod->biases.values[7] = link.object->biasesWeight;
				lod->biases.values[8] = link.object->biasesAngle;
				lod->biases.values[9] = link.object->biasesGravity;
				lod->biases.values[10] = link.object->biasesDrag;
				lod->biases.values[11] = link.object->biasesColourRed;
				lod->biases.values[12] = link.object->biasesColourGreen;
				lod->biases.values[13] = link.object->biasesColourBlue;
				lod->biases.values[14] = link.object->biasesAlpha;
				lod->biases.values[15] = link.object->biasesColourOverLifeRed;
				lod->biases.values[16] = link.object->biasesColourOverLifeGreen;
				lod->biases.values[17] = link.object->biasesColourOverLifeBlue;
				lod->biases.values[18] = link.object->biasesAlphaOverLife;
				lod->biases.values[23] = link.object->biasesLifeSpanVariance;
				lod->biases.values[24] = link.object->biasesSpeedVariance;
				lod->biases.values[25] = link.object->biasesSize1DVariance;
				lod->biases.values[26] = link.object->biasesSpin1DVariance;
				lod->biases.values[27] = link.object->biasesWeightVariance;
				lod->biases.values[28] = link.object->biasesAngleVariance;
				lod->biases.values[29] = link.object->biasesColourVariance;
				lod->biases.values[30] = link.object->biasesAlphaVariance;
				lod->biases.values[19] = link.object->biasesGeneratorRadius;
				lod->biases.values[20] = link.object->biasesGeneratorRadial;
				lod->biases.values[21] = link.object->biasesGeneratorHorizSpread;
				lod->biases.values[22] = link.object->biasesGeneratorVertSpread;
				CopyVector(link.object->biasesMeshGeneratorScale, reinterpret_cast<math::Vector*>(&lod->biases.values[31]));
			}
			if (link.object->overrides)
			{
				lod->hasOverrides = true;
				lod->overrides.values[0] = link.object->overridesEmissionRate;
				lod->overrides.values[1] = link.object->overridesEmissionRatePerMeter;
				lod->overrides.values[2] = link.object->overridesLifeSpan;
				lod->overrides.values[3] = link.object->overridesSpeed;
				lod->overrides.values[4] = link.object->overridesSize1D;
				lod->overrides.values[5] = link.object->overridesSpin1D;
				lod->overrides.values[6] = link.object->overridesWeight;
				lod->overrides.values[7] = link.object->overridesAngle;
				lod->overrides.values[8] = link.object->overridesGravity;
				lod->overrides.values[9] = link.object->overridesDrag;
				lod->overrides.values[10] = link.object->overridesColourRed;
				lod->overrides.values[11] = link.object->overridesColourGreen;
				lod->overrides.values[12] = link.object->overridesColourBlue;
				lod->overrides.values[13] = link.object->overridesAlpha;
				lod->overrides.values[14] = link.object->overridesGeneratorWidth;
				lod->overrides.values[15] = link.object->overridesGeneratorHeight;
				lod->overrides.values[16] = link.object->overridesLifeSpanVariance;
				lod->overrides.values[17] = link.object->overridesSpeedVariance;
				lod->overrides.values[18] = link.object->overridesSize1DVariance;
				lod->overrides.values[19] = link.object->overridesSpin1DVariance;
				lod->overrides.values[20] = link.object->overridesWeightVariance;
				lod->overrides.values[21] = link.object->overridesAngleVariance;
				lod->overrides.values[22] = link.object->overridesColourVariance;
				lod->overrides.values[23] = link.object->overridesAlphaVariance;
			}
			AddEffectLOD(((EffectParams*)unknown28)->unknownC, lod);
		}
		return false;
	}

	// FUNCTION: ENGINE 0x108B9FA0
	void EffectLODBiasAction::Slot6()
	{
	}

	// FUNCTION: ENGINE 0x108B9A10
	EffectLODSwitchAction::EffectLODSwitchAction(EffectLODSwitchTrack* newTrack, core::IRefCount* owner)
		: fight::Action(0xE00), link(newTrack), unknown28(0), unknown2c(0)
	{
		AssignRefCounted(&unknown28, owner);
	}

	// FUNCTION: ENGINE 0x108B9980
	EffectLODSwitchAction::~EffectLODSwitchAction()
	{
		core::SafeReleaseRef(unknown28);
		ReleaseSharedRef(unknown2c);
	}

	// FUNCTION: ENGINE 0x108BA0B0
	EffectLODBiasAction::EffectLODBiasAction(EffectLODBiasTrack* newTrack, core::IRefCount* owner)
		: fight::Action(0xE00), link(newTrack), unknown28(0)
	{
		AssignSharedRef(&unknown28, AsParamsOwner(owner));
	}

	// FUNCTION: ENGINE 0x108BA030
	EffectLODBiasAction::~EffectLODBiasAction()
	{
		ReleaseSharedRef(unknown28);
	}

	// FUNCTION: ENGINE 0x108B9850
	fight::Action* EffectLODDisableTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		return new EffectLODDisableAction(listener, this, owner);
	}

	// FUNCTION: ENGINE 0x108B9BA0
	fight::Action* EffectLODSwitchTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		return new EffectLODSwitchAction(this, owner);
	}

	// FUNCTION: ENGINE 0x108BA500
	fight::Action* EffectLODBiasTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		return new EffectLODBiasAction(this, owner);
	}

	// FUNCTION: ENGINE 0x108B95E0
	int EffectLODDisableAction::Unknown108B95E0()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x108B96F0
	int EffectLODDisableAction::Unknown108B96F0()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x108B98D0
	int EffectLODSwitchAction::Unknown108B98D0()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x108B9A00
	int EffectLODSwitchAction::Unknown108B9A00()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x108B9FB0
	int EffectLODBiasAction::Unknown108B9FB0()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x108BA0A0
	int EffectLODBiasAction::Unknown108BA0A0()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x108B9890
	float EffectLODSwitchAction::Unknown108B9890()
	{
		return *(float*)((char*)this + 0x18);
	}

	// FUNCTION: ENGINE 0x108B98A0
	void* EffectLODSwitchAction::Unknown108B98A0()
	{
		return (void*)((char*)this + 0x10);
	}

	// FUNCTION: ENGINE 0x108B98B0
	int EffectLODSwitchAction::Unknown108B98B0()
	{
		return *(int*)((char*)this + 0x1C);
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x108B97B0
// FUNCTION: ENGINE 0x108B9A70
// FUNCTION: ENGINE 0x108BA140
// FUNCTION: ENGINE 0x104FF060
