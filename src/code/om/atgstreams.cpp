// The streams that stand on another object (0x10B6A130 - 0x10B6A5F0).
#include "code/om/atgstreams.h"
#include "code/mgraph/pins.h"

namespace om
{
	const char* AtgCoreFileStream::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10B6A130
	bool AtgCoreFileStream::Write(const void* data, unsigned int size)
	{
		file->Write(data, 1, 1);
		file->WaitSignal();
		return file->GetError() == 0;
	}

	// FUNCTION: ENGINE 0x10B6A170
	bool AtgCoreFileStream::Read(void* data, unsigned int size)
	{
		unsigned int position;
		file->GetPosition(&position);
		file->WaitSignal();
		if (position + size <= file->GetCurrentSize())
		{
			file->Read(data, size, 1);
			file->WaitSignal();
			return file->GetError() == 0;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10B6A1E0
	bool AtgCoreFileStream::GetSize(unsigned int* size)
	{
		*size = file->GetCurrentSize();
		return true;
	}

	// FUNCTION: ENGINE 0x10B6A200
	bool AtgCoreFileStream::GetPosition(unsigned int* position)
	{
		unsigned int current;
		file->GetPosition(&current);
		file->WaitSignal();
		*position = current;
		return file->GetError() == 0;
	}

	// FUNCTION: ENGINE 0x10B6A240
	bool AtgCoreFileStream::Seek(unsigned int position)
	{
		file->SetPosition(position);
		file->WaitSignal();
		return file->GetError() == 0;
	}

	// FUNCTION: ENGINE 0x10B6A2D0
	String AtgCoreFileStream::GetName()
	{
		const char* text = file->GetName();
		String name(text, 1);
		return String(name);
	}

	// FUNCTION: ENGINE 0x10B6A280
	AtgCoreFileStream::~AtgCoreFileStream()
	{
		if (file != 0)
		{
			file->Release();
		}
	}

	// FUNCTION: ENGINE 0x10B6A310
	ErrorLoggingStream::ErrorLoggingStream(Stream* newTarget, Stream** newLog) :
		target(newTarget),
		log(newLog)
	{
	}

	// FUNCTION: ENGINE 0x10B6A3C0
	bool ErrorLoggingStream::Write(const void* data, unsigned int size)
	{
		if (!target->Write(data, size))
		{
			StreamPrintf(*log, "", size, target->GetName().GetText());
			return false;
		}
		return true;
	}

	// FUNCTION: ENGINE 0x10B6A430
	bool ErrorLoggingStream::Read(void* data, unsigned int size)
	{
		if (!target->Read(data, size))
		{
			StreamPrintf(*log, "", size, target->GetName().GetText());
			return false;
		}
		return true;
	}

	// FUNCTION: ENGINE 0x10B6A4A0
	bool ErrorLoggingStream::GetSize(unsigned int* size)
	{
		if (!target->GetSize(size))
		{
			StreamPrintf(*log, "", target->GetName().GetText());
			return false;
		}
		return true;
	}

	// FUNCTION: ENGINE 0x10B6A510
	bool ErrorLoggingStream::GetPosition(unsigned int* position)
	{
		if (!target->GetPosition(position))
		{
			StreamPrintf(*log, "", target->GetName().GetText());
			return false;
		}
		return true;
	}

	// FUNCTION: ENGINE 0x10B6A580
	bool ErrorLoggingStream::Seek(unsigned int position)
	{
		if (!target->Seek(position))
		{
			StreamPrintf(*log, "", target->GetName().GetText());
			return false;
		}
		return true;
	}

	// FUNCTION: ENGINE 0x10B6A340
	String ErrorLoggingStream::GetDescription()
	{
		return target->GetName() + String("(ErrorLogging)", 0);
	}
	// FUNCTION: ENGINE 0x10B69D20
	const char* Unknown10B69D20()
	{
		return "";
	}

}

namespace mgraph
{
	// What an abstract output pin keeps for every input pin it hands packets to (name guessed)
	struct PinTarget
	{
		explicit PinTarget(AbstractInputPinBase* newPin) :
			pin(newPin)
		{
		}
		static void* operator new(size_t size)
		{
			return om::Allocate(om::Unknown10B69D20(), size, 4);
		}
		static void operator delete(void* object)
		{
			om::Release(object, sizeof(PinTarget), 4);
		}

		AbstractInputPinBase* pin;
		NodeLink link;
	};

	static __forceinline void AppendTarget(NodeLink** list, PinTarget* entry)
	{
		NodeLink* link = entry != 0 ? &entry->link : 0;
		if (list[0] == 0)
		{
			list[0] = link;
			link->previous = 0;
		}
		else
		{
			list[1]->next = link;
			link->previous = list[1];
		}
		list[1] = link;
		link->next = 0;
	}

	// FUNCTION: ENGINE 0x10B69D70
	AbstractOutputPinBase::AbstractOutputPinBase(const om::ClassName* newName, void* newNode, int newIndex) :
		OutputPinBase(newName, 1, newNode, newIndex)
	{
	}

	// FUNCTION: ENGINE 0x10B69E50
	void AbstractOutputPinBase::AddTarget(AbstractInputPinBase* target)
	{
		PinTarget* entry = new PinTarget(target);
		AppendTarget(&targets.head, entry);
	}

	// FUNCTION: ENGINE 0x10B6A030
	AbstractOutputPinBase::~AbstractOutputPinBase()
	{
		for (;;)
		{
			GraphConnectionBase* connection = firstConnection != 0 ? reinterpret_cast<GraphConnectionBase*>(reinterpret_cast<char*>(firstConnection) - 0x10) : 0;
			if (connection == 0)
			{
				break;
			}
			delete connection;
		}
		ClearTargets();
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10B6A2A0
// FUNCTION: ENGINE 0x10B6A390
