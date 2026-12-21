// engine::MotionTrailState (RTTI name, a pure3d::PrimitiveState): the state a motion trail's primitive holds. No assert
// path, the file name is a guess; only what is listed here is reconstructed. The member and method names are guesses.

namespace engine
{
	class MotionTrailState
	{
	public:
		virtual void Slot0();
		virtual void Slot1();
		virtual void Slot2();
		virtual void Slot3();
		virtual void Slot4();
		virtual void Slot5();
		virtual int Slot6();

		unsigned char unknown4[0x58];
		float age;  // +0x5C
		float fadeIn;  // +0x60
		float hold;  // +0x64
		float fadeOut;  // +0x68
	};

	// Whether the trail has lived through its three phases
	// FUNCTION: ENGINE 0x108BD650
	int MotionTrailState::Slot6()
	{
		if (age > fadeOut + hold + fadeIn)
		{
			return 1;
		}
		return 0;
	}
}
