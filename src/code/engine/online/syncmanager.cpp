// engine::SyncManager (RTTI name, a engine::NetMessagePusher): no assert path, the file name is a guess; only the handing
// on of a message to the channel it names is reconstructed. The member and method names are guesses.

namespace engine
{
	class SyncManager
	{
	public:
		// A message that names its channel
		struct Packet
		{
			unsigned int readers;
			int unknown4;
			int channel;  // +8
		};

		// What became of a packet (names guessed)
		struct Event
		{
			int unknown0;
			Packet* packet;  // +4
			unsigned char kind;  // +8
			unsigned char code;  // +9
			const unsigned char* length;  // +0xC
		};

		// What takes the messages of a channel
		class Handler
		{
		public:
			virtual int Slot0(Event* event);
			virtual void Push(Packet* packet);
		};

		struct Channel
		{
			Handler* handler;
			int unknown4;
			int bytes;  // +8
			unsigned char unknownC[0x10];
		};

		// Hands an event to the channel of its packet; a delivery the channel does not take counts as sent
		virtual int Slot0(Event* event);
		virtual void Slot1(Packet* packet);
		// 0x108FE510 (not reconstructed)
		void Unknown108FE510();

		unsigned char unknown4[0x1C];
		Channel* channels;  // +0x20
		unsigned int readers;  // +0x24
	};

	// FUNCTION: ENGINE 0x108FEA00
	int SyncManager::Slot0(Event* event)
	{
		Packet* packet = event->packet;
		Handler* handler = channels[packet->channel].handler;
		int result = handler->Slot0(event);
		if (result == 0 && event->kind == 1 && event->code == 3)
		{
			channels[packet->channel].bytes += *event->length;
			readers |= packet->readers;
			Unknown108FE510();
		}
		return result;
	}

	// FUNCTION: ENGINE 0x108FE390
	void SyncManager::Slot1(Packet* packet)
	{
		Handler* handler = channels[packet->channel].handler;
		handler->Push(packet);
	}
}
