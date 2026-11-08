// pure3d::visibility::Server (unit 0x10726540 - 0x10729AE0; the path is guessed from the namespace): the visibility
// server and the frustum tests its asynchronous tasks run. Names are guesses.
#include "code/core/asynctask.h"
#include "code/core/criticalsection.h"
#include <math.h>
#include <new>
#include <string.h>

#include "code/core/heap.h"
#include "code/pure3d/visibility.h"

namespace pure3d
{
	namespace visibility
	{
		// FUNCTION: ENGINE 0x107283A0
		// EQUIVALENT: the engine keeps word * 32 in a stack slot and adds the bit for the count check, and loads the
		// -0.0 of the plane test per box; ours steps a combined index and keeps the constant in a register
		// The body of a frustum test task: every box whose input bit is set gets its output bit set when it is
		// valid, not too small and not entirely outside any of the planes (its corner nearest each plane's inside
		// is tested)
		void RunTest(Test* test, core::AsyncTask* task)
		{
			const unsigned int* inputBits = test->inputBits;
			unsigned int* outputBits = test->outputBits;
			unsigned int words = (((test->boxCount + 7) >> 3) + 3) >> 2;
			for (unsigned int word = 0; word < words; word++)
			{
				outputBits[word] = 0;
				unsigned int input = inputBits[word];
				unsigned int first = word * 32;
				for (unsigned int bit = 0; bit < 32; bit++)
				{
					if (first + bit >= test->boxCount)
					{
						break;
					}
					unsigned int mask = 1 << bit;
					if (input & mask)
					{
						const math::AABB& box = test->boxes[word * 32 + bit];
						if (!box.IsEmpty() &&
							!(test->minimumSize * test->minimumSize * 12.0f >
								(box.max.x - box.min.x) * (box.max.x - box.min.x) +
								(box.max.y - box.min.y) * (box.max.y - box.min.y) +
								(box.max.z - box.min.z) * (box.max.z - box.min.z)))
						{
							for (unsigned int plane = 0; plane < test->planeCount; plane++)
							{
								const Test::Plane& p = test->planes[plane];
								float x = p.normal.x >= 0.0f ? box.min.x : box.max.x;
								float y = p.normal.y >= 0.0f ? box.min.y : box.max.y;
								float z = p.normal.z >= 0.0f ? box.min.z : box.max.z;
								if (p.normal.y * y + p.normal.z * z + x * p.normal.x > -p.distance)
								{
									goto next;
								}
							}
							outputBits[word] |= mask;
						}
					}
				next:
					;
				}
			}
		}

		// 0x1128185C, 0x11281860: the ids the two task functions are registered under (name guesses)
		extern int gTestTaskId;
		extern int gOcclusionTestTaskId;
		// 0x10729A90: the occlusion test task (another unit's part of the same file)
		void RunOcclusionTestTask(Test* test, core::AsyncTaskCallback* callback);

		// FUNCTION: ENGINE 0x10726510
		VisibilityTestTaskCallBack::VisibilityTestTaskCallBack()
		{
		}

		// FUNCTION: ENGINE 0x10728330
		void VisibilityTestTaskCallBack::OnResult(int result)
		{
			core::EventSignal(event, 1);
		}

		// FUNCTION: ENGINE 0x107265A0
		float Server::GetUnknown1EC()
		{
			return (float)sqrt((double)unknown1EC);
		}

		// FUNCTION: ENGINE 0x10726E20
		void Server::SetUnknown1EC(float size)
		{
			float clamped = 0.0f;
			if (!(size < 0.0f))
			{
				clamped = size;
			}
			unknown1EC = clamped * clamped;
		}

		// FUNCTION: ENGINE 0x10726970
		int Server::GetUserDataCount()
		{
			return userDataEnd - userData;
		}

		// FUNCTION: ENGINE 0x10726930
		int Server::GetRegionBase(int region)
		{
			return regionTableA0[region] << 5;
		}

		// FUNCTION: ENGINE 0x10726950
		int Server::GetRegionBase2(int region)
		{
			return regionTable94[region] << 5;
		}

		// FUNCTION: ENGINE 0x10726F20
		// NONMATCHING: the engine keeps the server and the result sets on the stack and the sphere in ebx, and reads the
		// components in order (8 %)
#ifdef NONMATCHING
		void Server::TestSphere(const math::Sphere* sphere)
		{
			unsigned int lastWord = ((userDataEnd - userData) - 1U) >> 5;
			BitFieldStack* stack = bits;
			unsigned int word = 0;
			do
			{
				unsigned int candidates = stack->results[1].words[word] & stack->results[4].words[word];
				if (candidates == 0)
				{
					stack->results[2].words[word] = 0;
				}
				else
				{
					unsigned int result = 0;
					int offset = word << 9;
					unsigned int bit = 1;
					do
					{
						if (candidates & bit)
						{
							const math::Sphere* other = (const math::Sphere*)((char*)spheres + offset);
							float dx = sphere->centre.x - other->centre.x;
							float dy = sphere->centre.y - other->centre.y;
							float dz = sphere->centre.z - other->centre.z;
							float reach = other->radius + sphere->radius;
							if (dx * dx + dy * dy + dz * dz <= reach * reach)
							{
								result |= bit;
							}
						}
						bit += bit;
						offset += 0x10;
					} while (bit != 0);
					stack->results[2].words[word] = result;
				}
				word++;
			} while (word <= lastWord);
		}
#endif

		// Whether the search for a free client has failed once (the engine reports it only the first time)
		static bool sNoUnusedClient;
		static bool sNoUnseenClient;

		// FUNCTION: ENGINE 0x107269D0
		Client Server::FindUnusedClient(int region)
		{
			unsigned int first = offsets[region];
			BitSet* set = &bits->results[0];
			unsigned int last = (counts[14 + region] + first - 1) >> 5;
			unsigned int word = first >> 5;
			Client result;
			for (; word <= last; word++)
			{
				unsigned int value = set->words[word];
				if (value != 0xFFFFFFFF)
				{
					for (unsigned int bit = 0; bit < 32; bit++)
					{
						if (((value >> bit) & 1) == 0)
						{
							result.SetServer(this);
							result.SetIndex(region, word * 32 + bit);
							return result;
						}
					}
				}
			}
			if (!sNoUnusedClient)
			{
				sNoUnusedClient = true;
			}
			return result;
		}

		// FUNCTION: ENGINE 0x10726AC0
		Client Server::FindUnseenClient(int region)
		{
			unsigned int first = offsets[region];
			BitSet* set = &bits->results[1];
			unsigned int last = (counts[14 + region] + first - 1) >> 5;
			unsigned int word = first >> 5;
			Client result;
			for (; word <= last; word++)
			{
				unsigned int value = set->words[word];
				if (value != 0xFFFFFFFF)
				{
					for (unsigned int bit = 0; bit < 32; bit++)
					{
						if (((value >> bit) & 1) == 0)
						{
							result.SetServer(this);
							result.SetIndex(region, word * 32 + bit);
							return result;
						}
					}
				}
			}
			if (!sNoUnseenClient)
			{
				sNoUnseenClient = true;
			}
			return result;
		}

		// FUNCTION: ENGINE 0x10726BB0
		void Server::FindUnusedClients(ClientRange* range, int region)
		{
			Client* at = range->begin;
			Client* end = range->end;
			BitFieldStack* set = bits;
			unsigned int first = offsets[region];
			unsigned int last = (counts[14 + region] + first - 1) >> 5;
			for (unsigned int word = first >> 5; word <= last; word++)
			{
				if (at >= end)
				{
					return;
				}
				unsigned int value = set->results[0].words[word];
				if (value != 0xFFFFFFFF)
				{
					for (unsigned int bit = 0; bit < 32 && at < end; bit++)
					{
						if (((value >> bit) & 1) == 0)
						{
							at->SetServer(this);
							at->SetIndex(region, word * 32 + bit);
							at++;
						}
					}
				}
			}
			for (; at < end; at++)
			{
				*at = Client();
			}
		}

		// FUNCTION: ENGINE 0x10726CB0
		Client Server::FindClient(int region, void* data)
		{
			Client result;
			unsigned int end = counts[14 + region];
			unsigned int first = offsets[region];
			end += first;
			for (unsigned int slot = first; slot < end; slot++)
			{
				if (userData[slot] == data)
				{
					unsigned int* word = &bits->results[0].words[slot >> 5];
					unsigned int mask = 1 << (slot & 0x1F);
					if ((*word & mask) != 0)
					{
						result.SetServer(this);
						result.SetIndex(region, slot);
						break;
					}
				}
			}
			return result;
		}

		// FUNCTION: ENGINE 0x10726D50
		void Server::CopyLightBits(const BitSet* source)
		{
			BitSet* target = &bits->results[4];
			unsigned int last = (unsigned int)(offsets[11] + counts[25] - 1) >> 5;
			for (unsigned int word = (unsigned int)offsets[0] >> 5; word <= last; word++)
			{
				target->words[word] = source->words[word];
			}
			unsigned int second = (unsigned int)offsets[12];
			unsigned int secondLast = (unsigned int)(counts[26] + offsets[12] - 1) >> 5;
			BitSet* through = &bits->results[1];
			for (unsigned int word = second >> 5; word <= secondLast; word++)
			{
				target->words[word] = through->words[word];
			}
		}

		// FUNCTION: ENGINE 0x107272D0
		void SlotList::Reserve(int count)
		{
			if (count != 0)
			{
				unsigned int* block = (unsigned int*)operator new[](count * 12);
				begin = block;
				if (block != 0)
				{
					capacity = block + count * 3;
					end = block;
					return;
				}
			}
			else
			{
				begin = 0;
			}
			end = 0;
			capacity = 0;
		}

		// FUNCTION: ENGINE 0x10728190
		void Server::SetUnknown1F0(int count)
		{
			if (unknown1F0 != count)
			{
				unknown1F0 = count;
				delete unknown10;
				unknown10 = new SlotList;
				unknown10->Reserve(unknown1F0);
			}
		}

		// FUNCTION: ENGINE 0x10729330
		void Server::InitSlots()
		{
			for (int i = 0; i < 8; i++)
			{
				core::EventInit(events + i * 0xC, 0);
			}
			memset(slotBusy, 0, 8);
			for (int i = 0; i < 8; i++)
			{
				unknownBA0[i] = 0;
				visible[i] = new SlotList;
				hidden[i] = new SlotList;
			}
			core::CriticalSectionInit(lock);
		}

		// FUNCTION: ENGINE 0x107293F0
		void Server::DestroySlots()
		{
			for (int i = 0; i < 8; i++)
			{
				delete visible[i];
				delete hidden[i];
			}
			for (int i = 0; i < 8; i++)
			{
				core::EventDestroy(events + i * 0xC);
			}
			core::CriticalSectionDelete(lock);
		}

		// FUNCTION: ENGINE 0x10727430
		void Server::PushResults()
		{
			ResultStack* saved = stack;
			saved->sets[saved->count].CopyFrom(&bits->results[2]);
			saved->count++;
		}

		// FUNCTION: ENGINE 0x10727460
		void Server::PopResults()
		{
			bits->results[2].CopyFrom(&stack->sets[stack->count - 1]);
			stack->count--;
		}

		// FUNCTION: ENGINE 0x10726590
		unsigned int Server::GetFlagSetCount()
		{
			return flagSetCount;
		}

		// FUNCTION: ENGINE 0x10728350
		void Server::FinishTest(int slot)
		{
			if (slot != -1)
			{
				core::EventWait(events + slot * 0xC);
				core::CriticalSectionEnter(lock);
				slotBusy[slot] = 0;
				core::CriticalSectionLeave(lock);
			}
		}

		// FUNCTION: ENGINE 0x107285B0
		void RunTestTask(Test* test, core::AsyncTaskCallback* callback)
		{
			RunTest(test, (core::AsyncTask*)callback);
			callback->SetResult(test->slot);
		}

		// FUNCTION: ENGINE 0x10726540
		void RegisterTasks()
		{
			core::RegisterAsyncTaskFunction("pure3dVisibilityTest", (void (*)(void*, core::AsyncTaskCallback*))RunTestTask,
				&gTestTaskId);
			core::RegisterAsyncTaskFunction("pure3dVisibilityOcclusionTest",
				(void (*)(void*, core::AsyncTaskCallback*))RunOcclusionTestTask, &gOcclusionTestTaskId);
		}

		// FUNCTION: ENGINE 0x10729A50
		// The occlusion test of a task on the calling thread (name guess)
		void RunOcclusionTestHere(Test* test)
		{
			core::SetCurrentHeap(test->heap);
			test->server->RunOcclusionTest(&test->viewer, test->outputBits, test->unknownB0, test->slot);
		}

		// FUNCTION: ENGINE 0x10729A90
		void RunOcclusionTestTask(Test* test, core::AsyncTaskCallback* callback)
		{
			RunTest(test, (core::AsyncTask*)callback);
			core::SetCurrentHeap(test->heap);
			test->server->RunOcclusionTest(&test->viewer, test->outputBits, test->unknownB0, test->slot);
			callback->SetResult(test->slot);
		}

		// FUNCTION: ENGINE 0x10726570
		void UnregisterTasks()
		{
			core::UnregisterAsyncTaskFunction(gTestTaskId);
			core::UnregisterAsyncTaskFunction(gOcclusionTestTaskId);
		}
	}


	// FUNCTION: ENGINE 0x107265E0
	void Unknown107265E0()
	{
	}

	// FUNCTION: ENGINE 0x107265F0
	void Unknown107265F0()
	{
	}
}
