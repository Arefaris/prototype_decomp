// The audio renderer (0x105D0F40 - 0x105D2600): the reflection of audio::Renderer made of template instances of the
// om library.
#include "code/audio/renderer.h"
#include "code/audio/rendererdriver.h"
#include "code/core/criticalsection.h"
#include <string.h>
#include "code/om/classtypecache.h"
#include "code/om/metaclass.h"

namespace om
{

	// FUNCTION: ENGINE 0x105D11D0
	template MetaClass<audio::Renderer>::MetaClass(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D1200
	template const type_info* MetaClass<audio::Renderer>::GetType();
	// FUNCTION: ENGINE 0x105D1230
	template MetaClass<audio::Renderer>::~MetaClass();
	// FUNCTION: ENGINE 0x105D1240
	template void MetaClass<audio::Renderer>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D1320
	template const char* MetaClass<audio::Renderer>::AllocationTag();
	// FUNCTION: ENGINE 0x105D1960
	template int MetaClass<audio::Renderer>::Slot5();
	// FUNCTION: ENGINE 0x105D1970
	template void MetaClass<audio::Renderer>::Slot6(void*);
	// FUNCTION: ENGINE 0x105D1980
	template void* MetaClass<audio::Renderer>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D2190
	template void MetaClass<audio::Renderer>::Create(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105D1940
	template MetaClassBase* GetRegisteredClass<audio::Renderer>();

	// FUNCTION: ENGINE 0x105D1210
	int Unknown105D1210()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x105D1220
	void Unknown105D1220()
	{
	}

	// FUNCTION: ENGINE 0x105D10B0
	float Unknown105D10B0()
	{
		return 0.0f;
	}

	// FUNCTION: ENGINE 0x105D1270
	const char* Unknown105D1270()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105D1290
	const char* Unknown105D1290()
	{
		return "";
	}

}

namespace audio
{
	// FUNCTION: ENGINE 0x105D11C0
	int RendererImpl::Slot1()
	{
		return unknown68;
	}

	// The folddown of the 8 mixer bins (L, R, C, LFE, Ls, Rs, Lb, Rb) to the device channels (0x105E4CD0). The
	// engine's table at 0x10E30E58 has one operation list per FoldDownType: each op is {kind, value, a, b}:
	// 1 scales bin a by value, 2 adds bin b * value to bin a, 3 zeroes bin a. The types: Off and 7.1 have no
	// ops; Stereo (type 1) is: scale L, R by 0.5; add C, Ls, Rs, Lb, Rb * 0.5 into L/R (C to both, Ls/Lb to L,
	// Rs/Rb to R); zero C, LFE, Ls, Rs, Lb, Rb. So L = 0.5 * (L + C + Ls + Lb), R = 0.5 * (R + C + Rs + Rb).
	// The other types (2.1, Quadraphonic, 5.0, 5.1, 6.1) have their own lists in the table.
	struct FoldDownOp
	{
		int kind;
		float value;
		int a;
		int b;
	};

	// DRAFT: ENGINE 0x105E4CD0
	// NONMATCHING: the engine walks the table at 0x10E30E58 indexed by the type, the stereo list is reproduced
	// below; the remaining lists follow the same kinds (see the table dump in docs/re/audio_mix.md).
#ifdef NONMATCHING
	void ApplyFoldDown(FoldDownType type, float** bins, unsigned int frames)
	{
		if (type != FoldDownType2)
		{
			// Other devices: their operation lists (identical kinds) are applied in the same way; for our stereo
			// output Mixer only the Stereo list is needed.
			return;
		}
		static const FoldDownOp stereoOps[] = {
			{1, 0.5f, 0, 0}, {1, 0.5f, 1, 0},
			{2, 0.5f, 0, 2}, {2, 0.5f, 1, 2},
			{2, 0.5f, 0, 4}, {2, 0.5f, 1, 5},
			{2, 0.5f, 0, 6}, {2, 0.5f, 1, 7},
			{3, 0.0f, 3, 0}, {3, 0.0f, 2, 0}, {3, 0.0f, 5, 0},
			{3, 0.0f, 4, 0}, {3, 0.0f, 7, 0}, {3, 0.0f, 6, 0},
		};
		for (unsigned int opIndex = 0; opIndex < sizeof(stereoOps) / sizeof(stereoOps[0]); ++opIndex)
		{
			const FoldDownOp& op = stereoOps[opIndex];
			float* target = bins[op.a];
			if (op.kind == 1)
			{
				for (unsigned int i = 0; i < frames; ++i)
					target[i] *= op.value;
			}
			else if (op.kind == 2)
			{
				const float* source = bins[op.b];
				for (unsigned int i = 0; i < frames; ++i)
					target[i] += source[i] * op.value;
			}
			else if (op.kind == 3)
			{
				for (unsigned int i = 0; i < frames; ++i)
					target[i] = 0.0f;
			}
		}
	}
#endif

	// Pointer tests of the driver list (names guessed from their uses)
	// FUNCTION: ENGINE 0x105D12A0
	bool IsNotNull(const void* pointer)
	{
		return pointer != 0;
	}

	// FUNCTION: ENGINE 0x105D12B0
	bool IsNull(const void* pointer)
	{
		return pointer == 0;
	}

	// The harness the renderer hands its drivers: the address 4 bytes into the implementation (0 without one)
	inline unsigned int HarnessOf(RendererImpl* impl)
	{
		return impl != 0 ? reinterpret_cast<unsigned int>(reinterpret_cast<char*>(impl) + 4) : 0;
	}

	// FUNCTION: ENGINE 0x105D1420
	void Renderer::SetDriver(RendererDriver* driver)
	{
		if (!IsNotNull(driver))
		{
			return;
		}
		RendererImpl* impl = *reinterpret_cast<RendererImpl**>(this);
		if (driver == impl->driver)
		{
			return;
		}
		impl->driver->ClearUserData();
		impl = *reinterpret_cast<RendererImpl**>(this);
		impl->driver = driver;
		if (driver != 0)
		{
			driver->SetUserData(HarnessOf(*reinterpret_cast<RendererImpl**>(this)));
		}
	}

	// The driver's tree node sits at +0x6C of the driver (the list runs over the nodes)
	// FUNCTION: ENGINE 0x105D1D10
	RendererDriver* Renderer::GetFirstDriver()
	{
		RendererImpl* impl = *reinterpret_cast<RendererImpl**>(this);
		om::TreeNode* node = impl->drivers.First();
		if (node != 0)
		{
			return reinterpret_cast<RendererDriver*>(reinterpret_cast<char*>(node) - 0x6C);
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105D1D30
	RendererDriver* Renderer::GetNextDriver(RendererDriver* driver)
	{
		RendererImpl* impl = *reinterpret_cast<RendererImpl**>(this);
		om::TreeHead* drivers = &impl->drivers;
		om::TreeNode* node = driver != 0 ? reinterpret_cast<om::TreeNode*>(reinterpret_cast<char*>(driver) + 0x6C) : 0;
		node = drivers->Next(node);
		if (node != 0)
		{
			return reinterpret_cast<RendererDriver*>(reinterpret_cast<char*>(node) - 0x6C);
		}
		return 0;
	}

// FUNCTION: ENGINE 0x105D10E0
audio::RendererDriver* Renderer::GetDriver()
{
	return *reinterpret_cast<RendererDriver**>(
		reinterpret_cast<char*>(*reinterpret_cast<void**>(this)) + 0x4c);
}

	// FUNCTION: ENGINE 0x105D1080
	void Renderer::Unknown105D1080()
	{
		*(int*)((char*)*reinterpret_cast<RendererImpl**>(this) + 0x48) -= 1;
		core::CriticalSectionLeave((char*)*reinterpret_cast<RendererImpl**>(this) + 0x30);
	}

	// FUNCTION: ENGINE 0x105D10C0
	void Renderer::Unknown105D10C0(float value)
	{
		RendererImpl* impl = *reinterpret_cast<RendererImpl**>(this);
		*(float*)((char*)impl + 0x2C) = value;
	}

	// FUNCTION: ENGINE 0x105D1330
	void* __stdcall Unknown105D1330(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) + 0x6C;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105D1350
	void* __stdcall Unknown105D1350(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) - 0x6C;
		}
		return 0;
	}

	struct Unknown105D1390Node
	{
		char unknown0[0x48];
		om::String text;  // 0x48
	};

	// FUNCTION: ENGINE 0x105D1390
	int Unknown105D1390(const om::String* key, const Unknown105D1390Node* node)
	{
		return strcmp(key->GetText(), node->text.GetText());
	}

	// FUNCTION: ENGINE 0x105D1270
	const char* Unknown105D1270()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105D13E0
	void* Unknown105D13E0()
	{
		return om::Allocate(Unknown105D1270(), 4, 4);
	}

	// FUNCTION: ENGINE 0x105D1290
	const char* Unknown105D1290()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105D1400
	void* Unknown105D1400()
	{
		return om::Allocate(Unknown105D1290(), 0x6C, 4);
	}

	struct Unknown105D19D0 : om::TreeHead
	{
		void* FirstObject();
		void EraseValue(RendererDriver* driver);
	};

	// FUNCTION: ENGINE 0x105D19D0
	void* Unknown105D19D0::FirstObject()
	{
		om::TreeNode* node = First();
		if (node != 0)
		{
			return static_cast<char*>(static_cast<void*>(node)) - 0x6C;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105D1B20
	void Unknown105D19D0::EraseValue(RendererDriver* driver)
	{
		Erase(driver != 0 ? reinterpret_cast<om::TreeNode*>(reinterpret_cast<char*>(driver) + 0x6C) : 0);
		if (driver != 0)
		{
			delete driver;
		}
	}

}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x105D19A0
