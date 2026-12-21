// The audio library's reverb settings (0x105BCDF0; the class is another unit's, see engine/audio/audioglobalsettings.h).
#include "code/audio/effect.h"
#include "code/engine/audio/audioglobalsettings.h"

namespace engine
{
	// FUNCTION: ENGINE 0x105BCDF0
	void ReverbSettings::SetDistanceFactor(float factor)
	{
		float lowest = 1.0f;
		float highest = 1.5f;
		float value = factor + 1.0f;
		distanceFactor = audio::Clamp(value, lowest, highest);
	}

	// FUNCTION: ENGINE 0x105BC990
	const char* Unknown105BC990()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105BCC60
	void* Unknown105BCC60()
	{
		return om::Allocate(Unknown105BC990(), 0x44, 4);
	}

	struct Unknown105BD090
	{
		void* Get12(unsigned short index);

		void* data;  // 0
	};

	// FUNCTION: ENGINE 0x105BD090
	void* Unknown105BD090::Get12(unsigned short index)
	{
		return static_cast<char*>(data) + index * 12;
	}

	struct Unknown105BD100Node
	{
		Unknown105BD100Node* next;  // 0
		Unknown105BD100Node* prev;  // 4
	};

	struct Unknown105BD100
	{
		void* GetNext558(void* value);
		void Remove558(void* value);

		Unknown105BD100Node* first;  // 0
		Unknown105BD100Node* last;  // 4
	};

	// FUNCTION: ENGINE 0x105BD100
	void* Unknown105BD100::GetNext558(void* value)
	{
		Unknown105BD100Node* node = value != 0 ? reinterpret_cast<Unknown105BD100Node*>(static_cast<char*>(value) + 0x558) : 0;
		Unknown105BD100Node* next = node->next;
		if (next != 0)
		{
			return reinterpret_cast<char*>(next) - 0x558;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105BD130
	void Unknown105BD100::Remove558(void* value)
	{
		Unknown105BD100Node* node = value != 0 ? reinterpret_cast<Unknown105BD100Node*>(static_cast<char*>(value) + 0x558) : 0;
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

	// FUNCTION: ENGINE 0x105BD1A0
	bool Unknown105BD1A0(const unsigned int* first, const unsigned int* second)
	{
		return *second == *first;
	}
}
