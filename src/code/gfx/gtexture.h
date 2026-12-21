// The textures of the Scaleform GFx library inside the engine DLL and the descriptions of the images they are made
// from (class names from the RTTI; method and member names are guesses).
#ifndef GFX_GTEXTURE_H
#define GFX_GTEXTURE_H

#include "code/gfx/gimage.h"

class GRenderer;

class GTexture
{
public:
	// Told of what happens to the texture (vftable of three slots)
	class ChangeHandler
	{
	public:
		virtual ~ChangeHandler()
		{
		}
		virtual void OnChange(GRenderer* renderer, int event);
		virtual bool Recreate(GRenderer* renderer);
	};

	virtual ~GTexture();
	virtual bool InitTextureFromImage(GImageBase* image) = 0;
	virtual bool InitTexture(GImageBase* image, int width, int height) = 0;
	virtual bool InitDynamicTexture(int width, int height, int format) = 0;
	virtual void Update(int level, int count, const void* rects) = 0;
	virtual GRenderer* GetRenderer() const = 0;
	virtual bool IsDataValid() const = 0;
	virtual void* GetUserData() const = 0;
	virtual void SetUserData(void* userData) = 0;
	virtual void AddChangeHandler(ChangeHandler* handler) = 0;
	virtual void RemoveChangeHandler(ChangeHandler* handler) = 0;

	static int ExchangeAdd(volatile int* value, int add)
	{
		int old = *value;
		*value += add;
		return old;
	}
	void Release()
	{
		if (ExchangeAdd(&mRefCount, -1) - 1 == 0)
		{
			delete this;
		}
	}

	volatile int mRefCount; // 0x04
};

// What the player knows of an image before there is a texture of it (the first five slots of its vftable)
class GImageInfoBase : public GRefCountBase<GImageInfoBase>, public GTexture::ChangeHandler
{
public:
	virtual ~GImageInfoBase();
	virtual unsigned int GetWidth() const = 0;
	virtual unsigned int GetHeight() const = 0;
	virtual GTexture* GetTexture(GRenderer* renderer) = 0;
	virtual unsigned int GetImageInfoType() const;
};

// An image kept in memory, with the texture made from it
class GImageInfo : public GImageInfoBase
{
public:
	virtual unsigned int GetWidth() const;
	virtual unsigned int GetHeight() const;
	virtual GTexture* GetTexture(GRenderer* renderer);
	virtual unsigned int GetImageInfoType() const;
	virtual bool Recreate(GRenderer* renderer);

	GTexture* mTexture;         // 0x14
	GImage* mImage;             // 0x18
	unsigned int mTargetWidth;  // 0x1C
	unsigned int mTargetHeight; // 0x20
};

// The base of the image descriptions of the file formats that hold a texture
class GImageInfoBaseImpl : public GImageInfoBase
{
public:
	virtual void OnChange(GRenderer* renderer, int event);

	GTexture* mTexture; // 0x14
};

#endif
