// The audio library's mixer strips and the mixer's own properties (0x105C25C0 - 0x105CCBB0): the accessors the
// reflection of audio::Mix and audio::MixStrip registers, and the mixer's constructor.
#include "code/audio/mix.h"
#include "code/om/textvalue.h"

namespace audio
{
	// FUNCTION: ENGINE 0x105C25C0
	const om::ClassName& MixStrip::GetName() const
	{
		return name;
	}

	// FUNCTION: ENGINE 0x105C25D0
	float MixStrip::GetVolume() const
	{
		return volume;
	}

	// FUNCTION: ENGINE 0x105CC070
	void MixStrip::SetVolume(float newVolume)
	{
		volume = newVolume;
	}

	// FUNCTION: ENGINE 0x105C25E0
	float MixStrip::GetPitch() const
	{
		return pitch;
	}

	// FUNCTION: ENGINE 0x105CC080
	void MixStrip::SetPitch(float newPitch)
	{
		pitch = newPitch;
	}

	// FUNCTION: ENGINE 0x105C25F0
	bool MixStrip::GetMuted() const
	{
		return muted;
	}

	// FUNCTION: ENGINE 0x105CC090
	bool MixStrip::GetSolo() const
	{
		return solo;
	}

	// FUNCTION: ENGINE 0x105C2600
	float MixStrip::GetReverb1() const
	{
		return reverb1;
	}

	// FUNCTION: ENGINE 0x105CC0A0
	void MixStrip::SetReverb1(float newReverb1)
	{
		reverb1 = newReverb1;
	}

	// FUNCTION: ENGINE 0x105C2610
	float MixStrip::GetSub() const
	{
		return sub;
	}

	// FUNCTION: ENGINE 0x105CC0B0
	void MixStrip::SetSub(float newSub)
	{
		sub = newSub;
	}

	// FUNCTION: ENGINE 0x105C2620
	bool MixStrip::GetPause() const
	{
		return pause;
	}

	// FUNCTION: ENGINE 0x105CC0C0
	void MixStrip::SetPause(bool newPause)
	{
		pause = newPause;
	}

	// FUNCTION: ENGINE 0x105CC0D0
	unsigned int Mix::GetFadeInTime() const
	{
		return fadeInTime;
	}

	// FUNCTION: ENGINE 0x105CC0E0
	void Mix::SetFadeInTime(unsigned int newFadeInTime)
	{
		fadeInTime = newFadeInTime;
	}

	// FUNCTION: ENGINE 0x105CC0F0
	unsigned int Mix::GetFadeOutTime() const
	{
		return fadeOutTime;
	}

	// FUNCTION: ENGINE 0x105CC100
	void Mix::SetFadeOutTime(unsigned int newFadeOutTime)
	{
		fadeOutTime = newFadeOutTime;
	}

	// FUNCTION: ENGINE 0x105CCB70
	Mix::Mix(const om::ClassName& newName) :
		Entity(newName),
		fadeInTime(1000),
		fadeOutTime(1000)
	{
	}

	// FUNCTION: ENGINE 0x105CDFF0
	om::EntityTypeBase* Mix::GetEntityType()
	{
		return om::FindEntityType(typeid(Mix));
	}

	// FUNCTION: ENGINE 0x105CF7F0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	bool Mix::Slot5(void* argument)
	{
		Unknown105CF7C0();
		return Slot6(argument);
	}
#endif

	// FUNCTION: ENGINE 0x105D0C90
	Mix::~Mix()
	{
	Unknown105CF7C0();
}

	// FUNCTION: ENGINE 0x105C25A0
	void Unknown105C25A0()
	{
	}

	// FUNCTION: ENGINE 0x105C25B0
	void Unknown105C25B0()
	{
	}

	// FUNCTION: ENGINE 0x105C28B0
	const char* Unknown105C28B0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105C2900
	const char* Unknown105C2900()
	{
		return "";
	}


	// FUNCTION: ENGINE 0x105D0FF0
	void Unknown105D0FF0()
	{
	}

	// FUNCTION: ENGINE 0x105D0FC0
	void Unknown105D0FC0(void* memory)
	{
		om::Release(memory, 4, 4);
	}

	struct Unknown105D1010 : om::TextValue
	{
		~Unknown105D1010();
	};

	// FUNCTION: ENGINE 0x105D1010
	Unknown105D1010::~Unknown105D1010()
	{
		DeleteChildren();
	}

	// FUNCTION: ENGINE 0x105C2630
	void Unknown105C2630(void* memory)
	{
		om::Release(memory, 0x24, 4);
	}

	// FUNCTION: ENGINE 0x105C2650
	void Unknown105C2650(void* memory)
	{
		om::Release(memory, 0x48, 8);
	}

	struct Unknown105C27D0
	{
		void SetValue(float newValue);
		void SetValueSecond(float newValue);

		char unknown0[0x18];
		unsigned int flag;  // 0x18
		float value;  // 0x1C
	};

	// FUNCTION: ENGINE 0x105C27D0
	void Unknown105C27D0::SetValue(float newValue)
	{
		value = newValue;
		flag = 0;
	}

	// FUNCTION: ENGINE 0x105C27F0
	void Unknown105C27D0::SetValueSecond(float newValue)
	{
		value = newValue;
		flag = 1;
	}

	struct Unknown105C28C0
	{
		Unknown105C28C0();

		unsigned int unknown0;
		unsigned int unknown4;
	};

	// FUNCTION: ENGINE 0x105C28C0
	Unknown105C28C0::Unknown105C28C0()
	{
		unknown0 = 0;
		unknown4 = 0;
	}

	struct Unknown105C28E0
	{
		Unknown105C28E0();

		unsigned int unknown0;
		unsigned int unknown4;
	};

	// FUNCTION: ENGINE 0x105C28E0
	Unknown105C28E0::Unknown105C28E0()
	{
		unknown0 = 0;
		unknown4 = 0;
	}

	// FUNCTION: ENGINE 0x105C2930
	void* __stdcall Unknown105C2930(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) + 0x2C;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C2950
	void* __stdcall Unknown105C2950(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) - 0x2C;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C29B0
	void* __stdcall Unknown105C29B0(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) + 0x38;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C29D0
	void* __stdcall Unknown105C29D0(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) + 0x28;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C29F0
	void* __stdcall Unknown105C29F0(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) - 0x28;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C2A10
	void* Unknown105C2A10()
	{
		return om::Allocate(Unknown105C28B0(), 0x24, 4);
	}

	// FUNCTION: ENGINE 0x105C2A30
	void* Unknown105C2A30()
	{
		return om::Allocate(Unknown105C2900(), 0x48, 8);
	}

	extern void* gUnknown11276814;  // 0x11276814

	struct Unknown105C2A80
	{
		Unknown105C2A80();

		om::TreeHead firstTree;  // 0
		om::TreeHead secondTree;  // 0x14
		char unknown28[8];
		unsigned int unknown30;  // 0x30
		unsigned int unknown34;  // 0x34
	};

	// FUNCTION: ENGINE 0x105C2A80
	Unknown105C2A80::Unknown105C2A80()
	{
		gUnknown11276814 = this;
		unknown30 = 0;
		unknown34 = 0;
	}

	struct Unknown105C2AD0 : om::TreeHead
	{
		void* First2C();
		void* First38();
		void* First28();
	};

	// FUNCTION: ENGINE 0x105C2AD0
	void* Unknown105C2AD0::First2C()
	{
		om::TreeNode* node = First();
		if (node != 0)
		{
			return static_cast<char*>(static_cast<void*>(node)) - 0x2C;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C2C70
	void* Unknown105C2AD0::First38()
	{
		om::TreeNode* node = First();
		if (node != 0)
		{
			return static_cast<char*>(static_cast<void*>(node)) - 0x38;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C2CD0
	void* Unknown105C2AD0::First28()
	{
		om::TreeNode* node = First();
		if (node != 0)
		{
			return static_cast<char*>(static_cast<void*>(node)) - 0x28;
		}
		return 0;
	}

	struct Unknown105C2B10Node
	{
		Unknown105C2B10Node* next;  // 0
		Unknown105C2B10Node* prev;  // 4
	};

	struct Unknown105C2B10
	{
		void AppendC(void* value);
		void AppendCSecond(void* value);
		void Append14(void* value);
		void* Get14(void* value);
		void RemoveC(void* value);

		Unknown105C2B10Node* first;  // 0
		Unknown105C2B10Node* last;  // 4
	};

	// FUNCTION: ENGINE 0x105C2B10
	void Unknown105C2B10::AppendC(void* value)
	{
		Unknown105C2B10Node* node = value != 0 ? reinterpret_cast<Unknown105C2B10Node*>(static_cast<char*>(value) + 0xC) : 0;
		if (first == 0)
		{
			first = node;
			node->prev = 0;
			last = node;
			node->next = 0;
		}
		else
		{
			last->next = node;
			node->prev = last;
			last = node;
			node->next = 0;
		}
	}

	// FUNCTION: ENGINE 0x105C2F50
	void Unknown105C2B10::AppendCSecond(void* value)
	{
		Unknown105C2B10Node* node = value != 0 ? reinterpret_cast<Unknown105C2B10Node*>(static_cast<char*>(value) + 0xC) : 0;
		if (first == 0)
		{
			first = node;
			node->prev = 0;
			last = node;
			node->next = 0;
		}
		else
		{
			last->next = node;
			node->prev = last;
			last = node;
			node->next = 0;
		}
	}

	// FUNCTION: ENGINE 0x105C2B60
	void Unknown105C2B10::RemoveC(void* value)
	{
		Unknown105C2B10Node* node = value != 0 ? reinterpret_cast<Unknown105C2B10Node*>(static_cast<char*>(value) + 0xC) : 0;
		if (node->prev == 0)
		{
			first = node->next;
		}
		else
		{
			node->prev->next = node->next;
		}
		if (!(node->next != 0))
	{
			last = node->prev;
		}
	else
	{
			node->next->prev = node->prev;
		}
	}

	// FUNCTION: ENGINE 0x105C2BA0
	void Unknown105C2B10::Append14(void* value)
	{
		Unknown105C2B10Node* node = value != 0 ? reinterpret_cast<Unknown105C2B10Node*>(static_cast<char*>(value) + 0x14) : 0;
		if (first == 0)
		{
			first = node;
			node->prev = 0;
			last = node;
			node->next = 0;
		}
		else
		{
			last->next = node;
			node->prev = last;
			last = node;
			node->next = 0;
		}
	}

	// FUNCTION: ENGINE 0x105C2BF0
	void* Unknown105C2B10::Get14(void* value)
	{
		Unknown105C2B10Node* node = value != 0 ? reinterpret_cast<Unknown105C2B10Node*>(static_cast<char*>(value) + 0x14) : 0;
		Unknown105C2B10Node* next = node->next;
		if (next != 0)
		{
			return reinterpret_cast<char*>(next) - 0x14;
		}
		return 0;
	}

	struct Unknown105C2F00
	{
		void* FirstObject();
		void* NextObject(void* value);

		char unknown0[0x30];
		om::TreeHead tree;  // 0x30
	};

	// FUNCTION: ENGINE 0x105C2F00
	void* Unknown105C2F00::FirstObject()
	{
		om::TreeNode* node = tree.First();
		if (node != 0)
		{
			return static_cast<char*>(static_cast<void*>(node)) - 0x2C;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C2F20
	void* Unknown105C2F00::NextObject(void* value)
	{
		om::TreeNode* node = value != 0 ? reinterpret_cast<om::TreeNode*>(static_cast<char*>(value) + 0x2C) : 0;
		om::TreeNode* next = tree.Next(node);
		if (next != 0)
		{
			return static_cast<char*>(static_cast<void*>(next)) - 0x2C;
		}
		return 0;
	}
	// FUNCTION: ENGINE 0x105CC120
	int Mix::Unknown105CC120()
	{
		return *(int*)((char*)this + 0x8);
	}

}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x105CCBB0
// FUNCTION: ENGINE 0x105D0F40
