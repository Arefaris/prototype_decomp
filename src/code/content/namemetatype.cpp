// content::NameMetaType: the meta type of the four kinds of name a reflected class can hold (unit 0x105FCC70 - 0x105FD3A2;
// only the small slots so far; the file name is guessed).
#include "code/content/metatype.h"
#include "code/core/hash.h"
#include "code/core/heap.h"
#include "code/core/name.h"
#include "code/core/strings.h"
#include <string.h>
#include "code/scaleformp3d/flashfilecache.h"

namespace core
{
	// The 64-bit names that ignore case (name guess)
	struct CaseInsensitiveKey;
}

namespace fight
{
	// The fight unit's 32-bit name that keeps the case of its text
	struct Name32Text : public core::Name<core::CaseInsensitiveKey32>
	{
		// 0x105AB760
		void SetText(const char* text);
	};
}

namespace content
{
	// FUNCTION: ENGINE 0x105FCC70
	NameMetaType::NameMetaType(bool unknown8, bool unknown9, const char* code)
		: MetaType(code)
	{
		flag8 = unknown8;
		flag9 = unknown9;
	}

	// FUNCTION: ENGINE 0x105FCCA0
	bool NameMetaType::Compare(ReadContext* first, const char* firstName, ReadContext* second,
		const char* secondName, int unused, TextWriter* log)
	{
		unsigned int firstKey = 0;
		if (first != 0)
		{
			first->reader->Read(&firstKey, 1, 4);
		}
		unsigned int secondKey = 0;
		if (second != 0)
		{
			second->reader->Read(&secondKey, 1, 4);
		}
		if (firstKey == secondKey)
		{
			log->WriteUInt(&firstKey);
			return true;
		}
		if (first != 0)
		{
			log->NewLine();
			log->Write("*******************", false);
			log->WriteChar(firstName);
			log->NewLine();
			log->WriteUInt(&firstKey);
		}
		if (second != 0)
		{
			log->NewLine();
			log->Write("*******************", false);
			log->Write(secondName, false);
			log->NewLine();
			log->WriteUInt(&secondKey);
		}
		log->NewLine();
		log->Write("*******************", false);
		log->NewLine();
		return false;
	}

	// FUNCTION: ENGINE 0x105FCDE0
	int NameMetaType::Unknown9(int a, int b)
	{
		return 1;
	}

	// FUNCTION: ENGINE 0x105FCDF0
	void NameMetaType::WriteBinaryShort(WriteContext* context, unsigned int key)
	{
		unsigned int value = key;
		context->writer->Write(&value, 1, 4);
	}

	// FUNCTION: ENGINE 0x105FCF30
	void NameMetaType::SetNameText(void* object, const char* text)
	{
		if (flag8)
		{
			if (flag9)
			{
				static_cast<core::Name<core::CaseSensitiveKey>*>(object)->SetText(text);
			}
			else
			{
				static_cast<fight::Name32Text*>(object)->SetText(text);
			}
		}
		else
		{
			if (flag9)
			{
				static_cast<core::Name<core::CaseInsensitiveKey>*>(object)->SetText(text);
			}
			else
			{
				static_cast<core::Name<core::CaseInsensitiveKey32>*>(object)->SetText(text);
			}
		}
	}

	// FUNCTION: ENGINE 0x105FD1D0
	void NameMetaType::ReadBinary(ReadContext* context, void* object, int a, int b)
	{
		char buffer[0x80];
		int length;
		context->reader->Read(&length, 1, 4);
		context->reader->Read(buffer, length, 1);
		buffer[length] = 0;
		SetNameText(object, buffer);
	}

	// FUNCTION: ENGINE 0x105FD230
	void NameMetaType::WriteBinary(WriteContext* context, const void* object, int a)
	{
		const char* text = GetNameText(object);
		char buffer[0x80];
		if (text != 0)
		{
			core::StrNCpy(buffer, text, 0x80u);
		}
		else
		{
			core::StrNCpy(buffer, "\"\"", 0x80u);
		}
		int length = strlen(buffer);
		context->writer->Write(&length, 1, 4);
		if (length != 0)
		{
			context->writer->Write(buffer, length, 1);
		}
	}

	// FUNCTION: ENGINE 0x105FD2C0
	bool NameMetaType::ReadText(TextReadStream* reader, void* object, int a, int b)
	{
		char buffer[0x80];
		if (!reader->ReadToken(buffer, 0x80, true))
		{
			reader->Error("Expecting a quoted \"\" name at line %d", reader->GetLine());
			return false;
		}
		SetNameText(object, buffer);
		return true;
	}

	// FUNCTION: ENGINE 0x105FD330
	void NameMetaType::WriteText(TextWriter* writer, const void* object, int a)
	{
		writer->Write(GetNameText(object), true);
	}

	// FUNCTION: ENGINE 0x105FD350
	void NameMetaType::Destroy(void* object)
	{
		if (flag8)
		{
			if (flag9)
			{
				core::FreeAligned(object);
				return;
			}
			if (object != 0)
			{
				::operator delete(object);
				return;
			}
		}
		else
		{
			if (flag9)
			{
				core::FreeAligned(object);
				return;
			}
			if (object != 0)
			{
				::operator delete(object);
			}
		}
	}

	// FUNCTION: ENGINE 0x105FCE70
	void Unknown105FCE70()
	{
	}

	// FUNCTION: ENGINE 0x105FCDA0
	unsigned char NameMetaType::Unknown105FCDA0()
	{
		return *(unsigned char*)((char*)this + 0x8);
	}

	// FUNCTION: ENGINE 0x105FCDB0
	unsigned char NameMetaType::Unknown105FCDB0()
	{
		return *(unsigned char*)((char*)this + 0x9);
	}
}

namespace scaleformp3d
{
	// FUNCTION: ENGINE 0x105FCE40
	FlashFileKey::FlashFileKey(const char* text, int unknown)
	{
		low = 0;
		high = 0;
		unsigned __int64 hash = core::Hash64NoCase(text, 0);
		low = static_cast<unsigned int>(hash);
		high = static_cast<unsigned int>(hash >> 32);
	}
}

namespace core
{
	// FUNCTION: ENGINE 0x105FCED0
	void Name<CaseInsensitiveKey32>::SetText(const char* text)
	{
		hash = Hash32NoCase(text, 0);
	}
}

namespace content
{
	// FUNCTION: ENGINE 0x105FCF90
	core::Name<core::CaseSensitiveKey>& __stdcall Unknown105FCF90(core::Name<core::CaseSensitiveKey>* target, const core::Name<core::CaseSensitiveKey>& other)
	{
		return *target = other;
	}
}
