// The audio library's mixer (RTTI: audio::Mix and audio::MixStrip, om entities whose reflection is in mix.cpp). Only
// the reflected accessors are declared.
#ifndef AUDIO_MIX_H
#define AUDIO_MIX_H

#include "code/om/delegate.h"
#include "code/om/entity.h"
#include "code/om/name.h"

namespace audio
{
	class Mix;

	// A strip of the mixer (RTTI: audio::MixStrip, a class without virtual functions, 0x40 bytes). The members are named
	// after the properties the reflection registers them under.
	class MixStrip
	{
	public:
		// 0x105CEE70 (not reconstructed)
		~MixStrip();

		// 0x105CFCC0 (moves the strip within the mixer's tree)
		void SetName(const om::Name<om::CaseSensitive64BitKey>& newName);
		// 0x105C25C0
		const om::Name<om::CaseSensitive64BitKey>& GetName() const;
		// 0x105C25D0 / 0x105CC070
		float GetVolume() const;
		void SetVolume(float newVolume);
		// 0x105C25E0 / 0x105CC080
		float GetPitch() const;
		void SetPitch(float newPitch);
		// 0x105C25F0 / 0x105CE090
		bool GetMuted() const;
		void SetMuted(bool newMuted);
		// 0x105CC090 / 0x105CE070
		bool GetSolo() const;
		void SetSolo(bool newSolo);
		// 0x105CCBD0 / 0x105CCC00: walk the mix's strips and recompute their state after the solo flag was set /
		// cleared (name guess)
		void Unknown105CCBD0();
		void Unknown105CCC00();
		// 0x105CCC30 / 0x105CCC60: the same walk after the strip was muted / unmuted (name guess)
		void Unknown105CCC30();
		void Unknown105CCC60();
		// 0x105CC2A0 / 0x105CC2B0: the strips the walk goes through, one after another (name guess)
		MixStrip* Unknown105CC2A0();
		MixStrip* Unknown105CC2B0(MixStrip* strip);
		// 0x105C2600 / 0x105CC0A0
		float GetReverb1() const;
		void SetReverb1(float newReverb1);
		// 0x105C2610 / 0x105CC0B0
		float GetSub() const;
		void SetSub(float newSub);
		// 0x105C2620 / 0x105CC0C0
		bool GetPause() const;
		void SetPause(bool newPause);

		om::GarbageList children;  // 0: the list the strip's destructor deletes
		Mix* mix;  // 8
		int unknownC;
		om::ClassName name;  // 0x10
		float volume;  // 0x18
		float pitch;  // 0x1C
		float reverb1;  // 0x20
		float sub;  // 0x24
		bool muted;  // 0x28
		bool solo;
		bool pause;
		char unknown2B;
		om::TreeNode node;  // 0x2C: the entry in the mixer's tree of strips by name
		int unknown3C;
	};

	// An entity of the mixer: a set of strips (0x48 bytes)
	class Mix : public om::Entity
	{
	public:
		// 0x105CCB70
		explicit Mix(const om::ClassName& newName);
		// Slot 0 (0x105D0C90 is the body, the deleting destructor 0x105D0F40)
		virtual ~Mix();
		// Slots 3 to 7 and 9 (0x105D0CB0, 0x105CEF50, 0x105CF7F0, 0x105D0E50, 0x105CF060, 0x105CDFF0)
		virtual bool Slot3(void* argument);
		virtual void Slot4(void* argument);
		virtual bool Slot5(void* argument);
		// 0x105CF7C0: walks the tree at +0x30 (meaning unknown)
		void Unknown105CF7C0();
		// 0x105C2850 to 0x105C2880: what the walks of a strip do to each mix (name guess)
		void Unknown105C2850();
		void Unknown105C2860();
		void Unknown105C2870();
		void Unknown105C2880();
		virtual bool Slot6(void* argument);
		virtual bool Slot7(void* argument);
		virtual om::EntityTypeBase* GetEntityType();
		OM_ENTITY_ALLOCATION(Mix);

		// 0x105CC0D0 / 0x105CC0E0 and 0x105CC0F0 / 0x105CC100 (the times are milliseconds)
		// 0x105CE040 / 0x105CEE60 / 0x105CF7B0: takes a strip out of the tree of strips by name, the strip of a name, and
		// enters a strip (names guessed)
		void RemoveStripFromTree(MixStrip* strip);
		MixStrip* FindStrip(const om::ClassName* name);
		bool InsertStrip(MixStrip* strip);

		unsigned int GetFadeInTime() const;
		void SetFadeInTime(unsigned int newFadeInTime);
		unsigned int GetFadeOutTime() const;
		void SetFadeOutTime(unsigned int newFadeOutTime);

		om::GarbageList strips;  // 0x20: the list of the strips
		unsigned int fadeInTime;  // 0x28
		unsigned int fadeOutTime;  // 0x2C
		om::TreeHead stripsByName;  // 0x30

	public:
		int Unknown105CC120();
	};
}

#endif
