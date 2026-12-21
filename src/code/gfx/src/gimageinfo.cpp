// GImageInfo and the base of the image descriptions with a texture of the Scaleform GFx library inside the engine DLL
// (file name guessed).
#include "code/gfx/gtexture.h"

// FUNCTION: ENGINE 0x10982F40
unsigned int GImageInfo::GetWidth() const
{
	if (mTargetWidth)
	{
		return mTargetWidth;
	}
	return mImage ? mImage->mWidth : 0;
}

// FUNCTION: ENGINE 0x10982F60
unsigned int GImageInfo::GetHeight() const
{
	if (mTargetHeight)
	{
		return mTargetHeight;
	}
	return mImage ? mImage->mHeight : 0;
}

// FUNCTION: ENGINE 0x10982FF0
bool GImageInfo::Recreate(GRenderer* renderer)
{
	GTexture* texture = mTexture;
	if (texture && mImage)
	{
		if (texture->InitTexture(mImage, mTargetWidth, mTargetHeight))
		{
			return true;
		}
	}
	return false;
}

// FUNCTION: ENGINE 0x10983210
void GImageInfoBaseImpl::OnChange(GRenderer* renderer, int event)
{
	if (mTexture && event == 2)
	{
		mTexture->RemoveChangeHandler(this);
		if (mTexture)
		{
			mTexture->Release();
		}
		mTexture = 0;
	}
}

// FUNCTION: ENGINE 0x109832C0
unsigned int GImageInfo::GetImageInfoType() const
{
	return 0;
}
