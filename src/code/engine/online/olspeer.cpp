// engine::OLSPeer (RTTI name, a engine::ConsoleManager::Callback): only what is listed here is reconstructed. No assert
// path, the file name is a guess. The member and method names are guesses.
#include "code/engine/online/consolemanagercallback.h"
#include "code/engine/online/ols.h"
#include "code/engine/online/olsgame.h"

namespace engine
{
	struct OnlineManagerView;
	extern OnlineManagerView* gOnlineManager;

	// FUNCTION: ENGINE 0x108E7F60
	// Whether every entry's state is 0, 1 or 6 (name unknown)
	bool OLSUserTable::Unknown108E7F60()
	{
		for (int i = 0; i < count; ++i)
		{
			int state = *reinterpret_cast<int*>(items + i * 0x40);
			if (state != 0 && state != 1 && state != 6)
			{
				return false;
			}
		}
		return true;
	}

	// RTTI: engine::OLSPeerMessage (member names guessed): tells the online services about a request
	struct OLSPeerMessage : public OLSMessage
	{
		explicit OLSPeerMessage(short newId) : OLSMessage(2, newId)
		{
			unknownC = 0;
		}
		virtual ~OLSPeerMessage()
		{
		}

		int unknown10;
		int index;  // +0x14
	};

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

		// An answer to the request of type 4 with that id: it waits for the flags of value then
		virtual void Slot0(int id, int value);
		virtual void Slot1(int id, int value);
		virtual void Slot3(int id, int value);
		// The flags of a mask came in: the requests waiting for them are done
		virtual void Slot5(int mask);
		// Leaves the online session
		virtual void Slot9();
		virtual void Slot14(int unused);
		virtual void Slot15(int unused);
		virtual void Slot16(int unused, int other);
		virtual void Slot17(int unused);
		// 0x108E8960 (not reconstructed): the answer to the request at index
		void Unknown108E8960(int index, int value);
		// 0x108E86E0 (not reconstructed)
		void Unknown108E86E0();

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

		int state;  // +0x10
		int requestCount;  // +0x14
		int count;  // +0x18
		Request* requests;  // +0x1C
	};

	// FUNCTION: ENGINE 0x108E8A30
	void OLSPeer::Slot0(int id, int value)
	{
		for (int index = 0; index < requestCount; index++)
		{
			if (requests[index].type == 4 && requests[index].id == id)
			{
				requests[index].id = value;
				requests[index].type = 5;
				OLSPeerMessage message(2);
				message.index = index;
				OLS::Get()->SendMessage(&message);
				return;
			}
		}
	}

	// FUNCTION: ENGINE 0x108E8B40
	void OLSPeer::Slot3(int id, int value)
	{
		for (int index = 0; index < count; index++)
		{
			if ((requests[index].type == 5 || requests[index].type == 6) && requests[index].id == id)
			{
				if (index != -1)
				{
					Unknown108E8960(index, value);
				}
				return;
			}
		}
	}

	// FUNCTION: ENGINE 0x108E8AC0
	void OLSPeer::Slot5(int mask)
	{
		for (int index = 0; index < requestCount; index++)
		{
			Request& request = requests[index];
			if (request.type == 5 && (*(const int*)mask & *(const int*)request.id) == *(const int*)request.id)
			{
				request.type = 6;
				OLSPeerMessage message(3);
				message.index = index;
				OLS::Get()->SendMessage(&message);
			}
		}
	}

	// FUNCTION: ENGINE 0x108E8EA0
	void OLSPeer::Slot9()
	{
		if (state != 5 && state != 0)
		{
			state = 5;
			OLS::Get()->GetLocalUser()->Slot8();
			((OnlineManager*)gOnlineManager)->Shutdown();
			Unknown108E86E0();
			state = 0;
		}
	}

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
