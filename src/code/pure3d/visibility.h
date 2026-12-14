// pure3d::visibility (RTTI names pure3d::visibility::Server, Server::BitFieldStack, Client and
// VisibilityTestTaskCallBack): the visibility server keeps a bounding box and sphere per registered client and runs
// frustum tests on them as asynchronous tasks; a client is the handle a drawable part keeps (its server and its index
// there). Member names are guesses; only what the reconstructed code uses is declared.
#ifndef PURE3D_VISIBILITY_H
#define PURE3D_VISIBILITY_H

#include "code/core/asynctask.h"
#include "code/core/bitfield.h"
#include "code/math/aabb.h"
#include "code/math/plane.h"
#include "code/math/sphere.h"
#include "code/math/vector.h"

namespace pure3d
{
	// The flags of a part's visibility state and of a shader: a core::BitField<unsigned int> (the engine's copies of its
	// constructor, Set and Test are 0x102E8920, 0x102E8B80 and 0x106DEA40)
	typedef core::BitField<unsigned int> PartAnimationFlags;

	struct PartAnimationState
	{
		PartAnimationState() : unknown18(0.0f, 0.0f, 0.0f)
		{
		}
		// 0x1071A780 (the initialiser of the default state calls it): the box, the sphere and the flags
		PartAnimationState(const math::AABB& box, const math::Sphere& sphere, unsigned int flags);

		// The box and sphere the server tests (the sphere's centre and radius), then the part's flags
		math::AABB bounds;
		math::Vector unknown18;
		float unknown24;
		PartAnimationFlags unknown28;
	};

	// 0x112817DC: the state a client is given when it leaves the server (name guess)
	extern PartAnimationState gDefaultPartAnimationState;

	class Camera;

	namespace visibility
	{
		class Server;

		// A frustum test of the server's boxes (0xE0 bytes, one per task slot from Server +0x4A0): the boxes whose
		// bit is set in the input bits and that lie inside every plane and are large enough get their bit set in
		// the output bits
		struct Test
		{
			unsigned int slot;
			unsigned int unknown4;
			const unsigned int* inputBits;
			unsigned int* outputBits;
			const math::AABB* boxes;
			unsigned int boxCount;
			// The planes: normal and distance (a point is outside when normal . p > -distance)
			struct Plane
			{
				math::Vector normal;
				float distance;
			} planes[9];
			unsigned int planeCount;
			// Boxes whose diagonal is shorter than sqrt(12) * this are skipped
			float minimumSize;
			// What the occlusion test of the slot reads: a word, the viewer's position, the server and the heap the
			// test allocates from
			int unknownB0;
			math::Vector viewer;
			Server* server;
			unsigned char unknownC4[0x10];
			int heap;
			unsigned char unknownD8[8];
		};

		// A set of bits as the server keeps them (16 bytes: the words are at +8)
		struct BitSet
		{
			// 0x1060F540: no bits
			BitSet();
			// 0x1060F550: room for that many bits (a multiple of 32), in a block of its own aligned to 128 bytes when
			// there is no memory to take (the bits start cleared), else over that memory
			void Create(unsigned int bits, void* memory);
			// 0x1060F5C0
			void Free();
			// 0x1060F4F0
			void ClearAll();
			// 0x1060F5F0: how many bits are set
			int CountSet();
			// 0x1060F670 / 0x1060F690: the bits of another set of the same size / the bits it does not have
			void CopyFrom(const BitSet* other);
			void SetNot(const BitSet* other);
			// 0x1060F6F0 / 0x1060F780: both sets' bits together / either's
			void SetAnd(const BitSet* first, const BitSet* second);
			void SetOr(const BitSet* first, const BitSet* second);
			// 0x1071A620 / 0x1071A650 / 0x1071A680: whether a bit is set, sets or clears it, sets it
			int Test(unsigned int bit);
			void Set(unsigned int bit, bool value);
			void SetBit(unsigned int bit);

			unsigned int bitCount;
			bool ownsBlock;
			unsigned int* words;
			void* block;
		};

		// RTTI pure3d::visibility::Server::BitFieldStack: the result sets of the tests (5) and then the flag sets
		struct BitFieldStack
		{
			BitSet results[5];
			// The flag sets (at least eight: the pass tests copy the last two over results 2 and 3)
			BitSet flags[8];
		};

		// RTTI pure3d::visibility::VisibilityTestTaskCallBack (base core::AsyncTaskCallback, one slot): the callback of a
		// test task, which signals the event of its slot when the test has run (0xC bytes, the server keeps one a slot)
		class VisibilityTestTaskCallBack : public core::AsyncTaskCallback
		{
		public:
			// 0x10726510
			VisibilityTestTaskCallBack();
			// Slot 0 (0x10728330)
			virtual void OnResult(int result);

			unsigned char event[8];
		};

		// RTTI pure3d::visibility::Server::BitFieldStack (vftable 0x10E5C190): a stack of bit sets, saved and restored
		// around a test (layout partial; the name is a guess because the other struct here carries the RTTI name)
		struct ResultStack
		{
			virtual ~ResultStack();

			BitSet* sets;
			unsigned char unknown8[0x70];
			int count;
			int unknown7C;
		};

		// A growing list of words the server keeps for a task slot (0x10 bytes; the last word is not used here)
		struct SlotList
		{
			SlotList() : begin(0), end(0), capacity(0)
			{
			}
			~SlotList()
			{
				end = begin;
				if (begin != 0)
				{
					delete[] begin;
				}
			}

			// 0x107272D0: room for that many entries of 12 bytes (none for 0; begin, end and capacity are cleared when
			// the memory is not there)
			void Reserve(int count);

			unsigned int* begin;
			unsigned int* end;
			unsigned int* capacity;
			int unknownC;
		};

		// The bounds and bits of the clients (layout partial; the rest of the class lives in the server's unit)
		class Client;

		// A run of clients (the begin and the end of an array of them)
		struct ClientRange
		{
			Client* begin;
			Client* end;
		};

		class Server
		{
		public:
			// 0x10726590: how many flag sets there are
			unsigned int GetFlagSetCount();
			// 0x107298B0: the occlusion test of the boxes of a slot against the occluders (name guess)
			void RunOcclusionTest(const math::Vector* viewer, unsigned int* outputBits, int a, unsigned int slot);
			// 0x10726F20: sets in the third result set the bit of every active client whose sphere touches the given
			// sphere (name guess)
			void TestSphere(const math::Sphere* sphere);
			// 0x107265A0 / 0x10726E20: the size boxes must have to be tested (kept squared), and the setter
			float GetUnknown1EC();
			void SetUnknown1EC(float size);
			// 0x10726970: how many words of user data the server keeps
			int GetUserDataCount();
			// 0x10726930 / 0x10726950: the first client of a region in the bits, from the tables at +0xA0 / +0x94
			int GetRegionBase(int region);
			int GetRegionBase2(int region);
			// 0x107269D0 / 0x10726AC0: the first client of the region whose bit is not set in the first / the second result
			// set (an unregistered client when there is none; names guessed)
			Client FindUnusedClient(int region);
			Client FindUnseenClient(int region);
			// 0x10726BB0: fills the clients of a range with those of the region whose bit is not set in the first result
			// set, and clears the rest (name guess)
			void FindUnusedClients(ClientRange* range, int region);
			// 0x10726CB0: the client of that region whose user data is the given word and that is active (an unregistered
			// client when there is none; name guess)
			Client FindClient(int region, void* data);
			// 0x10726D50: copies the first and the second result set's words of the lights' regions into the third's
			// (name guess)
			void CopyLightBits(const BitSet* source);
			// 0x10727430 / 0x10727460: save the third result set on the stack, and take it back from there (names guessed)
			void PushResults();
			void PopResults();
			// 0x10727020: tests the boxes of the clients that are active and in the fifth result set against the planes
			// (a box is outside when the corner nearest a plane's inside is behind it, and skipped when its client's
			// sphere is smaller than the minimum size) and sets the third result set's bit of those that are not
			// outside, and the fourth's of those that cross a plane when `partial` is set; the third word is not used
			// (name guess)
			int TestPlanes(const math::Plane* planes, unsigned int planeCount, const math::Vector* viewer,
				float minimumSize, bool partial);
			// 0x10779560 / 0x107795C0: TestPlanes with the flag cleared / set, for at most four planes; 0x10779590 /
			// 0x107795F0 the same for at most six (names guessed)
			int TestAtMost4(const math::Plane* planes, unsigned int planeCount, const math::Vector* viewer,
				float minimumSize);
			int TestAtMost4Partial(const math::Plane* planes, unsigned int planeCount, const math::Vector* viewer,
				float minimumSize);
			int TestAtMost6(const math::Plane* planes, unsigned int planeCount, const math::Vector* viewer,
				float minimumSize);
			int TestAtMost6Partial(const math::Plane* planes, unsigned int planeCount, const math::Vector* viewer,
				float minimumSize);
			// 0x10727490: TestPlanes through the variant that fits the number of planes
			int TestBoxes(const math::Plane* planes, unsigned int planeCount, const math::Vector* viewer,
				float minimumSize, bool partial);
			// 0x10726E50: tests against the six planes of a camera's view volume, from the camera's position
			int TestCamera(Camera* camera, bool partial);
			// 0x10728190: makes the list at +0x10 again with room for that many entries (nothing when the count is the same;
			// name guess)
			void SetUnknown1F0(int count);
			// 0x10729330 / 0x107293F0: make and take away what the task slots need (name guesses)
			void InitSlots();
			void DestroySlots();
			// 0x10728E30: takes a free task slot (-1 when there is none), fills its test from the arguments (the input
			// bits, the output bits, the planes, the viewer, the server, the smallest box) and starts the task; the
			// answer is the slot (name guess)
			int StartTest(BitSet* input, BitSet* output, const math::Plane* planes, unsigned int planeCount,
				const math::Vector* viewer, Server* server, float minimumSize, int unknownB0, int unknown1, int unknown2);
			// 0x10728350: waits until the test of a task slot is done and marks the slot free (nothing for -1; name guess)
			void FinishTest(int slot);

			unsigned char unknown0[0x10];
			SlotList* unknown10;
			SlotList* unknown14;
			math::AABB* boxes;
			unsigned char unknown1C[8];
			math::Sphere* spheres;
			unsigned char unknown28[8];
			void** userData;
			void** userDataEnd;
			unsigned char unknown38[0x10];
			BitFieldStack* bits;
			unsigned char unknown4C[0x48];
			int* regionTable94;
			unsigned char unknown98[8];
			int* regionTableA0;
			unsigned char unknownA4[0x8C];
			// The stack the test results are saved on
			ResultStack* stack;
			unsigned char unknown134[0xC];
			// How many clients each region holds, and where each region starts in the slots
			int counts[28];
			int offsets[14];
			unsigned int flagSetCount;
			float unknown1EC;
			int unknown1F0;
			// Whether the test of each task slot is running (+0x1F4), the lock that guards it (+0x1FC) and the events
			// that tell the test of a slot is done (+0xC04, 0xC bytes each)
			unsigned char slotBusy[8];
			unsigned char lock[0x2A4];
			// The tests the task slots run (0xE0 bytes each) and the lists of boxes found for each slot
			Test tests[8];
			int unknownBA0[8];
			SlotList* visible[8];
			SlotList* hidden[8];
			unsigned char unknownC00[4];
			unsigned char events[0xC * 8];
		};

		class Client
		{
		public:
			// Not registered with a server
			Client() : index(-1), server(0)
			{
			}
			virtual ~Client();
			// 0x1071A7F0: a client in a region of the server at a place of it
			Client(Server* newServer, int region, int slot);
			// 0x1071A6E0 / 0x1071A730 / 0x1071A6F0 / 0x1071A710 (names guessed): the server, the index from a region and a
			// place, and the unregistered state
			void SetServer(Server* newServer);
			Server* GetServer();
			void SetIndex(int region, unsigned int slot);
			void Clear();

			// 0x1071A720 / 0x1071A740: the region of the client's index (its top four bits) and its place in the region
			unsigned int GetRegion() const;
			unsigned int GetSlot() const;

			// 0x1071AD50 / 0x1071A930
			void GetState(PartAnimationState* state);
			void SetState(const PartAnimationState* state);
			// 0x1071AAA0 / 0x1071AAE0: the bounds the server tests
			void GetBox(math::AABB* box);
			void GetSphere(math::Sphere* sphere);
			// 0x1071A900 / 0x1071A920: the word the owner keeps with the client
			void SetUserData(void* data);
			void* GetUserData();
			// 0x1071A8A0: whether the client is registered and its bit is set in the first result set
			int IsActive();
			// 0x1071A8E0: the client's place in its region
			unsigned int GetRegionIndex() const;
			// 0x1071A820: takes the client out of the server (name guess)
			void Unregister();
			// 0x1071AC60: gives the client the default state and clears its user data and its bits in the result sets
			// after the first (name guess)
			void Reset();
			// 0x1071ACE0: marks the client as registered, optionally resetting it (name guess)
			void Register(bool reset);
			// 0x1071AE30: puts the client into / takes it out of list `list` of the server (list 0 registers or unregisters
			// it; name guess)
			void SetListed(int list, bool value);
			// 0x1071AC20: the client's bit in result set `set` (the last visibility test)
			bool GetResult(int set);
			// 0x1071ABA0 / 0x1071ABE0: the client's bit in flag set `flag`
			void SetFlag(unsigned char flag, bool value);
			bool GetFlag(int flag);
			// 0x1071AA20 / 0x1071AA60: the bounds the server tests
			void SetBox(const math::AABB& box);
			void SetSphere(math::Sphere sphere);

			bool IsRegistered() const
			{
				return index != -1 || server != 0;
			}

			int index;
			Server* server;
		};
	}
}

#endif
