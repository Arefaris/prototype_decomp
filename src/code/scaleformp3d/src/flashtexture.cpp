// scaleformp3d::FlashTexture and FlashTextureInfo (file name guessed).
#include "code/scaleformp3d/flashtexture.h"

namespace scaleformp3d
{
	// FUNCTION: ENGINE 0x10966C60
	unsigned int FlashTextureInfo::GetWidth() const
	{
		return mWidth;
	}

	// FUNCTION: ENGINE 0x10966C70
	unsigned int FlashTextureInfo::GetHeight() const
	{
		return mHeight;
	}

	// FUNCTION: ENGINE 0x10966C80
	void FlashTextureInfo::OnChange(GRenderer* renderer, int event)
	{
	}

	// FUNCTION: ENGINE 0x10966C90
	bool FlashTextureInfo::Recreate(GRenderer* renderer)
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10966CA0
	bool FlashTextureInfo::Unknown14()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10966CB0
	GRenderer* FlashTexture::GetRenderer() const
	{
		return mRenderer;
	}

	// FUNCTION: ENGINE 0x10966CC0
	bool FlashTexture::IsDataValid() const
	{
		return mImageData != 0;
	}

	// FUNCTION: ENGINE 0x10966CF0
	bool FlashTexture::InitTexture(GImageBase* image, int width, int height)
	{
		return SetImageData(image->mData);
	}

	// FUNCTION: ENGINE 0x10966E90
	bool FlashTexture::InitDynamicTexture(int width, int height, int format)
	{
		return false;
	}

	// FUNCTION: ENGINE 0x10966EA0
	bool FlashTexture::Unknown2C(int argument0, int argument1, int argument2)
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10967590
	void* FlashTextureImplNode::GetUserData() const
	{
		return mUserData;
	}

	// FUNCTION: ENGINE 0x109675A0
	void FlashTextureImplNode::SetUserData(void* userData)
	{
		mUserData = userData;
	}
}
