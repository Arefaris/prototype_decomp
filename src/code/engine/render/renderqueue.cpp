// The members of engine::render::RenderQueue that the engine keeps next to the render thread's start-up (unit
// 0x1085FDB0 - 0x10860000; file name guessed, names are guesses).
#include <new>
#include "code/core/criticalsection.h"
#include "code/core/heap.h"
#include "code/engine/render/renderthread.h"

namespace engine
{
	// Set by the movie player around a movie (name unknown)
	extern bool gUnknown111CAA18;
	// The handle of the first display (name guessed)
	extern int gFirstDisplay;

	// FUNCTION: ENGINE 0x1085F920
	void Unknown1085F920(bool value)
	{
		gUnknown111CAA18 = value;
	}

	// FUNCTION: ENGINE 0x1085FBF0
	int* GetFirstDisplay(int* out)
	{
		*out = gFirstDisplay;
		return out;
	}
}

namespace engine
{
	// 0x108E1240: turns the drawing of the front end on or off
	void SetFrontEndDrawEnabled(bool enabled);
	// 0x11315999: the byte the front end's switch was last called with (name guessed)
	extern unsigned char gFrontEndHidden;

	// FUNCTION: ENGINE 0x1085FC10
	// Hides the front end (name unknown)
	void Unknown1085FC10(int value)
	{
		unsigned char hidden = (unsigned char)value;
		gFrontEndHidden = hidden;
		SetFrontEndDrawEnabled(hidden == 0);
	}

	namespace render
	{
		// FUNCTION: ENGINE 0x1085FDB0
		RenderQueue::RenderQueue(int heap, unsigned int newCapacity, int newUnknown0, unsigned int newWaiterCount)
		{
			sleeping = false;
			unknown0 = newUnknown0;
			waiterCount = newWaiterCount;
			readIndex = 0;
			capacity = newCapacity;
			writeIndex = 0;
			unknown3C = false;
			items = (void**)core::HeapAlloc(heap, newCapacity * 4);
			core::SemaphoreCreate(&semaphore, 0);
			waiters = new RenderQueueWaiter[waiterCount];
			for (unsigned int i = 0; i < waiterCount; i++)
			{
				waiters[i].thread = 0;
				core::SemaphoreCreate(&waiters[i].semaphore, 0);
				waiters[i].waiting = false;
			}
			core::CriticalSectionInit(lock);
		}

		// FUNCTION: ENGINE 0x1085FE60
		RenderQueue::~RenderQueue()
		{
			core::Free(items);
			core::SemaphoreDestroy(&semaphore);
			for (unsigned int i = 0; i < waiterCount; i++)
			{
				core::SemaphoreDestroy(&waiters[i].semaphore);
			}
			delete[] waiters;
			core::CriticalSectionDelete(lock);
		}

		// FUNCTION: ENGINE 0x1085FEC0
		void RenderQueue::Send(void* item)
		{
			core::CriticalSectionEnter(lock);
			items[writeIndex] = item;
			writeIndex = (writeIndex + 1) % capacity;
			if (sleeping)
			{
				sleeping = false;
				core::SemaphoreRelease(&semaphore, 1);
			}
			core::CriticalSectionLeave(lock);
		}

		// FUNCTION: ENGINE 0x1085FF20
		bool RenderQueue::Peek(void** item)
		{
			core::CriticalSectionEnter(lock);
			if (readIndex == writeIndex)
			{
				core::CriticalSectionLeave(lock);
				return false;
			}
			*item = items[readIndex];
			core::CriticalSectionLeave(lock);
			return true;
		}

		// FUNCTION: ENGINE 0x1085FF70
		void RenderQueue::WaitPeek(void** item)
		{
			core::CriticalSectionEnter(lock);
			bool empty = readIndex == writeIndex;
			sleeping = empty;
			core::CriticalSectionLeave(lock);
			if (empty)
			{
				core::SemaphoreWait(&semaphore);
			}
			core::CriticalSectionEnter(lock);
			*item = items[readIndex];
			core::CriticalSectionLeave(lock);
		}

		// FUNCTION: ENGINE 0x1085FFD0
		bool RenderQueue::Pop(void** item)
		{
			unknown3C = true;
			core::CriticalSectionEnter(lock);
			if (readIndex == writeIndex)
			{
				core::CriticalSectionLeave(lock);
				return false;
			}
			*item = items[readIndex];
			readIndex = (readIndex + 1) % capacity;
			return true;
		}

		// FUNCTION: ENGINE 0x108601C0
		// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
				RenderQueueWaiter* RenderQueue::GetWaiter()
				{
					int thread = core::GetThreadData();
					for (unsigned int i = 0; i < waiterCount; i++)
					{
						if (thread == waiters[i].thread)
						{
							return &waiters[i];
						}
					}
					for (unsigned int i = 0; i < waiterCount; i++)
					{
						if (waiters[i].thread == 0)
						{
							waiters[i].thread = thread;
							return &waiters[i];
						}
					}
					return 0;
				}
#endif

		// FUNCTION: ENGINE 0x1085F5F0
		void Unknown1085F5F0()
		{
		}

		// FUNCTION: ENGINE 0x1085F600
		void Unknown1085F600()
		{
		}

		// FUNCTION: ENGINE 0x1085F610
		void Unknown1085F610()
		{
		}

		// FUNCTION: ENGINE 0x1085F640
		void Unknown1085F640()
		{
		}

		// FUNCTION: ENGINE 0x1085F840
		void Unknown1085F840()
		{
		}

		// FUNCTION: ENGINE 0x1085F860
		void Unknown1085F860()
		{
		}

		// FUNCTION: ENGINE 0x1085F870
		void Unknown1085F870()
		{
		}

		// FUNCTION: ENGINE 0x1085F880
		void Unknown1085F880()
		{
		}

		// FUNCTION: ENGINE 0x1085F900
		void Unknown1085F900()
		{
		}

		// FUNCTION: ENGINE 0x1085FC60
		void Unknown1085FC60()
		{
		}
	}
}
