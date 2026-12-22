// engine::world::Location (RTTI and reflection name; a library object of the world; base content::MetaLoadObject). The
// layout is not recovered: the class is its size, its constructor, the two functions of its reflection and the two
// functions the world stream manager calls. Names other than the RTTI one are guesses.
#ifndef ENGINE_WORLD_LOCATION_H
#define ENGINE_WORLD_LOCATION_H

#include "code/content/loadinventory.h"
#include "code/content/metatype.h"
#include "code/engine/render/async/drawable.h"

namespace engine
{
	class StreamPackageInstance;

	namespace world
	{
		class Location : public content::MetaLoadObject
		{
		public:
			// 0x108D6580; the reflection is 0x108D5F50 / 0x108D64A0
			Location();
			static content::ClassInfo* GetClassInfo();
			static content::MemberList* GetMembers();
			// 0x108D6170 / 0x108D61E0: what the world stream manager hands a loading / unloading package instance to (names
			// unknown)
			void Unknown108D6170(StreamPackageInstance* instance);
			void Unknown108D61E0(StreamPackageInstance* instance);

			// The accessors the reflection reads the two drawables through
			render::DrawableArchetype* GetSkybox() const;
			render::DrawableArchetype* GetLowDetailWorld() const;
			void SetSkybox(render::DrawableArchetype* value);
			void SetLowDetailWorld(render::DrawableArchetype* value);

			// vftable slot 3 (0x108D5FC0): makes the instances of the two drawables
			virtual void Slot3(int unused);

			render::DrawableArchetype* lowDetailWorld;
			render::Drawable unknownC;
			render::DrawableArchetype* skybox;
			render::Drawable unknown14;
			unsigned char unknown18[0x2C];
		};
	}
}

#endif
