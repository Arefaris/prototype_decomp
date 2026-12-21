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
			int unknown0[2];
			int channel;  // +8
		};

		// What takes the messages of a channel
		class Handler
		{
		public:
			virtual void Slot0();
			virtual void Push(Packet* packet);
		};

		struct Channel
		{
			Handler* handler;
			unsigned char unknown4[0x18];
		};

		virtual void Slot0();
		virtual void Slot1(Packet* packet);

		unsigned char unknown4[0x1C];
		Channel* channels;  // +0x20
	};

	// FUNCTION: ENGINE 0x108FE390
	void SyncManager::Slot1(Packet* packet)
	{
		Handler* handler = channels[packet->channel].handler;
		handler->Push(packet);
	}
}
