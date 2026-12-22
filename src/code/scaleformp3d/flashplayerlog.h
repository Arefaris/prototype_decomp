// scaleformp3d::FlashPlayerLog (RTTI name; derives from GFxLog): where the Flash player writes what it says.
#ifndef SCALEFORMP3D_FLASHPLAYERLOG_H
#define SCALEFORMP3D_FLASHPLAYERLOG_H

#include "code/gfx/gfxloader.h"

namespace scaleformp3d
{
	class FlashPlayerLog : public GFxLog
	{
	public:
		virtual void LogMessageVarg(int type, const char* format, va_list arguments);
	};
}

#endif
