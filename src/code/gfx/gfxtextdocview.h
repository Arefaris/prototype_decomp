// The text document view of the Scaleform GFx library inside the engine DLL: the styled text, the document it keeps
// and whoever listens to it (class names from the RTTI; method and member names are guesses).
#ifndef GFX_GFXTEXTDOCVIEW_H
#define GFX_GFXTEXTDOCVIEW_H

#include "code/gfx/gasobject.h"

#include <stddef.h>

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

	// 0x10A3E5D0: how long the text is
	unsigned int Unknown10A3E5D0();
};

template<class T>
inline T GMin(T a, T b)
{
	return a < b ? a : b;
}
template<class T>
inline T GMax(T a, T b)
{
	return b < a ? a : b;
}

// The text under the editor's cursor
class GFxTextDocument
{
public:
	unsigned char unknown00[0x24];
	unsigned int mSelectionStart; // 0x24
	unsigned int mSelectionEnd;   // 0x28

	unsigned int GetBeginIndex() const
	{
		return GMin(mSelectionStart, mSelectionEnd);
	}
	unsigned int GetEndIndex() const
	{
		return GMax(mSelectionStart, mSelectionEnd);
	}

	// 0x10A2D890
	void SetRange(int beginIndex, int endIndex);
};

// What edits the text of a field (vftable of its own; only what the field reads is declared)
class GFxTextEditorKit
{
public:
	// 0x10A32310 / 0x10A332A0
	void Unknown10A32310(int argument0, int argument1);
	// 0x10A33A60
	void Unknown10A33A60(float time);
	void Unknown10A332A0(unsigned int argument0, int argument1);
	// 0x10A32300 / 0x10A342E0 / 0x10A326A0
	int GetCursorPos();
	void SetSelection(int beginIndex, int endIndex);
	void ClearMouseSelection();

	unsigned char unknown00[0x10];
	GFxTextDocument* mDocView;    // 0x10
	unsigned char unknown14[0x50 - 0x14];
	unsigned int mTextColor;      // 0x50
	int mUnknown54;               // 0x54
	unsigned char unknown58[0x60 - 0x58];
	unsigned short mFlags;        // 0x60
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

	// 0x10A30270: the rectangle of the view
	const GRectF& Unknown10A30270();
	// 0x10A2A140
	void Unknown10A2A140(int argument0, int argument1, int argument2, int argument3);

	GFxStyledText* mText;         // 0x10
	unsigned char unknown14[0x11C - 0x14];
	GFxTextEditorKit* mEditorKit; // 0x11C
	unsigned char unknown120[0x14E - 0x120];
	unsigned char mDirtyBits;     // 0x14E
};

// The part of a text field that the script's TextField class drives (vftable 0x10E9062C, eighty three slots)
class GASTextField : public GFxASCharacter
{
public:
	// slots 73 - 82
	virtual void Unknown124(int beginIndex, int endIndex) = 0;
	virtual int Unknown128() const = 0;
	virtual int Unknown12C() const = 0;
	virtual int Unknown130() const = 0;
	virtual void Unknown134(bool value) = 0;
	virtual void Unknown138(bool value) = 0;
	virtual void Unknown13C(int argument0, int argument1, int argument2, int argument3) = 0;
	virtual void Unknown140(int argument0, int argument1, int argument2) = 0;
	virtual int Unknown144() const = 0;
	virtual unsigned int Unknown148() const = 0;
};

// What a text field of a movie was defined as
class GFxEditTextCharacterDef : public GFxCharacterDef
{
public:
	unsigned char unknown10[0x50 - 0x10];
	unsigned char mFlags; // 0x50
};

// A text field on the stage (vftables 0x10E90F54 and 0x10E90EEC)
class GFxEditTextCharacter : public GASTextField
{
public:
	class TextDocumentListener : public GFxTextDocView::DocumentListener
	{
	public:
		virtual void Unknown08(int argument0, int argument1);
		virtual void Unknown0C(int argument0, int argument1);
		virtual void Unknown10(int argument);
		virtual void Unknown14(int argument);
		virtual void Unknown20(int argument);
		// slot 9
		virtual GString Unknown24();

		// 0x109C4CD0
		void Unknown9C4CD0();
		// the field this listener is part of
		GFxEditTextCharacter* GetCharacter();
	};

	virtual void Unknown20(int argument);
	virtual GFxCharacterDef* GetCharacterDef() const;
	virtual void Unknown74();
	virtual void UnknownAC();
	virtual bool Unknown80(int argument);
	virtual int GetObjectType() const;
	virtual bool UnknownB0() const;
	virtual bool UnknownB4() const;
	virtual bool UnknownB8() const;
	virtual bool UnknownC8(int argument0, int argument1);
	virtual int UnknownD4() const;
	virtual int UnknownD8() const;
	virtual int UnknownEC() const;
	virtual int Unknown120() const;
	virtual const char* GetTextValue(GASEnvironment* environment) const;
	virtual GRectF GetBounds(const GMatrix2D& matrix) const;
	virtual bool PointTestLocal(const void* point, unsigned char mask) const;
	virtual int Unknown34(int argument0, int argument1, int argument2);
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
	virtual void Display(void* context);
	virtual void Unknown68(bool value, int argument1);
	virtual void Unknown70();
	virtual bool Unknown78(const GFxEventId& event, int argument);
	virtual bool Unknown7C(int argument);
	virtual bool Unknown84(const GFxEventId& event);
	virtual void UnknownC0(int argument0, int argument1, int argument2);
	virtual bool UnknownDC(const GFxEventId& event);
	virtual void UnknownF0();

	virtual void Unknown124(int beginIndex, int endIndex);
	virtual int Unknown128() const;
	virtual int Unknown12C() const;
	virtual int Unknown130() const;
	virtual void Unknown134(bool value);
	virtual void Unknown138(bool value);
	virtual void Unknown13C(int argument0, int argument1, int argument2, int argument3);
	virtual void Unknown140(int argument0, int argument1, int argument2);
	virtual int Unknown144() const;
	virtual unsigned int Unknown148() const;

	// 0x109BACF0
	void CreateEditorKit();
	// 0x109C15E0
	void Unknown9C15E0();
	// 0x109C2700 / 0x109C2BF0
	void Unknown9C2700(const void* argument0, unsigned char argument1);
	void Unknown9C2BF0();

	GFxEditTextCharacterDef* mDef; // 0x98
	GFxTextDocView* mDocView;      // 0x9C
	unsigned char unknownA0[0xC4 - 0xA0];
	unsigned short mTextFlags;     // 0xC4
	unsigned char unknownC6[2];
	char* mUnknownC8;              // 0xC8

	TextDocumentListener mListener; // 0xCC
	unsigned char unknownDC[0xE4 - 0xDC];
	int mUnknownE4;                // 0xE4
};

inline GFxEditTextCharacter* GFxEditTextCharacter::TextDocumentListener::GetCharacter()
{
	return (GFxEditTextCharacter*)((char*)this - offsetof(GFxEditTextCharacter, mListener));
}

#endif
