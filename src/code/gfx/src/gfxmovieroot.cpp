// The movie being played of the Scaleform GFx library inside the engine DLL (see gfxcharacter.h).
#include "code/gfx/gfxsprite.h"

// FUNCTION: ENGINE 0x109E5440
void GFxMovieRoot::GetViewport(Viewport* viewport) const
{
	*viewport = mViewport;
}

// FUNCTION: ENGINE 0x109E5460
void GFxMovieRoot::SetViewScaleMode(int mode)
{
	mViewScaleMode = mode;
	SetViewport(mViewport);
}

// FUNCTION: ENGINE 0x109E5480
void GFxMovieRoot::SetViewAlignment(int alignment)
{
	mViewAlignment = alignment;
	SetViewport(mViewport);
}

// FUNCTION: ENGINE 0x109E5570
int GFxMovieRoot::GetCurrentFrame() const
{
	return mLevel0 ? mLevel0->Unknown100() : 0;
}

// FUNCTION: ENGINE 0x109E5590
int GFxMovieRoot::HasLooped() const
{
	return mLevel0 ? (unsigned char)mLevel0->Unknown128() : 0;
}

// FUNCTION: ENGINE 0x109E55B0
void GFxMovieRoot::GotoFrame(int frame)
{
	if (mLevel0)
	{
		mLevel0->Unknown108(frame);
	}
}

// FUNCTION: ENGINE 0x109E55D0
void GFxMovieRoot::SetPlayState(int state)
{
	if (mLevel0)
	{
		mLevel0->Unknown10C(state);
	}
}

// FUNCTION: ENGINE 0x109E55F0
int GFxMovieRoot::GetPlayState() const
{
	if (!mLevel0)
	{
		return 1;
	}
	return mLevel0->mUnknownB0;
}

// FUNCTION: ENGINE 0x109E5610
void GFxMovieRoot::SetVisible(bool visible)
{
	if (mLevel0)
	{
		mLevel0->UnknownA4(visible);
	}
}

// FUNCTION: ENGINE 0x109E5630
int GFxMovieRoot::GetVisible() const
{
	return mLevel0 ? mLevel0->Unknown0C() : 0;
}

// FUNCTION: ENGINE 0x109E5720
bool GFxMovieRoot::GetDirtyFlag(bool reset)
{
	bool dirty = mUnknown9CA;
	if (reset)
	{
		mUnknown9CA = false;
	}
	return dirty;
}

// FUNCTION: ENGINE 0x109E7770
GFxMovieDef* GFxMovieRoot::GetMovieDef() const
{
	return mMovieDef;
}

// FUNCTION: ENGINE 0x109E7AB0
void GFxMovieRoot::SetExternalInterfaceRetVal(const void* value)
{
	Unknown9E7780(value, mExternalRetVal);
}

// FUNCTION: ENGINE 0x109E9CE0
void GFxMovieRoot::GetMouseState(unsigned int mouse, float* x, float* y, unsigned int* buttons)
{
	if (mouse < mMouseCursorCount)
	{
		GPointF position = mMouse[mouse].mPosition;
		position.x = (GFxTwipsToPixels(position.x) - mOffsetX) / mScaleX;
		position.y = (GFxTwipsToPixels(position.y) - mOffsetY) / mScaleY;
		if (x)
		{
			*x = position.x;
		}
		if (y)
		{
			*y = position.y;
		}
		if (buttons)
		{
			*buttons = mMouse[mouse].mButtons;
		}
	}
}

// FUNCTION: ENGINE 0x109F5070
void GFxMovieRoot::SetMouseCursorCount(unsigned int count)
{
	mMouseCursorCount = count > 4 ? 4 : count;
}

// FUNCTION: ENGINE 0x109F5090
unsigned int GFxMovieRoot::GetMouseCursorCount() const
{
	return mMouseCursorCount;
}

// FUNCTION: ENGINE 0x109F50A0
int GFxMovieRoot::GetViewScaleMode() const
{
	return mViewScaleMode;
}

// FUNCTION: ENGINE 0x109F50B0
int GFxMovieRoot::GetViewAlignment() const
{
	return mViewAlignment;
}

// FUNCTION: ENGINE 0x109F50C0
void GFxMovieRoot::SetVerboseAction(bool verbose)
{
	mUnknownE4 = verbose;
}

// FUNCTION: ENGINE 0x109F50D0
void GFxMovieRoot::SetContinueAnimation(bool continueAnimation)
{
	mUnknownE8 = continueAnimation;
}

// FUNCTION: ENGINE 0x109F50E0
void GFxMovieRoot::SetBackgroundColor(GColor color)
{
	mBackgroundColor.mRaw = color.mRaw;
}

// FUNCTION: ENGINE 0x109F50F0
float GFxMovieRoot::GetBackgroundAlpha() const
{
	return mBackgroundColor.mAlpha / 255.0f;
}

// FUNCTION: ENGINE 0x109F5110
void* GFxMovieRoot::GetUserData() const
{
	return mUserData;
}

// FUNCTION: ENGINE 0x109F5120
void GFxMovieRoot::SetUserData(void* data)
{
	mUserData = data;
}

// FUNCTION: ENGINE 0x109F5130
bool GFxMovieRoot::IsMovieFocused() const
{
	return mUnknownAE9;
}

// FUNCTION: ENGINE 0x109F5160
GFxSharedState* GFxMovieRoot::GetStateBagImpl() const
{
	return mStateBag;
}

// FUNCTION: ENGINE 0x109F51A0
GRectF GFxMovieRoot::GetVisibleFrameRect() const
{
	GRectF result;
	result.Left = GFxTwipsToPixels(mVisibleRect.Left);
	result.Top = GFxTwipsToPixels(mVisibleRect.Top);
	result.Right = GFxTwipsToPixels(mVisibleRect.Right);
	result.Bottom = GFxTwipsToPixels(mVisibleRect.Bottom);
	return result;
}

// FUNCTION: ENGINE 0x109F5200
GRectF GFxMovieRoot::GetSafeRect() const
{
	return mSafeRect;
}

// FUNCTION: ENGINE 0x109F5230
void GFxMovieRoot::SetSafeRect(const GRectF& rect)
{
	mSafeRect = rect;
}

// FUNCTION: ENGINE 0x109F5270
void GFxMovieRoot::SetBackgroundAlpha(float alpha)
{
	unsigned char value = (unsigned char)(alpha * 255.0f);
	if (value >= 255)
	{
		value = 255;
	}
	mBackgroundColor.mAlpha = value;
}
