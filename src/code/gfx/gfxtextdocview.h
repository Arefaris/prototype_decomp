// The text document view of the Scaleform GFx library inside the engine DLL: the styled text, the document it keeps
// and whoever listens to it (class names from the RTTI; method and member names are guesses).
#ifndef GFX_GFXTEXTDOCVIEW_H
#define GFX_GFXTEXTDOCVIEW_H

#include "code/gfx/grefcount.h"

// The text with its paragraphs and formats; the slots are told of every change
class GFxStyledText : public GRefCountBase<GFxStyledText>
{
public:
	virtual void OnTextInserting(unsigned int position, unsigned int length, const wchar_t* text);
	virtual void OnTextInserting(unsigned int position, unsigned int length, const char* text);
	virtual void OnTextRemoving(unsigned int position, unsigned int length);
	virtual void OnParagraphRemoving(const void* paragraph, int argument1, int argument2);
	// slots 5 and 6
	virtual void Unknown14(int argument);
	virtual void Unknown18();
};

class GFxTextDocView : public GRefCountBase<GFxTextDocView>
{
public:
	class DocumentText : public GFxStyledText
	{
	public:
		virtual void OnTextInserting(unsigned int position, unsigned int length, const wchar_t* text);
		virtual void OnTextInserting(unsigned int position, unsigned int length, const char* text);
		virtual void OnTextRemoving(unsigned int position, unsigned int length);
		virtual void OnParagraphRemoving(const void* paragraph, int argument1, int argument2);
		virtual void Unknown14(int argument);
		virtual void Unknown18();

		unsigned char unknown10[0x2C - 0x10];
		GFxTextDocView* mDocumentView; // 0x2C
	};

	class DocumentListener : public GRefCountBase<DocumentListener>
	{
	public:
		virtual bool Unknown04(int argument0, int argument1);
		virtual void Unknown08(int argument0, int argument1);
		virtual void Unknown0C(int argument0, int argument1);
		virtual void Unknown10(int argument);
		virtual void Unknown14(int argument);
		virtual int Unknown18(int argument0, int argument1);
		virtual unsigned short Unknown1C(int argument0, unsigned short argument1);
		virtual void Unknown20(int argument);
	};

	// slot 1: what has changed (flag 0x100 is the one that asks for more than a repaint)
	virtual void SetDirtyFlags(unsigned int flags);
	// slot 2
	virtual void Unknown08(int argument);

	unsigned char unknown10[0x14E - 0x10];
	unsigned char mDirtyBits; // 0x14E
};

class GFxEditTextCharacter
{
public:
	class TextDocumentListener : public GFxTextDocView::DocumentListener
	{
	public:
		virtual void Unknown08(int argument0, int argument1);
		virtual void Unknown0C(int argument0, int argument1);
		virtual void Unknown10(int argument);
	};
};

#endif
