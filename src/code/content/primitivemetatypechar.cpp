// content::PrimitiveMetaType<char>: the copy of the slots the link keeps in the unit of the first reflected class that
// uses the type (the AI tree behaviour, 0x103C7C60 - 0x103C8300; the file name is guessed). The slots are written once
// for every number type (primitivemetatypeimpl.h).
#include "code/content/primitivemetatypeimpl.h"

namespace content
{
	template class PrimitiveMetaType<char>;
	template class PrimitiveMetaTypeImpl<char>;

	// FUNCTION: ENGINE 0x103C7FE0
	bool Unknown103C7FE0()
	{
		return false;
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x103C7C60
// FUNCTION: ENGINE 0x103C7CC0
// FUNCTION: ENGINE 0x103C7D00
// FUNCTION: ENGINE 0x103C7DA0
// FUNCTION: ENGINE 0x103C7DD0
// FUNCTION: ENGINE 0x103C7F10
// FUNCTION: ENGINE 0x103C7F20
// FUNCTION: ENGINE 0x103C7F30
// FUNCTION: ENGINE 0x103C7F50
// FUNCTION: ENGINE 0x103C7F80
// FUNCTION: ENGINE 0x103C7F90
// FUNCTION: ENGINE 0x103C7FB0
// FUNCTION: ENGINE 0x103C8280

namespace content
{
	struct Unknown103C7C80
	{
		void ReadValue(void* value);

		BinaryReader* reader;  // 0
	};

	// FUNCTION: ENGINE 0x103C7C80
	void Unknown103C7C80::ReadValue(void* value)
	{
		reader->Read(value, 1, 1);
	}

	struct Unknown103C7CA0
	{
		void WriteValue(const void* value);

		BinaryWriter* writer;  // 0
	};

	// FUNCTION: ENGINE 0x103C7CA0
	void Unknown103C7CA0::WriteValue(const void* value)
	{
		writer->Write(value, 1, 1);
	}
}
