// code/engine/render/letterboxrenderpass.cpp (file name is a guess, see the header): the letterbox the renderer draws
// the frame's bars with, together with the two debug managers whose trivial constructors this unit is the first to
// need.
#include "code/engine/render/letterboxrenderpass.h"
#include "code/engine/render/async/canvas.h"
#include "code/engine/render/fadehelper.h"
#include "code/pure3d/context.h"

namespace engine
{
	namespace render
	{
		// FUNCTION: ENGINE 0x108BC810
		void Letterbox::SetEnabled(bool enabled)
		{
			mEnabled = enabled;
		}

		// FUNCTION: ENGINE 0x108BCB30
		float Letterbox::GetAspectRatio() const
		{
			return gDisplay->GetAspectRatio();
		}

		// FUNCTION: ENGINE 0x108BCA00
		void Canvas::Unknown108BCA00(bool value)
		{
		}

		// FUNCTION: ENGINE 0x108BCB00
		void Canvas::Unknown108BCB00(bool a, float b, bool c, float d)
		{
			if (unknown2C != 0)
			{
				unknown2C->Stop(a, b, c, d);
			}
		}

		// FUNCTION: ENGINE 0x108BCAC0
		void Canvas::Unknown108BCAC0(float a, bool b, float c, bool d, float e)
		{
			if (unknown2C != 0)
			{
				unknown2C->Start(a, b, c, d, e);
			}
		}

		// FUNCTION: ENGINE 0x108BCA80
		// NONMATCHING: the bar flag is combined with the argument in another order; best 67.9 %
#ifdef NONMATCHING
		void Canvas::Unknown108BCA80(bool a, float b, bool c, float d, bool e)
		{
			unknown30->unknownC = (unknown30->unknown0 != 0) & e;
			unknown30->Stop(a, b, c, d);
		}
#endif

		// FUNCTION: ENGINE 0x108BCA10
		void Canvas::Unknown108BCA10(float a, bool b, float c, bool d, float e, bool f, bool g)
		{
			if (f)
			{
				unknown30->unknown0 = 0xff;
				unknown30->unknown4 = 0xff;
				unknown30->unknown8 = 0xff;
				unknown30->unknownC = g;
			}
			else
			{
				unknown30->unknown0 = 0;
				unknown30->unknown4 = 0;
				unknown30->unknown8 = 0;
				unknown30->unknownC = false;
			}
			unknown30->Start(a, b, c, d, e);
		}

		// FUNCTION: ENGINE 0x108BCE10
		void Canvas::SetCurrentContext(core::Name<core::CaseSensitiveKey> name)
		{
			pure3d::context->SetCurrentContext(name.GetHash());
		}

		// FUNCTION: ENGINE 0x108BCE40
		void Canvas::Unknown108BCE40(core::Name<core::CaseSensitiveKey> name, bool value)
		{
			if (parameters != 0)
			{
				parameters->SetBool(&name, value);
			}
		}

		// FUNCTION: ENGINE 0x108BC820
		void Unknown108BC820()
		{
		}

		// FUNCTION: ENGINE 0x108BC8A0
		void Unknown108BC8A0()
		{
		}
	}
}

namespace debugoverlay
{
	// FUNCTION: ENGINE 0x108BCDE0
	DebugSelectionManager::DebugSelectionManager()
	{
	}
}

// Kept copies (template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x108BC8C0
