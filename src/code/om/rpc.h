// The remote call drivers of the om library (RTTI: om::RpcDriverHarness, om::RpcDriver and om::RpcLoopbackDriver)
#ifndef OM_RPC_H
#define OM_RPC_H

#include <stddef.h>
#include "code/om/allocation.h"

namespace om
{
	// What a driver hands its messages to (vftable 0x10E32418, four slots, all pure or empty; names guessed)
	class RpcDriverHarness
	{
	public:
		virtual void Slot0() = 0;
		virtual void Slot1() = 0;
		virtual void Receive(const int* message) = 0;
		virtual void Slot3() = 0;
	};

	// The base of the drivers (vftable 0x10E32444, seven slots; all but the destructor are pure)
	class RpcDriver
	{
	public:
		// 0x105F8B80
		virtual ~RpcDriver();
		// The names of the slots are guesses
		virtual bool Send(const int* message) = 0;
		virtual int Slot2() = 0;
		virtual void Slot3() = 0;
		virtual void Slot4() = 0;
		virtual bool Slot5() = 0;
		virtual void GetByteCounts(int* sent, int* received) = 0;

		// 0x105F8BB0
		RpcDriverHarness* GetHarness() const;

		char unknown4[0x18];
		RpcDriverHarness* harness;  // 0x1C
		char unknown20[0x10];
	};

	// The driver that hands every message straight back to its own harness (vftable 0x10E32464)
	class RpcLoopbackDriver : public RpcDriver
	{
	public:
		virtual ~RpcLoopbackDriver();
		virtual bool Send(const int* message);
		virtual int Slot2();
		virtual void Slot3();
		virtual void Slot4();
		virtual bool Slot5();
		virtual void GetByteCounts(int* sent, int* received);
		static void operator delete(void* memory)
		{
			om::Release(memory, sizeof(RpcLoopbackDriver), 4);
		}

		int byteCount;  // 0x30
	};
}

#endif
