// The engine's render thread (unit around 0x10860890 - 0x10861100; file name guessed). Names are guesses.
#include "code/core/criticalsection.h"
#include "code/engine/render/async/renderevent.h"
#include "code/engine/render/renderthread.h"

namespace engine
{
	namespace render
	{
		// FUNCTION: ENGINE 0x10860100
		// FUNCTION: ENGINE 0x10860120
		template class RenderEvent1<void*>;
		// FUNCTION: ENGINE 0x10860140
		// FUNCTION: ENGINE 0x10860160
		template class RenderEvent1<int>;
		// FUNCTION: ENGINE 0x10860180
		// FUNCTION: ENGINE 0x108601A0
		template class RenderEvent1<bool>;

		// FUNCTION: ENGINE 0x10860EF0
		template void QueueRenderEvent<void*>(void (*)(void*), void*);
		// FUNCTION: ENGINE 0x10860F30
		template void QueueRenderEvent<int>(void (*)(int), int);
		// FUNCTION: ENGINE 0x10860F70
		template void QueueRenderEvent<bool>(void (*)(bool), bool);

		// FUNCTION: ENGINE 0x10860E80
		void RenderQueue::SendAndWait(void* item)
		{
			core::CriticalSectionEnter(lock);
			items[writeIndex] = item;
			writeIndex = (writeIndex + 1) % capacity;
			if (sleeping)
			{
				sleeping = false;
				core::SemaphoreRelease(&semaphore, 1);
			}
			RenderQueueWaiter* waiter = GetWaiter();
			waiter->waiting = true;
			core::CriticalSectionLeave(lock);
			core::SemaphoreWait(&waiter->semaphore);
		}

		// The queue the render thread works through (made at start-up, 0x11315994; name guessed)
		extern RenderQueue* gRenderQueue;

		// Waits until the render thread has run everything queued so far
		// FUNCTION: ENGINE 0x10861550
		void FlushRenderEvents()
		{
			gRenderQueue->SendAndWait((void*)4);
		}

		// FUNCTION: ENGINE 0x10860BB0
		void RenderThreadCallbackAdapter::Execute()
		{
			event->Execute();
			FreeRenderEvent(this);
		}

		// FUNCTION: ENGINE 0x10860BD0
		void QueueRenderThreadCallback(RenderEvent* event)
		{
			PushRenderEvent(new (AllocRenderEvent(sizeof(RenderThreadCallbackAdapter))) RenderThreadCallbackAdapter(event));
		}

		// FUNCTION: ENGINE 0x10860FE0
		void Unknown10860FE0()
		{
		}

		// FUNCTION: ENGINE 0x10860230
		void Unknown10860230()
		{
		}
	}
}

// Kept copy of the inline constructor of RenderThreadCallbackAdapter:
// FUNCTION: ENGINE 0x10860B90
