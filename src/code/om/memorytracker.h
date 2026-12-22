// The trackers that are told of the allocations (RTTI: om::MemoryTracker and om::AtgCoreMemoryMonitorMemoryTracker)
#ifndef OM_MEMORYTRACKER_H
#define OM_MEMORYTRACKER_H

namespace om
{
	// The base (vftable 0x10EA1364, five slots; the names and the arguments' types are guesses)
	class MemoryTracker
	{
	public:
		virtual void Slot0(int a, int b, int c, int d, int e) = 0;
		virtual void Slot1(int a, int b) = 0;
		virtual void Slot2(int a, int b, int c) = 0;
		virtual void Slot3(int a) = 0;
		virtual void Slot4();
	};

	// The tracker for the memory monitor of the core library, which does nothing in this build (vftable 0x10EA137C)
	class AtgCoreMemoryMonitorMemoryTracker : public MemoryTracker
	{
	public:
		virtual void Slot0(int a, int b, int c, int d, int e);
		virtual void Slot1(int a, int b);
		virtual void Slot2(int a, int b, int c);
		virtual void Slot3(int a);
		virtual void Slot4();
	};
}

#endif
