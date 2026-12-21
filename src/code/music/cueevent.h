// The cue events of the music library (RTTI: music::CueEvent, music::CueEventDerived<T> and the events
// CueEventSetCurrentCuePlayer, CueEventSetCurrentCell, CueEventSetCurrentCue and CueEventSync): small messages that
// are read and written in binary form through the reflection of their own class. Every event class derives from
// CueEventDerived<itself>, which answers slots 3 and 4 with the description of that class.
#ifndef MUSIC_CUEEVENT_H
#define MUSIC_CUEEVENT_H

#include "code/music/cell.h"
#include "code/music/cue.h"
#include "code/music/cellplayer.h"
#include "code/music/time.h"
#include "code/om/allocation.h"
#include "code/om/bool32.h"
#include "code/om/metaclass.h"

namespace om
{
	struct BinaryOutput;
}

namespace music
{
	class CueEvent
	{
	public:
		// Inlined by the derived classes (the engine's own copies are 0x105D2880 and 0x105D2A60)
		CueEvent();
		virtual ~CueEvent();
		// Slots 1 and 2 (0x105D28B0 / 0x105D28D0): read and write the event through its description
		virtual bool Read(om::BinaryStream* stream);
		virtual bool Write(om::BinaryOutput* output);
		// Slots 3 and 4 (0x105D2900 / 0x105D28F0): the description of the event's class, none here
		virtual om::MetaClassBase* GetMetaClassForWrite();
		virtual om::MetaClassBase* GetMetaClassForRead();
		static void* operator new(size_t)
		{
			return om::Allocate(CueEvent::AllocationTag(), sizeof(CueEvent), __alignof(CueEvent));
		}
		static void operator delete(void* memory);
		static const char* AllocationTag();

		int unknown4;
	};

	template<class T> class CueEventDerived : public CueEvent
	{
	public:
		CueEventDerived()
		{
		}
		virtual ~CueEventDerived()
		{
		}
		virtual om::MetaClassBase* GetMetaClassForWrite();
		virtual om::MetaClassBase* GetMetaClassForRead();
		OM_ALLOCATION(CueEventDerived);
	};

	class CueEventSetCurrentCuePlayer : public CueEventDerived<CueEventSetCurrentCuePlayer>
	{
	public:
		CueEventSetCurrentCuePlayer();
		// 0x105D30B0 / 0x105D30F0
		CueEventSetCurrentCuePlayer(const om::ClassName& newPlayer);
		virtual ~CueEventSetCurrentCuePlayer();
		const om::ClassName& GetCuePlayerName() const;
		void SetCuePlayerName(const om::ClassName& newPlayer);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName player;  // 8
	};

	class CueEventSetCurrentCell : public CueEventDerived<CueEventSetCurrentCell>
	{
	public:
		CueEventSetCurrentCell();
		// 0x105D3180 / 0x105D31C0
		CueEventSetCurrentCell(unsigned int newFirst, unsigned int newSecond);
		virtual ~CueEventSetCurrentCell();
		const unsigned int& GetFirst() const;
		const unsigned int& GetSecond() const;
		// 0x105D2A90 / 0x105D2AA0
		void SetFirst(const unsigned int& newFirst);
		void SetSecond(const unsigned int& newSecond);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		unsigned int first;  // 8
		unsigned int second;  // 0xC
	};

	class CueEventSetCurrentCue : public CueEventDerived<CueEventSetCurrentCue>
	{
	public:
		CueEventSetCurrentCue();
		// 0x105D5550 / 0x105D5590
		CueEventSetCurrentCue(const om::ClassName& newCue);
		virtual ~CueEventSetCurrentCue();
		const om::ClassName& GetCueName() const;
		void SetCueName(const om::ClassName& newCue);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName cue;  // 8
	};

	class CueEventSync : public CueEventDerived<CueEventSync>
	{
	public:
		CueEventSync();
		// 0x105D5640 / 0x105D5680
		CueEventSync(const CueEventSetCurrentCue& event);
		virtual ~CueEventSync();
		unsigned __int64 GetBarrierAsUint64() const;
		void SetBarrierAsUint64(unsigned __int64 newBarrier);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName cue;  // 8
	};

	// The events below are plain records: their members are read and written through the reflection of the class
	class CueEventNewCuePlayer : public CueEventDerived<CueEventNewCuePlayer>
	{
	public:
		CueEventNewCuePlayer();
		virtual ~CueEventNewCuePlayer();
		const om::ClassName& GetCuePlayerName() const;
		void SetCuePlayerName(const om::ClassName& newCuePlayerName);
		const om::ClassName& GetCueName() const;
		void SetCueName(const om::ClassName& newCueName);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName cuePlayerName;  // 8
		om::ClassName cueName;  // 0x10
	};

	class CueEventDestroyCuePlayer : public CueEventDerived<CueEventDestroyCuePlayer>
	{
	public:
		CueEventDestroyCuePlayer();
		virtual ~CueEventDestroyCuePlayer();
		const om::ClassName& GetCuePlayerName() const;
		void SetCuePlayerName(const om::ClassName& newCuePlayerName);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName cuePlayerName;  // 8
	};

	class CueEventSetPartName : public CueEventDerived<CueEventSetPartName>
	{
	public:
		CueEventSetPartName();
		virtual ~CueEventSetPartName();
		const om::ClassName& GetPartName() const;
		void SetPartName(const om::ClassName& newPartName);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName partName;  // 8
	};

	class CueEventSetLayerName : public CueEventDerived<CueEventSetLayerName>
	{
	public:
		CueEventSetLayerName();
		virtual ~CueEventSetLayerName();
		const om::ClassName& GetLayerName() const;
		void SetLayerName(const om::ClassName& newLayerName);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName layerName;  // 8
	};

	class CueEventMoveCell : public CueEventDerived<CueEventMoveCell>
	{
	public:
		CueEventMoveCell();
		virtual ~CueEventMoveCell();
		const unsigned int& GetDestinationPartIndex() const;
		void SetDestinationPartIndex(const unsigned int& newDestinationPartIndex);
		const unsigned int& GetDestinationLayerIndex() const;
		void SetDestinationLayerIndex(const unsigned int& newDestinationLayerIndex);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		unsigned int destinationPartIndex;  // 8
		unsigned int destinationLayerIndex;  // 0xC
	};

	class CueEventMovePart : public CueEventDerived<CueEventMovePart>
	{
	public:
		CueEventMovePart();
		virtual ~CueEventMovePart();
		const unsigned int& GetDestinationPartIndex() const;
		void SetDestinationPartIndex(const unsigned int& newDestinationPartIndex);
		const unsigned int& GetSourcePartIndex() const;
		void SetSourcePartIndex(const unsigned int& newSourcePartIndex);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		unsigned int destinationPartIndex;  // 8
		unsigned int sourcePartIndex;  // 0xC
	};

	class CueEventCellPlayerState : public CueEventDerived<CueEventCellPlayerState>
	{
	public:
		CueEventCellPlayerState();
		// 0x105EBF50: takes the state of a player
		CueEventCellPlayerState(const CellPlayer& player);
		virtual ~CueEventCellPlayerState();
		const CellPlayer::State& GetState() const;
		void SetState(const CellPlayer::State& newState);
		OM_ALLOCATION(CueEventCellPlayerState);

		CellPlayer::State state;  // 8
	};

	class CueEventSetCellType : public CueEventDerived<CueEventSetCellType>
	{
	public:
		CueEventSetCellType();
		virtual ~CueEventSetCellType();
		const om::ClassName& GetCellTypeName() const;
		void SetCellTypeName(const om::ClassName& newCellTypeName);
		const om::ClassName& GetCellInstanceName() const;
		void SetCellInstanceName(const om::ClassName& newCellInstanceName);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName cellTypeName;  // 8
		om::ClassName cellInstanceName;  // 0x10
	};

	class CueEventSetBPM : public CueEventDerived<CueEventSetBPM>
	{
	public:
		CueEventSetBPM();
		// 0x105EBFA0
		CueEventSetBPM(float newBPM);
		virtual ~CueEventSetBPM();
		const float& GetBPM() const;
		void SetBPM(const float& newBPM);
		static void* operator new(size_t);
		static void operator delete(void* memory)
		{
			om::Release(memory, sizeof(CueEventSetBPM), __alignof(CueEventSetBPM));
		}
		static const char* AllocationTag();

		float bpm;  // 8
	};

	class CueEventCommand : public CueEventDerived<CueEventCommand>
	{
	public:
		CueEventCommand();
		virtual ~CueEventCommand();
		const om::ClassName& GetName() const;
		void SetName(const om::ClassName& newName);
		const unsigned int& GetEventType() const;
		void SetEventType(const unsigned int& newEventType);
		static void* operator new(size_t)
		{
			return om::Allocate(CueEventCommand::AllocationTag(), sizeof(CueEventCommand), __alignof(CueEventCommand));
		}
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName name;  // 8
		unsigned int eventType;  // 0x10
	};

	class CueEventSetFade : public CueEventDerived<CueEventSetFade>
	{
	public:
		CueEventSetFade()
		{
		}
		// 0x105EBFF0: the fade is a fade out when the kind is 1
		CueEventSetFade(Fade newFade, int newKind);
		virtual ~CueEventSetFade();
		const Fade& GetFade() const;
		void SetFade(const Fade& newFade);
		const om::Bool32& GetIsFadeOut() const;
		void SetIsFadeOut(const om::Bool32& newIsFadeOut);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		Fade fade;  // 8
		om::Bool32 isFadeOut;  // 0x30
	};

	// The cue state and cell state events carry a reference to the cue or the cell they describe and read and write
	// themselves by name
	class CueEventCueState : public CueEventDerived<CueEventCueState>
	{
	public:
		CueEventCueState();
		// 0x105F7980: an event about a cue
		explicit CueEventCueState(Cue* newCue);
		virtual ~CueEventCueState()
		{
			Cue* old = cue;
			if (old != 0)
			{
				cue = 0;
				if (om::ThreadSafeRefCount::Release(&old->count) == 0 && old != 0)
				{
					delete old;
				}
			}
		}
		// Slots 1 and 2 (0x105F5FB0 / 0x105F1960)
		virtual bool Read(om::BinaryStream* stream);
		virtual bool Write(om::BinaryOutput* output);
		static void* operator new(size_t);
		static void operator delete(void* memory)
		{
			om::Release(memory, sizeof(CueEventCueState), __alignof(CueEventCueState));
		}
		static const char* AllocationTag();

		Cue* cue;  // 8
	};

	class CueEventCellState : public CueEventDerived<CueEventCellState>
	{
	public:
		CueEventCellState();
		virtual ~CueEventCellState();
		// Slots 1 and 2 (0x105F6820 / 0x105F68A0)
		virtual bool Read(om::BinaryStream* stream);
		virtual bool Write(om::BinaryOutput* output);
		static void* operator new(size_t);
		static void operator delete(void* memory);
		static const char* AllocationTag();

		om::ClassName unknown8;
		Cell* cell;  // 0x10
	};

	template<class T> om::MetaClassBase* CueEventDerived<T>::GetMetaClassForWrite()
	{
		om::MetaTypeBase*& cache = om::MetaTypeCache<T>::type;
		if (cache == 0)
		{
			cache = om::FindMetaType(typeid(T));
		}
		return static_cast<om::MetaClassBase*>(cache);
	}

	template<class T> om::MetaClassBase* CueEventDerived<T>::GetMetaClassForRead()
	{
		om::MetaTypeBase*& cache = om::MetaTypeCache<T>::type;
		if (cache == 0)
		{
			cache = om::FindMetaType(typeid(T));
		}
		return static_cast<om::MetaClassBase*>(cache);
	}

	template<class T> const char* CueEventDerived<T>::AllocationTag()
	{
		return "";
	}

	// The registration of the reflection of each event class and the release of it (0x105F4130 - 0x105F6E90, names guessed)
	void RegisterCueEventSetCellTypeMeta();
	void UnregisterCueEventSetCellTypeMeta();
	void RegisterCueEventCommandMeta();
	void UnregisterCueEventCommandMeta();
	void RegisterCueEventCueStateMeta();
	void UnregisterCueEventCueStateMeta();
	void RegisterCueEventCellStateMeta();
	void UnregisterCueEventCellStateMeta();
	void RegisterCueEventSetCurrentCueMeta();
	void UnregisterCueEventSetCurrentCueMeta();
	void RegisterCueEventSetCurrentCellMeta();
	void UnregisterCueEventSetCurrentCellMeta();
	void RegisterCueEventSetCurrentCuePlayerMeta();
	void UnregisterCueEventSetCurrentCuePlayerMeta();
	void RegisterCueEventCellPlayerStateMeta();
	void UnregisterCueEventCellPlayerStateMeta();
	void RegisterCueEventSetPartNameMeta();
	void UnregisterCueEventSetPartNameMeta();
	void RegisterCueEventSetLayerNameMeta();
	void UnregisterCueEventSetLayerNameMeta();
	void RegisterCueEventMoveCellMeta();
	void UnregisterCueEventMoveCellMeta();
	void RegisterCueEventMovePartMeta();
	void UnregisterCueEventMovePartMeta();
	void RegisterCueEventNewCuePlayerMeta();
	void UnregisterCueEventNewCuePlayerMeta();
	void RegisterCueEventDestroyCuePlayerMeta();
	void UnregisterCueEventDestroyCuePlayerMeta();
	void RegisterCueEventSetBPMMeta();
	void UnregisterCueEventSetBPMMeta();
	void RegisterCueEventSyncMeta();
	void UnregisterCueEventSyncMeta();
	void RegisterCueEventSetFadeMeta();
	void UnregisterCueEventSetFadeMeta();

	// 0x105F78C0 / 0x105F7920 (names guessed): register and release all of them
	void RegisterCueEventMetas();
	void UnregisterCueEventMetas();
}

#endif
