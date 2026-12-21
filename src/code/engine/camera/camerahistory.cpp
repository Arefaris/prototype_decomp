// engine::camera::CameraHistory, the records the Cinematographer shakes the camera by (another part of the unit holds the
// constructor and the records' lists; no assert path, the file name is a guess).
#include "code/engine/camera/cinematographer.h"

namespace engine
{
	namespace camera
	{
		// FUNCTION: ENGINE 0x108D51A0
		void CameraHistory::SetParameterA(float value)
		{
			Step(value, unknown680, unknown6EC);
		}

		// FUNCTION: ENGINE 0x108D51C0
		void CameraHistory::SetParameterB(float value)
		{
			Step(value, this, unknown6E8);
		}

		// FUNCTION: ENGINE 0x108D51E0
		void CameraHistory::SetParameter(float value)
		{
			SetParameterB(value);
			SetParameterA(value);
			if (value <= 0.0f)
			{
				Clear();
			}
		}
	}
}
