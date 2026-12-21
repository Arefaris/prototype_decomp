// pure3d::extensions::proto::ConsumeEffect and ConsumeEffect2 (unit around 0x10721360 - 0x10726500; file name guessed
// from the class). Names are guesses.
#include <new>

#include "code/pure3d/extensions/proto/consumeeffect.h"

namespace pure3d
{
	namespace extensions
	{
		namespace proto
		{
			// FUNCTION: ENGINE 0x10724AF0
			ConsumeEffect::SharedData::SharedData() : RefCounted(NO_BARRIER)
			{
			}

			// FUNCTION: ENGINE 0x10725180
			void ConsumeEffect::SetTarget(Entity* target)
			{
			}

			// FUNCTION: ENGINE 0x10725190
			void ConsumeEffect::Unknown5()
			{
			}

			// FUNCTION: ENGINE 0x10721490
			bool ConsumeEffect::IsSupported(Animation* animation)
			{
				return false;
			}

			// FUNCTION: ENGINE 0x10726270
			void ConsumeEffect2::SetTarget(Entity* target)
			{
			}

			// FUNCTION: ENGINE 0x10726280
			void ConsumeEffect2::Unknown5()
			{
			}

			// FUNCTION: ENGINE 0x10721360
			bool ConsumeEffect2::IsSupported(Animation* animation)
			{
				return false;
			}

			// FUNCTION: ENGINE 0x10721880
			void Unknown10721880()
			{
			}

			// FUNCTION: ENGINE 0x107218F0
			void Unknown107218F0()
			{
			}

			// FUNCTION: ENGINE 0x10721960
			void Unknown10721960()
			{
			}

			// FUNCTION: ENGINE 0x107219D0
			void Unknown107219D0()
			{
			}

			// FUNCTION: ENGINE 0x10721A40
			void Unknown10721A40()
			{
			}

			// FUNCTION: ENGINE 0x10721AC0
			void Unknown10721AC0()
			{
			}

			// FUNCTION: ENGINE 0x10721B50
			void Unknown10721B50()
			{
			}

			// FUNCTION: ENGINE 0x10721D20
			void Unknown10721D20()
			{
			}

			// FUNCTION: ENGINE 0x10721D30
			void Unknown10721D30()
			{
			}

			// FUNCTION: ENGINE 0x10721D40
			void Unknown10721D40()
			{
			}

			// FUNCTION: ENGINE 0x10722880
			void ConsumeEffect::Unknown10722880()
			{
				unsigned char value = unknownA4 == 2 ? 0 : 0xFF;
				for (unsigned int i = 0; i < unknown60; i++)
				{
					unknown40[i] = value;
					unknown50[i] = value;
				}
			}

			// FUNCTION: ENGINE 0x10724CD0
			void ConsumeEffect::Advance(float dt, bool update)
			{
				if (update)
				{
					if (unknownA0 > 0)
					{
						Unknown10722880();
						Unknown10724600();
						unknownA0--;
						return;
					}
					if (unknown9F && unknown9E)
					{
						unknown9D = true;
						unknown9C = true;
						unknown9E = false;
					}
					if (unknown9D && !unknown9E)
					{
						if (unknown9C)
						{
							Unknown107228C0();
							Unknown10724600();
							return;
						}
						Unknown10722C80(dt);
						Unknown10724600();
					}
				}
			}

			// FUNCTION: ENGINE 0x10721D50
			void Unknown10721D50()
			{
			}
		}
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10724B10
// FUNCTION: ENGINE 0x107251A0
