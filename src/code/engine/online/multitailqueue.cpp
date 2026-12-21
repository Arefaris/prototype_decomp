// engine::MultiTailQueue (RTTI name, a engine::NetMessagePusher and a engine::NetMessagePuller): a ring of messages with a
// tail of its own for every reader. No assert path, the file name is a guess. The member and method names are guesses.

namespace engine
{
	class NetMessagePusher
	{
	public:
		virtual void Slot0();
		virtual bool Slot1(int unused);
	};

	class NetMessagePuller
	{
	public:
		virtual void PullSlot0();
	};

	class MultiTailQueue : public NetMessagePusher, public NetMessagePuller
	{
	public:
		virtual bool Slot1(int unused);

		int unknown8;
		int size;  // +0xC
		int last;  // +0x10
		int first;  // +0x14
	};

	// Whether the ring has room for one more
	// FUNCTION: ENGINE 0x10901760
	bool MultiTailQueue::Slot1(int unused)
	{
		return (last + 1) % size != first;
	}
}
