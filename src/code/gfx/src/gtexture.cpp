// The defaults of the texture change handler and of the image descriptions of the Scaleform GFx library inside the
// engine DLL (file name guessed).
#include "code/gfx/gtexture.h"

// FUNCTION: ENGINE 0x10966BE0
void GTexture::ChangeHandler::OnChange(GRenderer* renderer, int event)
{
}

// FUNCTION: ENGINE 0x10966BF0
bool GTexture::ChangeHandler::Recreate(GRenderer* renderer)
{
	return false;
}

// FUNCTION: ENGINE 0x10967090
unsigned int GImageInfoBase::GetImageInfoType() const
{
	return 1;
}
