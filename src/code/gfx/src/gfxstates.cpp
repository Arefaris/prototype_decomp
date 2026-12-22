// Small state, task and listener classes of the Scaleform GFx library (file name guessed).
#include "code/gfx/gfxstates.h"
#include "code/gfx/grenderer.h"

class GFxStream;
class GFxLoadProcess;

// FUNCTION: ENGINE 0x10976A90
template<>
bool GFxLogBase<GFxLoaderImpl>::IsVerboseAction() const
{
	return true;
}

// FUNCTION: ENGINE 0x10976900
template<>
bool GFxLogBase<GFxSharedStateImpl>::IsVerboseAction() const
{
	return true;
}

// FUNCTION: ENGINE 0x1098DFB0
template<>
bool GFxLogBase<GFxLoadProcess>::IsVerboseAction() const
{
	return true;
}

// FUNCTION: ENGINE 0x109B6CC0
template<>
bool GFxLogBase<GFxStream>::IsVerboseAction() const
{
	return true;
}

// FUNCTION: ENGINE 0x109CCC30
template<>
bool GFxLogBase<GFxActionLogger>::IsVerboseAction() const
{
	return true;
}

// FUNCTION: ENGINE 0x10A0BC70
template<>
bool GFxLogBase<GFxCharacter>::IsVerboseAction() const
{
	return true;
}

// FUNCTION: ENGINE 0x109CAB40
bool GFxActionLogger::IsVerboseAction() const
{
	return mVerboseAction;
}

// FUNCTION: ENGINE 0x10976FE0
void GFxTask::OnAbandon(bool abandoned)
{
}

// FUNCTION: ENGINE 0x10978180
void GFxMovieImageLoadTask::OnAbandon(bool abandoned)
{
}

// FUNCTION: ENGINE 0x109E5200
bool GFxLoadQueueEntryMT::Unknown08()
{
	return true;
}

// FUNCTION: ENGINE 0x109BC990
void GFxTextClipboard::SetText(const wchar_t* text, unsigned int length)
{
}

// FUNCTION: ENGINE 0x109CE7E0
void GFxKeyboardState::IListener::OnKeyDown(void* movie, unsigned int code, unsigned char ascii, unsigned int character)
{
}

// FUNCTION: ENGINE 0x109CE7F0
void GFxKeyboardState::IListener::OnKeyUp(void* movie, unsigned int code, unsigned char ascii, unsigned int character)
{
}

// FUNCTION: ENGINE 0x109CE800
void GFxKeyboardState::IListener::Update(int argument0, int argument1, int argument2)
{
}

// FUNCTION: ENGINE 0x1096D450
void GRenderer::EventHandler::OnEvent(GRenderer* renderer, int event)
{
}

// FUNCTION: ENGINE 0x109E6F60
GFxSharedState* GFxFontManagerStates::GetStateBagImpl() const
{
	return mStateBag;
}

// FUNCTION: ENGINE 0x109B3670
GFxState* GFxFontManagerStates::GetStateAddRef(int type) const
{
	if (type == 0x12)
	{
		if (mFontLib != 0)
		{
			mFontLib->AddRef();
		}
		return mFontLib;
	}
	if (type == 0x14)
	{
		if (mFontMap != 0)
		{
			mFontMap->AddRef();
		}
		return mFontMap;
	}
	if (type == 0x13)
	{
		if (mFontProvider != 0)
		{
			mFontProvider->AddRef();
		}
		return mFontProvider;
	}
	if (type == 3)
	{
		if (mTranslator != 0)
		{
			mTranslator->AddRef();
		}
		return mTranslator;
	}
	return mStateBag->GetStateAddRef(type);
}
