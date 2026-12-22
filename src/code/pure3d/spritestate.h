// The state of a sprite primitive (RTTI: pure3d::SpriteState, ten slots)
#ifndef PURE3D_SPRITESTATE_H
#define PURE3D_SPRITESTATE_H

#include "code/pure3d/primitive.h"

namespace pure3d
{
	class SpriteState : public PrimitiveState
	{
	public:
		// A sprite has no state to copy, to advance or to draw into a shadow
		virtual PrimitiveState* Unknown3();
		virtual void Update(float dt);
		virtual void Unknown5();
		virtual bool Unknown6();
		// The primitive's box
		virtual void GetBoundingBox(math::AABB* box);
	};
}

#endif
