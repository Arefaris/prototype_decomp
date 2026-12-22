// engine::NetSystemLinkPublish and engine::NetSystemLinkDiscovery (RTTI names; both a engine::ConsoleManager::Callback and
// an engine::NetSystemLink::Node): the publishing and the finding of games on the local network. No assert path, the file
// name is a guess. Only what is listed here is reconstructed; the method and member names are guesses.
#include "code/engine/online/consolemanagercallback.h"
#include <string.h>

namespace engine
{
	namespace NetSystemLink
	{
		// The part the net system sees (6 slots)
		class Node
		{
		public:
			virtual void NodeSlot0();
			virtual void NodeSlot1();
			// Takes the bytes (at most 0x40 of them) that go with the game
			virtual void NodeSlot2(const void* data, unsigned int size);
			virtual void* NodeSlot3();
			virtual void* NodeSlot4();
			virtual void* NodeSlot5();
		};
	}

	class NetSystemLinkPublish : public ConsoleManager::Callback, public NetSystemLink::Node
	{
	public:
		// What a connected console is told of
		struct Console
		{
			int id;
			int value;
		};
		// What is published (the record at +0x20 and +0x24 are handed out)
		struct Record
		{
			unsigned char unknown0[0x20];
			unsigned int userSize;  // +0x20
			unsigned char userData[0x40];  // +0x24
		};

		virtual void Slot0(int id, int value);
		virtual void* NodeSlot3();
		virtual void* NodeSlot4();
		virtual void* NodeSlot5();
		virtual void NodeSlot2(const void* data, unsigned int size);

		unsigned char unknown14[0x10];
		Console consoles[0x20];  // +0x24
		Record* record;  // +0x124
		unsigned char unknown128[0x24];
		int changes;  // +0x14C
		unsigned char unknown150[0x48];
		// The index of the last console
		int lastConsole;  // +0x198
	};

	class NetSystemLinkDiscovery : public ConsoleManager::Callback, public NetSystemLink::Node
	{
	public:
		virtual void* NodeSlot3();
		virtual void* NodeSlot4();
		virtual void* NodeSlot5();
		virtual void NodeSlot2(const void* data, unsigned int size);

		unsigned char unknown14[0xC];
		unsigned char unknown20[0x20];  // +0x20
		unsigned int userSize;  // +0x40
		unsigned char userData[0x40];  // +0x44
	};

	// FUNCTION: ENGINE 0x1092B700
	void* NetSystemLinkPublish::NodeSlot3()
	{
		return record;
	}

	// FUNCTION: ENGINE 0x1092B710
	void* NetSystemLinkPublish::NodeSlot4()
	{
		return record->userData;
	}

	// FUNCTION: ENGINE 0x1092B720
	void* NetSystemLinkPublish::NodeSlot5()
	{
		return reinterpret_cast<void*>(record->userSize);
	}

	// FUNCTION: ENGINE 0x1092B730
	void NetSystemLinkPublish::Slot0(int id, int value)
	{
		for (int index = 0; index <= lastConsole; index++)
		{
			if (consoles[index].id == id)
			{
				consoles[index].value = *reinterpret_cast<int*>(value);
				return;
			}
		}
	}

	// FUNCTION: ENGINE 0x1092BB80
	void NetSystemLinkPublish::NodeSlot2(const void* data, unsigned int size)
	{
		record->userSize = size < 0x40 ? size : 0x40;
		if (data != 0)
		{
			memcpy(record->userData, data, (int)size > 0x40 ? 0x40 : (int)size);
		}
		changes++;
	}

	// FUNCTION: ENGINE 0x1092C5D0
	void NetSystemLinkDiscovery::NodeSlot2(const void* data, unsigned int size)
	{
		if (data != 0)
		{
			memcpy(userData, data, (int)size <= 0x40 ? (int)size : 0x40);
		}
		userSize = size < 0x40 ? size : 0x40;
	}

	// FUNCTION: ENGINE 0x1092C100
	void* NetSystemLinkDiscovery::NodeSlot3()
	{
		return unknown20;
	}

	// FUNCTION: ENGINE 0x1092C110
	void* NetSystemLinkDiscovery::NodeSlot4()
	{
		return userData;
	}

	// FUNCTION: ENGINE 0x1092C120
	void* NetSystemLinkDiscovery::NodeSlot5()
	{
		return reinterpret_cast<void*>(userSize);
	}
}
