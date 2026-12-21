// engine::OLSPeer (RTTI name, a engine::ConsoleManager::Callback): only what is listed here is reconstructed. No assert
// path, the file name is a guess. The member and method names are guesses.
#include "code/engine/online/consolemanagercallback.h"

namespace engine
{
	class OLSPeer : public ConsoleManager::Callback
	{
	public:
		// One thing that waits for an answer (0x40 bytes)
		struct Request
		{
			int type;
			unsigned char unknown4[8];
			int id;  // +0xC
			unsigned char unknown10[0x30];
		};

		virtual void Slot1(int id, int value);
		virtual void Slot14(int unused);
		virtual void Slot15(int unused);
		virtual void Slot16(int unused, int other);
		virtual void Slot17(int unused);
		// 0x108E8960 (not reconstructed): the answer to the request at index
		void Unknown108E8960(int index, int value);

		// The index of the request of type 4 with that id, -1 when there is none
		int FindRequest(int id) const
		{
			for (int index = 0; index < count; index++)
			{
				if (requests[index].type == 4 && requests[index].id == id)
				{
					return index;
				}
			}
			return -1;
		}

		unsigned char unknown10[8];
		int count;  // +0x18
		Request* requests;  // +0x1C
	};

	// FUNCTION: ENGINE 0x108E8B90
	void OLSPeer::Slot1(int id, int value)
	{
		int index = FindRequest(id);
		if (index != -1)
		{
			Unknown108E8960(index, value);
		}
	}

	// FUNCTION: ENGINE 0x108E8CC0
	void OLSPeer::Slot14(int unused)
	{
	}

	// FUNCTION: ENGINE 0x108E8CD0
	void OLSPeer::Slot15(int unused)
	{
	}

	// FUNCTION: ENGINE 0x108E8CE0
	void OLSPeer::Slot16(int unused, int other)
	{
	}

	// FUNCTION: ENGINE 0x108E8CF0
	void OLSPeer::Slot17(int unused)
	{
	}
}
