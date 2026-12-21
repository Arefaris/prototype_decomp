// The audio renderer driver of the kernel streaming devices (0x10ABA720 - 0x10ABCF20): the slots of the driver class
// that set a value with the device closed.
#include "code/audio/drivers.h"
#include "code/om/allocator.h"

namespace audio
{
	// 0x113276B0: the static WdmKsRendererDriverModel singleton, left to the engine

	// FUNCTION: ENGINE 0x10ABA690
	char* WdmKsRendererDriver::GetDriverKey()
	{
		return &unknownStatic;
	}

	// FUNCTION: ENGINE 0x10ABA730
	const char* WdmKsRendererDriver::Slot1()
	{
		return &unknownStatic;
	}

	// FUNCTION: ENGINE 0x10ABA740
	bool WdmKsRendererDriver::Slot5()
	{
		return thread.IsCurrentThread();
	}

	// FUNCTION: ENGINE 0x10ABB8E0
	om::MetaTypeBase* WdmKsRendererDriver::GetMetaType()
	{
		om::MetaTypeBase*& cache = om::MetaTypeCache<WdmKsRendererDriver>::type;
		if (cache == 0)
		{
			cache = om::FindMetaType(typeid(WdmKsRendererDriver));
		}
		return cache;
	}

	// FUNCTION: ENGINE 0x10ABA750
	void WdmKsRendererDriver::SetLatency(unsigned int newLatency)
	{
		RendererDriver::SetLatency(newLatency);
	}

	// FUNCTION: ENGINE 0x10ABA760
	void WdmKsRendererDriver::SetSampleRate(unsigned int newSampleRate)
	{
		if (newSampleRate != RendererDriver::GetSampleRate())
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
	}

	// FUNCTION: ENGINE 0x10ABA7B0
	void WdmKsRendererDriver::SetNumberOfChannels(unsigned int newNumberOfChannels)
	{
		if (newNumberOfChannels != RendererDriver::GetNumberOfChannels())
		{
			unsigned int data = GetUserData();
			if (data != 0)
			{
				ClearUserData();
			}
			RendererDriver::SetNumberOfChannels(newNumberOfChannels);
			if (data != 0)
			{
				SetUserData(data);
			}
		}
	}

	// FUNCTION: ENGINE 0x10ABA800
	void WdmKsRendererDriver::SetWaveFormat(WAVEFORMAT newWaveFormat)
	{
		unsigned int data = GetUserData();
		if (data != 0)
		{
			ClearUserData();
		}
		waveFormat = newWaveFormat;
		if (data != 0)
		{
			SetUserData(data);
		}
	}

	// FUNCTION: ENGINE 0x10ABA840
	WAVEFORMAT WdmKsRendererDriver::GetWaveFormat() const
	{
		return waveFormat;
	}

	// FUNCTION: ENGINE 0x10ABA6A0
	int WdmKsRendererDriver::Unknown10ABA6A0()
	{
		return *(int*)((char*)this + 0x20);
	}

	// FUNCTION: ENGINE 0x10ABA650
	WdmKsRendererDriverModel::WdmKsRendererDriverModel() :
		RendererDriverModel(om::String::Wrap("Windows Driver Model (WDM) Direct Kernel Streaming"))
	{
	}

	// FUNCTION: ENGINE 0x10ABA850
	WdmKsRendererDriver::Thread::Thread(WdmKsRendererDriver* newDriver) :
		om::Thread("audio::WdmKsDriverThread", &om::ThreadSettings(-1), om::gThreadEntryCallback),
		driver(newDriver)
	{
	}

	struct Unknown10ABA630
	{
		om::String& CopyTo(om::String& destination);

		char unknown0[0x14];
		om::String name;  // 0x14
	};

	// FUNCTION: ENGINE 0x10ABA630
	om::String& Unknown10ABA630::CopyTo(om::String& destination)
	{
		destination.om::String::String(name);
		return destination;
	}

	struct Unknown10ABB850
	{
		void* GetField();

		char unknown0[0x2C];
		void* field;  // 0x2C
	};

	// FUNCTION: ENGINE 0x10ABB850
	void* Unknown10ABB850::GetField()
	{
		if (field != 0)
		{
			return static_cast<char*>(field) - 0x164;
		}
		return 0;
	}

	struct Unknown10AB9E60Target
	{
		void Shutdown();
	};

	// FUNCTION: ENGINE 0x10AB9E60
	void Unknown10AB9E60(void** value)
	{
		void* held = *value;
		if (held != 0)
		{
			static_cast<Unknown10AB9E60Target*>(held)->Shutdown();
			om::ReleaseTracked(held);
		}
		*value = 0;
	}
}
