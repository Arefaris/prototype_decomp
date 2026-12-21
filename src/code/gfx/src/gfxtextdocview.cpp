// The listeners of the text document view of the Scaleform GFx library inside the engine DLL (file name guessed).
#include "code/gfx/gfxtextdocview.h"

// FUNCTION: ENGINE 0x109BA920
bool GFxTextDocView::DocumentListener::Unknown04(int argument0, int argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x109BA930
void GFxTextDocView::DocumentListener::Unknown08(int argument0, int argument1)
{
}

// FUNCTION: ENGINE 0x109BA940
void GFxTextDocView::DocumentListener::Unknown0C(int argument0, int argument1)
{
}

// FUNCTION: ENGINE 0x109BA950
void GFxTextDocView::DocumentListener::Unknown10(int argument)
{
}

// FUNCTION: ENGINE 0x109BA960
void GFxTextDocView::DocumentListener::Unknown14(int argument)
{
}

// FUNCTION: ENGINE 0x109BA970
int GFxTextDocView::DocumentListener::Unknown18(int argument0, int argument1)
{
	return argument1;
}

// FUNCTION: ENGINE 0x109BA980
unsigned short GFxTextDocView::DocumentListener::Unknown1C(int argument0, unsigned short argument1)
{
	return argument1;
}

// FUNCTION: ENGINE 0x109BA990
void GFxTextDocView::DocumentListener::Unknown20(int argument)
{
}

// FUNCTION: ENGINE 0x109C1EA0
void GFxEditTextCharacter::TextDocumentListener::Unknown08(int argument0, int argument1)
{
	TextDocumentListener::Unknown10(argument0);
}

// FUNCTION: ENGINE 0x109C1EB0
void GFxEditTextCharacter::TextDocumentListener::Unknown0C(int argument0, int argument1)
{
	TextDocumentListener::Unknown10(argument0);
}

// FUNCTION: ENGINE 0x10A290C0
void GFxTextDocView::DocumentText::Unknown14(int argument)
{
	mDocumentView->Unknown08(argument);
}

// FUNCTION: ENGINE 0x10A290D0
void GFxTextDocView::DocumentText::OnTextInserting(unsigned int position, unsigned int length, const wchar_t* text)
{
	mDocumentView->SetDirtyFlags(2);
}

// FUNCTION: ENGINE 0x10A290E0
void GFxTextDocView::DocumentText::OnTextInserting(unsigned int position, unsigned int length, const char* text)
{
	mDocumentView->SetDirtyFlags(2);
}

// FUNCTION: ENGINE 0x10A290F0
void GFxTextDocView::DocumentText::OnTextRemoving(unsigned int position, unsigned int length)
{
	mDocumentView->SetDirtyFlags(2);
}

// FUNCTION: ENGINE 0x10A29100
void GFxTextDocView::SetDirtyFlags(unsigned int flags)
{
	if (flags & 0x100)
	{
		mDirtyBits |= 2;
	}
	else
	{
		mDirtyBits |= 1;
	}
}

// FUNCTION: ENGINE 0x10A31F00
void GFxStyledText::OnTextInserting(unsigned int position, unsigned int length, const char* text)
{
}

// FUNCTION: ENGINE 0x10A31F10
void GFxTextDocView::DocumentText::OnParagraphRemoving(const void* paragraph, int argument1, int argument2)
{
}

// FUNCTION: ENGINE 0x10A31F20
void GFxTextDocView::DocumentText::Unknown18()
{
}

// FUNCTION: ENGINE 0x10A3A3F0
void GFxStyledText::OnTextInserting(unsigned int position, unsigned int length, const wchar_t* text)
{
}

// FUNCTION: ENGINE 0x10A3A400
void GFxStyledText::OnTextRemoving(unsigned int position, unsigned int length)
{
}

// FUNCTION: ENGINE 0x10A3A410
void GFxStyledText::Unknown14(int argument)
{
}
