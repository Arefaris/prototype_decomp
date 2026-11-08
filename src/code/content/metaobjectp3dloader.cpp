// The chunk reader of content::MetaObjectP3DLoader (0x105FFDA0).
#include "code/content/metafactory.h"
#include "code/content/metaobjectp3dloader.h"
#include "code/content/streams.h"
#include "code/core/heap.h"

namespace core
{
	// 0x1063B990
	int SNPrintfCount(char* destination, int size, const char* format, ...);
}

namespace content
{
	// FUNCTION: ENGINE 0x105FFDA0
	// NONMATCHING: the engine lays the locals out in 8 bytes less (the swap flag shares the slot of the length byte), best 96.6%
#ifdef NONMATCHING
	void MetaObjectP3DLoader::LoadObject(core::IRefCount** object, ObjectName* name, ChunkReader* reader,
		LoadInventory* inventory)
	{
		char message[1028];
		char description[1024];
		char className[256];
		char objectName[256];
		unsigned int length;
		unsigned int flag;
		unsigned int unknown;
		reader->Read(&length, 1, 1, 1);
		unsigned int size = length & 0xFF;
		reader->Read(description, size, 1, 1);
		description[size] = 0;
		reader->Read(&length, 1, 1, 1);
		size = length & 0xFF;
		reader->Read(objectName, size, 1, 1);
		objectName[size] = 0;
		reader->Read(&length, 1, 1, 1);
		size = length & 0xFF;
		reader->Read(className, size, 1, 1);
		className[size] = 0;
		reader->Read(&flag, 1, 2, 1);
		reader->Read(&length, 1, 2, 1);
		core::IRefCount* created;
		reader->Read(&created, 1, 4, 1);
		bool wrapped = static_cast<unsigned short>(length) != 0;
		MetaObjectFactoryBase* factory = FindObjectFactory(className, static_cast<unsigned short>(flag));
		core::IRefCount* result = 0;
		if (factory == 0)
		{
			core::SNPrintfCount(message, 0x400, "Could not find meta-loader for class %s(%d), object %s", className,
				static_cast<unsigned short>(flag), objectName);
			return;
		}
		while (reader->HasChunk())
		{
			reader->BeginChunk();
			if (reader->GetChunkId() == 0x7F00001)
			{
				reader->Read(&unknown, 1, 4, 1);
				ChunkStream* stream = reader->GetStream();
				bool swap = false;
				reader->Read(&flag, 4, 1, 1);
				if (flag == 0x4D455441)
				{
					swap = true;
					flag = 0x4154454D;
				}
				LoadStreamWrapper wrapper(stream);
				BinaryReader binaryReader(&wrapper, swap);
				ReadContext context;
				context.reader = &binaryReader;
				ObjectName objectKey(objectName, 1);
				created = static_cast<core::IRefCount*>(factory->Slot1(core::GetCurrentHeap(), &context, inventory,
					&objectKey, wrapped));
				reader->ReleaseStream(stream);
				result = created;
			}
			reader->EndChunk();
		}
		if (result != 0)
		{
			result->AddRef();
		}
		*object = result;
		*name = ObjectName(objectName, 1);
	}
#endif
}
