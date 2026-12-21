// The values of the checkpoint stream (proto::CheckpointStream, declared in fightvariablesbehaviour.h; no assert path,
// the file name is a guess).
#include "code/proto/behaviours/fightvariablesbehaviour.h"

namespace proto
{
	// FUNCTION: ENGINE 0x1047D880
	void CheckpointStream::WriteBool(bool* value)
	{
		Write(value, 1);
	}

	// FUNCTION: ENGINE 0x1047D8A0
	void CheckpointStream::ReadBool(bool* value)
	{
		Read(value, 1);
	}

	// FUNCTION: ENGINE 0x1047D8C0
	void CheckpointStream::WriteInt(int* value)
	{
		Write(value, 4);
	}

	// FUNCTION: ENGINE 0x1047D8E0
	void CheckpointStream::ReadInt(int* value)
	{
		Read(value, 4);
	}
}
