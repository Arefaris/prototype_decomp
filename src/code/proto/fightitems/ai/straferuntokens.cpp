// The strafe run tokens of the AI system (proto::StrafeRunTokens, declared in aihelpers.h; 0x10383730 - 0x10384D70; no
// assert path, the file name is a guess).
#include "code/proto/fightitems/ai/aihelpers.h"

namespace proto
{
	// FUNCTION: ENGINE 0x10383FF0
	bool StrafeRunTokens::Unknown10383FF0(engine::GameObjectHandle handle, float time)
	{
		for (int i = 0; i < 1; i++)
		{
			if (tokens[i].holder.Get() == 0 || tokens[i].holder == handle)
			{
				if (time > 0.0f)
				{
					tokens[i].holder = handle;
					tokens[i].time = time;
				}
				return true;
			}
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10384090
	bool StrafeRunTokens::Unknown10384090(engine::GameObjectHandle handle, ByteFlag requestIt)
	{
		if (requestIt.value)
		{
			return Unknown10383FF0(handle, 0.5f);
		}
		return Unknown10383FF0(handle, -1.0f);
	}

	// FUNCTION: ENGINE 0x10384BA0
	void StrafeRunTokens::Unknown10384BA0(int kind, engine::GameObject* player, engine::GameObjectHandle requester)
	{
		PlayerRequest& request = requests[Unknown10383730(player) + kind];
		request.requester = requester;
		request.age = 0.0f;
		request.active = true;
		request.position.x = math::kZeroVector.x;
		request.position.y = math::kZeroVector.y;
		request.position.z = math::kZeroVector.z;
		request.unknown18 = engine::GameObjectHandle();
	}

	// FUNCTION: ENGINE 0x10384D30
	bool StrafeRunTokens::Unknown10384D30(engine::GameObjectHandle requester, engine::GameObject* target)
	{
		return Unknown10384C30(requester, target, 4, 0.0f);
	}

	// FUNCTION: ENGINE 0x10384D50
	bool StrafeRunTokens::Unknown10384D50(engine::GameObjectHandle requester, engine::GameObject* target)
	{
		return Unknown10384C30(requester, target, 5, playerTimes[1]);
	}
}
