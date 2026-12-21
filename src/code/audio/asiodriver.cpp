// The audio renderer driver of the ASIO devices (0x10AB91D0 - 0x10ABA600): the slots of the driver class that follow
// the buffers and the thread the device calls back on.
#include "code/audio/drivers.h"
#include "code/om/allocator.h"

// The kernel32 import, declared like the SDK does; the relinker's import libraries name the slot without the decoration
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
#pragma comment(linker, "/alternatename:__imp__GetCurrentThreadId@0=__imp__GetCurrentThreadId")

namespace audio
{
	// 0x11327690
	AsioRendererDriver* AsioRendererDriver::current;

	// 0x11327694: the static AsioRendererDriverModel singleton, left to the engine

	// FUNCTION: ENGINE 0x10AB91D0
	char* AsioRendererDriver::GetDriverKey()
	{
		return &unknownStatic;
	}

	// FUNCTION: ENGINE 0x10AB91E0
	const char* AsioRendererDriver::Slot1()
	{
		return &unknownStatic;
	}

	// FUNCTION: ENGINE 0x10AB9570
	const char* AsioRendererDriver::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AB9800
	void* AsioRendererDriver::operator new(size_t)
	{
		return om::Allocate(AllocationTag(), sizeof(AsioRendererDriver), __alignof(AsioRendererDriver));
	}

	// FUNCTION: ENGINE 0x10AB99A0
	AsioRendererDriverModel::AsioRendererDriverModel() :
		RendererDriverModel(om::String::Wrap("Steinberg ASIO")),
		unknown10(0)
	{
	}

	// FUNCTION: ENGINE 0x10AB9340
	bool AsioRendererDriver::Slot5()
	{
		return threadId == GetCurrentThreadId();
	}

	// FUNCTION: ENGINE 0x10AB9360
	void __cdecl AsioRendererDriver::SampleRateDidChange(double newSampleRate)
	{
		current->deviceSampleRate = newSampleRate;
	}

	// FUNCTION: ENGINE 0x10AB9380
	void AsioRendererDriver::SetLatency(unsigned int newLatency)
	{
		RendererDriver::SetLatency(bufferSize);
	}

	// FUNCTION: ENGINE 0x10AB9390
	void AsioRendererDriver::SetSampleRate(unsigned int newSampleRate)
	{
		unsigned int data = GetUserData();
		if (data != 0)
		{
			ClearUserData();
		}
		RendererDriver::SetSampleRate(newSampleRate);
		if (data != 0)
		{
			SetUserData(data);
		}
	}

	// FUNCTION: ENGINE 0x10AB93D0
	void AsioRendererDriver::SetNumberOfChannels(unsigned int newNumberOfChannels)
	{
		RendererDriver::SetNumberOfChannels(outputChannels);
	}

	// FUNCTION: ENGINE 0x10AB9B00
	void AsioRendererDriver::operator delete(void* memory)
	{
		om::Release(memory, sizeof(AsioRendererDriver), __alignof(AsioRendererDriver));
	}

	// FUNCTION: ENGINE 0x10AB9170
	void* Unknown10AB9170(unsigned int size)
	{
		return om::AllocateTracked("asio allocation", size, 4);
	}

	// FUNCTION: ENGINE 0x10AB96C0
	void __stdcall Unknown10AB96C0(void* memory, unsigned int count)
	{
		om::Release(memory, count * 4, 4);
	}

	// FUNCTION: ENGINE 0x10AB97A0
	void __stdcall Unknown10AB97A0(void* memory, unsigned int count)
	{
		om::Release(memory, count * 12, 4);
	}

	// FUNCTION: ENGINE 0x10AB9660
	void __stdcall Unknown10AB9660(void** destination, unsigned int count, void* const& value)
	{
		for (unsigned int i = 0; i < count; i++)
		{
			if (destination + i != 0)
			{
				::new (destination + i) void*(value);
			}
		}
	}

	// FUNCTION: ENGINE 0x10AB9690
	void __stdcall Unknown10AB9690(void** destination, void** source, unsigned int count)
	{
		for (unsigned int i = 0; i < count; i++)
		{
			if (destination + i != 0)
			{
				::new (destination + i) void*(source[i]);
			}
		}
	}

	// The pair a driver is handed to (the ctor and the release of its array, names guessed)
	struct Unknown10AB91A0
	{
		Unknown10AB91A0(RendererDriver* newDriver);

		RendererDriver* driver;  // 0
		unsigned int userData;  // 4
	};

	// FUNCTION: ENGINE 0x10AB91A0
	Unknown10AB91A0::Unknown10AB91A0(RendererDriver* newDriver)
	{
		driver = newDriver;
		userData = newDriver->GetUserData();
		if (userData != 0)
		{
			driver->ClearUserData();
		}
	}

	struct Unknown10AB9890
	{
		void ReleaseArray();

		void* data;  // 0
		unsigned int unknown4;
		unsigned int count;  // 8
	};

	// FUNCTION: ENGINE 0x10AB9890
	void Unknown10AB9890::ReleaseArray()
	{
		om::Release(data, count * 4, 4);
	}
	// FUNCTION: ENGINE 0x10AB93E0
	void Unknown10AB93E0()
	{
	}

	// FUNCTION: ENGINE 0x10AB9470
	void Unknown10AB9470()
	{
	}

	// FUNCTION: ENGINE 0x10AB9510
	void Unknown10AB9510()
	{
	}

	// FUNCTION: ENGINE 0x10AB97C0
	const char* Unknown10AB97C0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AB97D0
	const char* Unknown10AB97D0()
	{
		return "";
	}

}

}
