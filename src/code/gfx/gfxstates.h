// Small state, task and listener classes of the Scaleform GFx library inside the engine DLL (class names from the RTTI;
// method and member names are guesses).
#ifndef GFX_GFXSTATES_H
#define GFX_GFXSTATES_H

#include "code/gfx/gfxloader.h"

// A piece of work for the threads that load (vftable 0x10E8DFB0)
class GFxTask : public GRefCountBase<GFxTask>
{
public:
	virtual void Execute() = 0;
	virtual void OnAbandon(bool abandoned);
};

class GFxLoaderTask : public GFxTask
{
};

class GFxMovieImageLoadTask : public GFxLoaderTask
{
public:
	virtual void OnAbandon(bool abandoned);
};

// What the movie asks of the queue of loads (vftable 0x10E931BC)
class GFxLoadQueueEntryMT : public GNewOverrideBase
{
public:
	virtual ~GFxLoadQueueEntryMT()
	{
	}
	virtual void Process() = 0;
	// slot 2
	virtual bool Unknown08();
};

// Text copied and pasted by the text fields
class GFxTextClipboard : public GFxState
{
public:
	virtual void SetText(const wchar_t* text, unsigned int length);
};

// The keys held down, and who is told of them
class GFxKeyboardState
{
public:
	class IListener : public GRefCountBase<IListener>
	{
	public:
		virtual void OnKeyDown(void* movie, unsigned int code, unsigned char ascii, unsigned int character);
		virtual void OnKeyUp(void* movie, unsigned int code, unsigned char ascii, unsigned int character);
		virtual void Update(int argument0, int argument1, int argument2);
	};
};

// Writes what the scripts do
class GFxActionLogger : public GFxLogBase<GFxActionLogger>
{
public:
	virtual bool IsVerboseAction() const;

	unsigned char unknown04[5];
	bool mVerboseAction; // 0x09
};

// The states a font manager is made with (vftables 0x10E931E4 and 0x10E931FC)
class GFxFontManagerStates : public GRefCountBase<GFxFontManagerStates>, public GFxSharedState
{
public:
	virtual GFxSharedState* GetStateBagImpl() const;
	virtual GFxState* GetStateAddRef(int type) const;

	GFxState* mFontLib;       // 0x14
	GFxState* mFontMap;       // 0x18
	GFxState* mFontProvider;  // 0x1C
	GFxState* mTranslator;    // 0x20
	GFxSharedState* mStateBag; // 0x24
};

#endif
