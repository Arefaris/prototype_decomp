// The textures of the Flash player's renderer (class names from the RTTI: scaleformp3d::FlashTexture, its bases and
// scaleformp3d::FlashTextureInfo; member names are guesses).
#ifndef SCALEFORMP3D_FLASHTEXTURE_H
#define SCALEFORMP3D_FLASHTEXTURE_H

#include "code/gfx/gtexture.h"

namespace scaleformp3d
{
	// The place of a texture among those of its renderer
	class FlashRendererNode : public GTexture
	{
	public:
		FlashRendererNode* mPrevious; // 0x08
		FlashRendererNode* mNext;     // 0x0C
	};

	class FlashTextureImplNode : public FlashRendererNode
	{
	public:
		virtual void* GetUserData() const;
		virtual void SetUserData(void* userData);

		void* mUserData; // 0x10
	};

	class FlashTexture : public FlashTextureImplNode
	{
	public:
		virtual bool InitTexture(GImageBase* image, int width, int height);
		virtual bool InitDynamicTexture(int width, int height, int format);
		virtual GRenderer* GetRenderer() const;
		virtual bool IsDataValid() const;
		// slots 11 - 13
		virtual bool Unknown2C(int argument0, int argument1, int argument2);
		virtual bool Unknown30(int argument0);
		virtual bool SetImageData(void* data);

		int mUnknown14;      // 0x14
		int mUnknown18;      // 0x18
		GRenderer* mRenderer; // 0x1C
		void* mImageData;    // 0x20
	};

	class FlashTextureInfo : public GImageInfoBase
	{
	public:
		virtual void OnChange(GRenderer* renderer, int event);
		virtual bool Recreate(GRenderer* renderer);
		virtual unsigned int GetWidth() const;
		virtual unsigned int GetHeight() const;
		// slot 5 of the primary vftable
		virtual bool Unknown14();

		int mUnknown14;       // 0x14
		unsigned int mWidth;  // 0x18
		unsigned int mHeight; // 0x1C
	};
}

#endif
