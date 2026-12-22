// scaleformp3d::FlashPlayerLog (file name guessed from the class).
#include "code/scaleformp3d/flashplayerlog.h"

namespace core
{
	// 0x1063B960
	int VSNPrintfResult(char* buffer, int size, const char* format, va_list arguments);
}

// FUNCTION: ENGINE 0x109605F0
template<>
bool GFxLogBase<GFxLog>::IsVerboseAction() const
{
	return true;
}

namespace scaleformp3d
{
	// The engine writes the text into a buffer and throws it away
	// FUNCTION: ENGINE 0x109601E0
	void FlashPlayerLog::LogMessageVarg(int type, const char* format, va_list arguments)
	{
		char buffer[256];
		core::VSNPrintfResult(buffer, sizeof(buffer), format, arguments);
	}
}
