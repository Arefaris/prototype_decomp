// scaleformp3d::FlashStyleState (the unit of 0x10968040; file name guessed from the class). Names are guesses.
#include "code/scaleformp3d/flashrenderer.h"

namespace scaleformp3d
{
	// FUNCTION: ENGINE 0x10968040
	void FlashStyleState::Disable()
	{
		mMode = 0;
	}

	// FUNCTION: ENGINE 0x10968050
	void FlashStyleState::SetColour(GColor colour)
	{
		mMode = 1;
		mColour.mRaw = colour.mRaw;
	}

	// FUNCTION: ENGINE 0x10968060
	void FlashStyleState::SetCxform(const GCxform& cxform)
	{
		mCxform = cxform;
		if (mCxform.M[0][1] > 1.0f || mCxform.M[1][1] > 1.0f || mCxform.M[2][1] > 1.0f || mCxform.M[3][1] > 1.0f)
		{
			mHasAdd = true;
		}
		else
		{
			mHasAdd = false;
		}
	}

	// FUNCTION: ENGINE 0x10968130
	void FlashStyleState::SetBitmap(const FlashFill* fill, const GCxform& cxform)
	{
		mMode = 2;
		mFill.Copy(*fill);
		mColour.mRaw = 0xFFFFFFFF;
		SetCxform(cxform);
	}

	// FUNCTION: ENGINE 0x10968190
	void FlashStyleState::SetGouraud(int type, const FlashFill* fill0, const FlashFill* fill1, const FlashFill* fill2,
		const GCxform& cxform)
	{
		if (fill0 == 0 && fill1 == 0 && fill2 == 0)
		{
			SetCxform(cxform);
			mFill.mTexture = 0;
		}
		else
		{
			const FlashFill* fill = fill0;
			if (fill == 0)
			{
				fill = fill1;
			}
			SetBitmap(fill, cxform);
			if (fill1 != 0)
			{
				mFill2.Copy(*fill1);
			}
		}
		mGouraudType = type;
		mMode = 3;
	}

	// FUNCTION: ENGINE 0x109683D0
	void FlashStyleState::Apply(FlashRenderer* renderer)
	{
		switch (mMode)
		{
		case 1:
			ApplyColour(renderer);
			break;
		case 2:
			ApplyBitmap(renderer);
			break;
		case 3:
			ApplyGouraud(renderer);
			break;
		}
	}
}
