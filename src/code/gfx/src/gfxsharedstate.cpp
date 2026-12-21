// The state bag of the Scaleform GFx library inside the engine DLL (file name guessed).
#include "code/gfx/gfxsharedstate.h"

// FUNCTION: ENGINE 0x1096A470
GFxSharedState* GFxSharedState::GetStateBagImpl() const
{
	return 0;
}

// FUNCTION: ENGINE 0x1096A480
void GFxSharedState::SetState(int type, GFxState* state)
{
	GFxSharedState* bag = GetStateBagImpl();
	if (bag)
	{
		bag->SetState(type, state);
	}
}

// FUNCTION: ENGINE 0x1096A4A0
GFxState* GFxSharedState::GetStateAddRef(int type) const
{
	GFxSharedState* bag = GetStateBagImpl();
	if (bag)
	{
		return bag->GetStateAddRef(type);
	}
	return 0;
}

// FUNCTION: ENGINE 0x1096A4C0
void GFxSharedState::GetStatesAddRef(GFxState** states, const int* types, unsigned int count) const
{
	GFxSharedState* bag = GetStateBagImpl();
	if (bag)
	{
		bag->GetStatesAddRef(states, types, count);
	}
}
