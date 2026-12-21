// engine::ChannelConnection (RTTI name, a engine::LoopbackConnection): no assert path, the file name is a guess; only what
// is listed here is reconstructed. The member and method names are guesses.

namespace engine
{
	class ChannelConnection
	{
	public:
		// What the connection is doing (only the second word is read)
		struct State
		{
			int unknown0;
			int state;
		};

		virtual void Slot0();
		virtual void Slot1(int unused);
		// 0x10902290 / 0x10902030 (not reconstructed)
		void Unknown10902290();
		void Unknown10902030();

		unsigned char unknown4[0x120];
		State* current;  // +0x124
	};

	// FUNCTION: ENGINE 0x10902560
	void ChannelConnection::Slot1(int unused)
	{
		if (current->state == 1)
		{
			Unknown10902290();
			Unknown10902030();
		}
	}
}
