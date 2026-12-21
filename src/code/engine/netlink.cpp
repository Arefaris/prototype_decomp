// The link to the other end of the game link and its packets (engine::NetLink and engine::NetPacket, declared in
// gamelink.h; 0x108D58C0 - 0x108D5D80; no assert path, the file name is a guess).
#include "code/engine/gamelink.h"
#include "code/core/criticalsection.h"
#include "code/core/strings.h"
#include <string.h>

void* operator new[](unsigned int size, int heap);
void operator delete[](void* memory);

namespace engine
{
	namespace controller
	{
		void Unknown108D5B80();
	}

	// FUNCTION: ENGINE 0x108D58C0
	void NetLink::SetReceiver(void (*newReceiver)(void*, NetPacket*, GameLinkManager*), GameLinkManager* context)
	{
		receiver = newReceiver;
		receiverContext = context;
	}

	// FUNCTION: ENGINE 0x108D5900
	void NetLink::Lock()
	{
		core::CriticalSectionEnter(section24);
	}

	// FUNCTION: ENGINE 0x108D5910
	void NetLink::Unlock()
	{
		core::CriticalSectionLeave(section24);
	}

	// FUNCTION: ENGINE 0x108D5940
	NetPacket* NetLink::GetPacket()
	{
		return packet;
	}

	// FUNCTION: ENGINE 0x108D5B90
	NetLink::NetLink(int unknown1, int newCapacity, int unknown2)
	{
		capacity = newCapacity;
		state = 0;
		unknown184 = unknown1;
		receiver = reinterpret_cast<void (*)(void*, NetPacket*, GameLinkManager*)>(controller::Unknown108D5B80);
		receiverContext = 0;
		buffer4 = new (unknown2) char[newCapacity];
		packet = reinterpret_cast<NetPacket*>(new (unknown2) char[newCapacity]);
		core::CriticalSectionInit(sectionC);
		core::CriticalSectionInit(section24);
	}

	// FUNCTION: ENGINE 0x108D5BF0
	NetLink::~NetLink()
	{
		Close();
		core::CriticalSectionDelete(section24);
		core::CriticalSectionDelete(sectionC);
		operator delete[](packet);
		operator delete[](buffer4);
	}

	// FUNCTION: ENGINE 0x108D5C30
	void NetLink::Poll()
	{
		if (state == 0)
		{
			Unknown108D5990();
		}
		if (state == 1)
		{
			Unknown108D5A30();
		}
		if (state == 2)
		{
			Unknown108D5AA0();
		}
	}

	// FUNCTION: ENGINE 0x108D5C60
	void NetPacket::Finish()
	{
	}

	// FUNCTION: ENGINE 0x108D5C80
	char* NetPacket::GetBuffer()
	{
		return reinterpret_cast<char*>(this) + 8;
	}

	// FUNCTION: ENGINE 0x108D5CB0
	unsigned int NetPacket::Write(int capacity, const char* text, int textLength)
	{
		if (text == 0)
		{
			text = "";
		}
		if (textLength < 0)
		{
			textLength = core::StrLen(text);
		}
		unsigned int size = textLength + 9;
		if (size > (unsigned int)capacity)
		{
			return 0;
		}
		char* buffer = GetBuffer();
		memcpy(buffer, text, textLength);
		buffer[textLength] = 0;
		length = textLength;
		return size;
	}

	// FUNCTION: ENGINE 0x108D5D20
	unsigned int NetPacket::Append(int capacity, const char* text, int textLength)
	{
		if (textLength < 0)
		{
			textLength = core::StrLen(text);
		}
		unsigned int size = length + textLength + 9;
		if (size > (unsigned int)capacity)
		{
			return 0;
		}
		char* buffer = GetBuffer() + length;
		memcpy(buffer, text, textLength);
		buffer[textLength] = 0;
		length += textLength;
		return size;
	}

	// FUNCTION: ENGINE 0x108D5D80
	const char* NetPacket::GetData(unsigned int* outLength)
	{
		*outLength = length;
		return GetBuffer();
	}
}
