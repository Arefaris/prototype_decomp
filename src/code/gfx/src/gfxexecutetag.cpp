// The tags of a frame of the Scaleform GFx library inside the engine DLL (see gfxexecutetag.h).
#include "code/gfx/gfxexecutetag.h"

// FUNCTION: ENGINE 0x1097E1A0
void GASExecuteTag::Execute(GFxSprite* sprite)
{
}

// FUNCTION: ENGINE 0x1097E1B0
void GASExecuteTag::ExecuteWithPriority(GFxSprite* sprite, int priority)
{
	Execute(sprite);
}

// FUNCTION: ENGINE 0x1097E1C0
void GASExecuteTag::ExecuteState(GFxSprite* sprite)
{
}

// FUNCTION: ENGINE 0x1097E1D0
void GASExecuteTag::ExecuteStateWithPriority(GFxSprite* sprite, int priority)
{
	ExecuteState(sprite);
}

// FUNCTION: ENGINE 0x1097E1E0
bool GASExecuteTag::IsRemoveTag() const
{
	return false;
}

// FUNCTION: ENGINE 0x1097E1F0
bool GASExecuteTag::IsActionTag() const
{
	return false;
}

// FUNCTION: ENGINE 0x1097E200
bool GASExecuteTag::IsInitImportActionsTag() const
{
	return false;
}

// FUNCTION: ENGINE 0x1097E230
GFxResourceId GASExecuteTag::GetResourceId() const
{
	return GFxResourceId(0xFFFFFFFF, 0x40000);
}

// FUNCTION: ENGINE 0x1097E2A0
bool GFxInitImportActions::IsInitImportActionsTag() const
{
	return true;
}

// FUNCTION: ENGINE 0x1097ED70
void GFxSetBackgroundColor::ExecuteState(GFxSprite* sprite)
{
	Execute(sprite);
}

// FUNCTION: ENGINE 0x1097EEA0
void GFxRemoveObject2::ExecuteState(GFxSprite* sprite)
{
	Execute(sprite);
}

// FUNCTION: ENGINE 0x1097EEB0
bool GFxRemoveObject2::IsRemoveTag() const
{
	return true;
}

// FUNCTION: ENGINE 0x109CEAC0
bool GASDoAction::IsActionTag() const
{
	return true;
}

// FUNCTION: ENGINE 0x109D2010
bool GASDoInitAction::IsActionTag() const
{
	return false;
}

// FUNCTION: ENGINE 0x109F01D0
void GFxPlaceObject2::ExecuteState(GFxSprite* sprite)
{
	Execute(sprite);
}
