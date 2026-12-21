// engine::AdElement (RTTI name): an advertisement placed in the world. No assert path, the file name is a guess; only what
// is listed here is reconstructed. The member and method names are guesses.

namespace engine
{
	class AdElement
	{
	public:
		virtual void Slot0();
		virtual bool Slot1(int unused);

		unsigned char unknown4[0xA0];
		bool shown;  // +0xA4
	};

	// FUNCTION: ENGINE 0x10894A50
	bool AdElement::Slot1(int unused)
	{
		return !shown;
	}
}
