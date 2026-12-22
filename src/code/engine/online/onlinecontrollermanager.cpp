// engine::OnlineControllerManager (unit 0x108C8250 - 0x108C8E00; no assert path, file name guessed).
#include "code/engine/online/onlinecontrollermanager.h"
#include "code/core/time.h"
#include "code/engine/controller/controllerpacker.h"
#include "code/engine/gamelink.h"
#include "code/engine/online/onlinemanager.h"
#include "code/engine/util/packbuffer.h"

namespace engine
{
	// FUNCTION: ENGINE 0x108C81C0
	void OnlineControllerManager::TrackId(unsigned int id, unsigned int flags, bool set)
	{
		if ((flags & 2) == 0)
		{
			return;
		}
		int i;
		if (set)
		{
			for (i = 0; i < idCount; i++)
			{
				if (ids[i] == id)
				{
					return;
				}
			}
			ids[idCount] = id;
			idCount++;
		}
		else
		{
			for (i = 0; i < idCount; i++)
			{
				if (ids[i] == id)
				{
					for (; i < idCount - 1; i++)
					{
						ids[i] = ids[i + 1];
					}
					idCount--;
					return;
				}
			}
		}
	}

	// FUNCTION: ENGINE 0x108C8250
	void OnlineControllerManager::CollectActive(container::SListBase* players, float time)
	{
		inner->CollectActive(players, time);
	}

	// FUNCTION: ENGINE 0x108C8270
	void OnlineControllerManager::OnFlags(unsigned int id, unsigned int flags, bool set, int which)
	{
		callback->OnFlags(id, flags, set, 1);
		for (int i = 0; i < idCount; i++)
		{
			if (ids[i] == id)
			{
				SetFlags(id, flags, set);
				break;
			}
		}
	}

	// FUNCTION: ENGINE 0x108C82D0
	void OnlineControllerManager::SendFlags(const unsigned int* target, unsigned int id, unsigned int flags, bool set)
	{
		unsigned char buffer[32];
		util::Packer packer(buffer, sizeof(buffer));
		packer.PackPlayerId(&id);
		const unsigned char* bytes = (const unsigned char*)&flags;
		packer.buffer[packer.position++] = bytes[0];
		packer.buffer[packer.position++] = bytes[1];
		packer.buffer[packer.position++] = bytes[2];
		packer.buffer[packer.position++] = bytes[3];
		packer.PackBit(set);
		if (packer.bit > 0)
		{
			packer.position++;
			packer.bit = 0;
		}
		connection->Send(*target, 0, (const char*)buffer, packer.position, 1);
		TrackId(id, flags, set);
	}

	// FUNCTION: ENGINE 0x108C83B0
	void OnlineControllerManager::SendValue(const unsigned int* target, unsigned int id, int value)
	{
		unsigned char buffer[200];
		util::Packer packer(buffer, sizeof(buffer));
		packer.PackPlayerId(&id);
		int length = ((controller::PlayerInfo*)value)->Write((char*)buffer + packer.position, sizeof(buffer) - packer.position);
		connection->Send(*target, 2, (const char*)buffer, packer.position + length, 1);
	}

	// FUNCTION: ENGINE 0x108C8440
	void OnlineControllerManager::Release(unsigned int id, int slot)
	{
		unsigned char buffer[32];
		util::Packer packer(buffer, sizeof(buffer));
		packer.PackPlayerId(&id);
		packer.buffer[packer.position++] = (unsigned char)slot;
		unsigned int target = *GetNetSystem()->hostAddress;
		connection->Send(target, 3, (const char*)buffer, packer.position, 1);
	}

	// FUNCTION: ENGINE 0x108C8520
	void OnlineControllerManager::OnValue(unsigned int id, int value)
	{
	}

	// FUNCTION: ENGINE 0x108C8530
	void OnlineControllerManager::OnRelease(unsigned int id, int value)
	{
	}

	// FUNCTION: ENGINE 0x108C8540
	void OnlineControllerManager::Notify(int a, int b)
	{
		if (GetNetSystem()->IsHost())
		{
			NetSystem* net = GetNetSystem();
			SendSlot((const unsigned int*)&net->unknown20, a, b);
		}
	}

	// FUNCTION: ENGINE 0x108C85C0
	void OnlineControllerManager::SetFlags(unsigned int id, unsigned int flags, bool set)
	{
		SendFlags((const unsigned int*)&((NetSystem*)manager->console)->unknown20, id, flags, set);
	}

	// FUNCTION: ENGINE 0x108C8920
	void OnlineControllerManager::Collect(container::SListBase* players)
	{
		Receive(players, true);
	}

	// FUNCTION: ENGINE 0x108C89D0
	void OnlineControllerManager::SetValue(unsigned int id, int value)
	{
		SendValue((const unsigned int*)&((NetSystem*)manager->console)->unknown20, id, value);
	}
}
