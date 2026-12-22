// proto::ProtoRenderManager (RTTI name): making and unmaking the game's render manager (unit 0x102E0030 - 0x102E5580; no
// assert path names it, the file name is a guess).
#include "code/engine/drawableregistry.h"

namespace proto
{
	class ProtoRenderManager
	{
	public:
		ProtoRenderManager();
		~ProtoRenderManager();

		unsigned char unknown0[0xe8];
	};

	extern ProtoRenderManager* gProtoRenderManager;

	// FUNCTION: ENGINE 0x102E4610
	void ShutdownProtoRenderManager()
	{
		engine::GetDrawableRegistry()->Remove(gProtoRenderManager);
		delete gProtoRenderManager;
		gProtoRenderManager = 0;
	}

	// FUNCTION: ENGINE 0x102E52A0
	void CreateProtoRenderManager()
	{
		gProtoRenderManager = new ProtoRenderManager;
		engine::GetDrawableRegistry()->Add(gProtoRenderManager);
	}
}
