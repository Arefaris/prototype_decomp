#include "code/engine/render/viewhandle.h"
#include "code/engine/render/letterboxrenderpass.h"
#include "code/engine/display.h"
#include "code/pure3d/camera.h"

namespace engine
{
	namespace render
	{
		class RenderObject;

		// 0x10817B00 (renderglobals.cpp)
		RenderObject* GetRenderObject();
	}

	// 0x1074ED00 (another unit; name guess): sets the range the shadows are drawn to (0x111B8E44)
	void SetShadowRange(float range);

	// The renderer's table of views (0x1130D344; names guessed): the serial numbers of the views by table index
	// One view of the table: its viewport (the aspect ratio comes from the second and fourth values) and its two cameras
	struct ViewEntry
	{
		float left;  // +0
		float top;  // +4
		float right;  // +8
		float bottom;  // +0xC
		unsigned char unknown10[0x28];
		pure3d::Camera* firstCamera;  // +0x38
		pure3d::Camera* secondCamera;  // +0x3C
		unsigned char unknown40[8];
	};

	struct ViewTable
	{
		ViewEntry* entries;  // +0
		unsigned char unknown4[0x18];
		unsigned int* serials;  // +0x1C
		unsigned char unknown20[8];
		unsigned int count;  // +0x28
	};
	extern ViewTable* gViewTable;

	// FUNCTION: ENGINE 0x10826820
	float GetAspect()
	{
		return ((render::Letterbox*)render::GetRenderObject())->GetAspectRatio();
	}

	// FUNCTION: ENGINE 0x10826850
	void SetGlobalShadowRangeHack(float range)
	{
		SetShadowRange(range);
	}

	// FUNCTION: ENGINE 0x10828230
	// NONMATCHING: the compiler truncates the index with movzx and schedules the first loads differently (best 32.4 %)
#ifdef NONMATCHING
	void ViewHandle::SetCameras(pure3d::Camera* first, pure3d::Camera* second)
	{
		unsigned int raw = value;
		if (second == 0)
		{
			second = first;
		}
		unsigned int index = raw & 0xFFFF;
		if (index < gViewTable->count && *((unsigned short*)&value + 1) == gViewTable->serials[index])
		{
			ViewEntry* entry = gViewTable->entries + index;
			if (entry != 0)
			{
				entry->firstCamera->CopyFrom(first);
				entry->secondCamera->CopyFrom(second);
				float aspect = gDisplay->GetUnknown804Ratio() * (entry->right - entry->left) / (entry->bottom - entry->top);
				entry->firstCamera->SetAspect(aspect, 0);
				entry->secondCamera->SetAspect(aspect, 0);
			}
		}
	}
#endif

	// FUNCTION: ENGINE 0x10826E40
	// NONMATCHING: the engine masks the whole word and answers through eax (best 12.5 %)
#ifdef NONMATCHING
	bool ViewHandle::IsValid() const
	{
		unsigned int index = value & 0xFFFF;
		if (index < gViewTable->count && *((unsigned short*)&value + 1) == gViewTable->serials[index])
		{
			return true;
		}
		return false;
	}
#endif

	// FUNCTION: ENGINE 0x108267C0
	void Unknown108267C0()
	{
	}

	// FUNCTION: ENGINE 0x10826860
	void Unknown10826860()
	{
	}
}
