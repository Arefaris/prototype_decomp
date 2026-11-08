// content::MetaObjectP3DLoader (RTTI: a content::SimpleChunkHandler): reads an object of a reflected class out of a P3D
// chunk through the meta object factory registered for the class (unit 0x105FF9A0 - 0x10600040; the member names are
// guesses). Only the chunk slot is reconstructed; the constructor and the destructors are the compiler's.
#ifndef CONTENT_METAOBJECTP3DLOADER_H
#define CONTENT_METAOBJECTP3DLOADER_H

#include "code/content/chunkhandler.h"

namespace content
{
	class MetaObjectP3DLoader : public SimpleChunkHandler
	{
	public:
		virtual ~MetaObjectP3DLoader();
		// Slot 7 (0x105FFDA0): the chunk holds the name and the class of the object, then the object's own data
		virtual void LoadObject(core::IRefCount** object, ObjectName* name, ChunkReader* reader,
			LoadInventory* inventory);
	};
}

#endif
