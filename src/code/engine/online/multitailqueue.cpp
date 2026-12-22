// engine::MultiTailQueue (RTTI name, a engine::NetMessagePusher and a engine::NetMessagePuller): a ring of messages with a
// tail of its own for every reader. No assert path, the file name is a guess. The member and method names are guesses.

namespace engine
{
	struct QueueMessage;

	// Told when the last reader of a message is done with it (name guess)
	class QueueMessageOwner
	{
	public:
		virtual void Release(QueueMessage* message);
	};

	// A message of the ring: the bits of the readers it is for and its words (names guessed)
	struct QueueMessage
	{
		unsigned int readers;
		int words[4];
		QueueMessageOwner* owner;
	};

	// One slot of the ring: the message and the readers that have not taken it yet
	struct QueueEntry
	{
		QueueMessage message;
		unsigned int pending;  // +0x18
	};

	class NetMessagePusher
	{
	public:
		// 0x10901570: 0 when the message was put in, 1 when the ring is full
		virtual int Slot0(const QueueMessage* message);
		virtual bool Slot1(int unused);
		// 0x10901650: the pending message of a reader that has index others in front of it
		virtual QueueEntry* Slot2(const unsigned int* reader, int index);
	};

	class NetMessagePuller
	{
	public:
		// 0x109015F0: the first pending message of a reader
		virtual QueueEntry* PullSlot0(const unsigned int* reader);
		// 0x109016B0: takes the first pending message of a reader and drops the ones every reader is done with
		virtual void PullSlot1(const unsigned int* reader, bool release);
	};

	class MultiTailQueue : public NetMessagePusher, public NetMessagePuller
	{
	public:
		virtual int Slot0(const QueueMessage* message);
		virtual bool Slot1(int unused);
		virtual QueueEntry* Slot2(const unsigned int* reader, int index);
		virtual QueueEntry* PullSlot0(const unsigned int* reader);
		virtual void PullSlot1(const unsigned int* reader, bool release);

		QueueEntry* entries;  // +0x8
		int size;  // +0xC
		int last;  // +0x10
		int first;  // +0x14
	};

	// FUNCTION: ENGINE 0x10901570
	int MultiTailQueue::Slot0(const QueueMessage* message)
	{
		if ((last + 1) % size == first)
		{
			return 1;
		}
		entries[last].message = *message;
		entries[last].pending |= message->readers;
		last = (last + 1) % size;
		return 0;
	}

	// FUNCTION: ENGINE 0x109015F0
	QueueEntry* MultiTailQueue::PullSlot0(const unsigned int* reader)
	{
		for (int i = first; i != last; i = (i + 1) % size)
		{
			if (entries[i].pending & *reader)
			{
				return &entries[i];
			}
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x10901650
	QueueEntry* MultiTailQueue::Slot2(const unsigned int* reader, int index)
	{
		int found = 0;
		for (int i = first; i != last; i = (i + 1) % size)
		{
			if (entries[i].pending & *reader)
			{
				if (found == index)
				{
					return &entries[i];
				}
				found++;
			}
		}
		return 0;
	}

	// Whether the ring has room for one more
	// FUNCTION: ENGINE 0x10901760
	bool MultiTailQueue::Slot1(int unused)
	{
		return (last + 1) % size != first;
	}
}
