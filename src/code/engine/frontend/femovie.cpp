// The front end's Flash movies: the table of script callbacks (code/engine/frontend/femovie.cpp; the file name is a guess,
// the unit starts at 0x10872860).
#include "code/engine/frontend/femovie.h"
#include "code/core/strings.h"
#include "code/engine/frontend/frontend.h"
#include "code/core/strings.h"
#include "code/engine/system/enginememory.h"
#include "code/engine/updatecontext.h"
#include <stdarg.h>

namespace engine
{
	// A callback bound to an ActionScript function name (the front end heap holds the list)
	struct FEMovieCallbackNode
	{
		FEMovie::Callback* callback;  // +0
		int unknown;  // +4
		char name[32];  // +8
		FEMovieCallbackNode* next;  // +0x28
	};

	FEMovieCallbackNode* gFEMovieCallbacks;  // 0x113166D8

	// FUNCTION: ENGINE 0x10872860
	void FEMovie::AddCallback(const char* name, Callback* callback, int unknown)
	{
		for (FEMovieCallbackNode* node = gFEMovieCallbacks; node != 0; node = node->next)
		{
			if (core::StrCmp(node->name, name) == 0)
			{
				return;
			}
		}
		FEMovieCallbackNode* added = new (GetFrontendHeap()) FEMovieCallbackNode;
		core::StrCpy(added->name, name);
		added->unknown = unknown;
		added->callback = callback;
		added->next = gFEMovieCallbacks;
		gFEMovieCallbacks = added;
	}

	// FUNCTION: ENGINE 0x108728D0
	void FEMovie::RemoveCallback(const char* name)
	{
		FEMovieCallbackNode** link = &gFEMovieCallbacks;
		while (*link != 0)
		{
			if (core::StrCmp((*link)->name, name) == 0)
			{
				FEMovieCallbackNode* removed = *link;
				*link = removed->next;
				delete removed;
				return;
			}
			link = &(*link)->next;
		}
	}

	// The Flash movie the front end's calls go to (the render unit's object; the name is a guess)
	class FlashMovie
	{
	public:
		// 0x10885820 (name guess): calls an ActionScript function with values
		void CallFunction(const char* function, const FEMovie::Value* arguments, int count);
		// 0x10885A60 (name guess): calls an ActionScript function with a format and its arguments
		void CallASFunction(const char* function, const char* format, char* arguments);

		int handle;
	};

	class FEOverlay;

	// The front end's movie as the units that drive it see it (the object GetFrontend answers); Invoke forwards the call to
	// the Flash movie that sits at +0x2C (0x10872830, a jump into the render unit)
	class FrontendMovie
	{
	public:
		void Invoke(const char* function, const FEMovie::Value* arguments, int count);

		unsigned char unknown0[0x2C];
		FlashMovie movie;  // +0x2C
		FEOverlay* overlays;  // +0x30: linked through FEOverlay::next
	};

	// What this unit knows of an overlay of the movie (0x18 bytes, feoverlay.h)
	class FEOverlay
	{
	public:
		// 0x108E2200: makes the overlay in the movie
		FEOverlay(FrontendMovie* newMovie, const char* newName, const char* newOverlayName, unsigned int newPriority);

		char* name;  // +0
		char* overlayName;  // +4
		unsigned int priority;  // +8
		FEOverlay* next;  // +0xC
		void* callbacks;  // +0x10
		FrontendMovie* movie;  // +0x14
	};

	// The front end as the game state sees it: the name of the state it plays (name guess for the class)
	class FrontEnd
	{
	public:
		// 0x10872A60: the overlay with the names, made when there is none (null when there is one)
		FEOverlay* CreateOverlay(const char* overlay, const char* file, int priority);
		// 0x10872920: remembers the name and tells the movie to forward to it
		void Unknown10872920(const char* newName);

		int unknown0;
		int unknown4;
		char name[0x20];  // +8
		unsigned char unknown28[4];
		FlashMovie movie;  // +0x2C: the Flash movie the script calls go to
	};

	// FUNCTION: ENGINE 0x10872830
	void FrontendMovie::Invoke(const char* function, const FEMovie::Value* arguments, int count)
	{
		movie.CallFunction(function, arguments, count);
	}

	// FUNCTION: ENGINE 0x10872840
	void Unknown10872840(FrontEnd* frontEnd, const char* function, const char* format, ...)
	{
		va_list args;
		va_start(args, format);
		frontEnd->movie.CallASFunction(function, format, args);
		va_end(args);
	}

	class FrontendUpdater
	{
	public:
		// 0x10872AD0: advances the movie by the frame's time
		void Unknown10872AD0(UpdateContext context);
	};

	// FUNCTION: ENGINE 0x10872920
	void FrontEnd::Unknown10872920(const char* newName)
	{
		core::StrNCpy(name, newName, 0x20u);
		FEMovie::Value argument;
		argument.type = 4;
		argument.string = newName;
		((FrontendMovie*)this)->Invoke("AS_AutoForward", &argument, 1);
	}

	// FUNCTION: ENGINE 0x10872A60
	FEOverlay* FrontEnd::CreateOverlay(const char* overlay, const char* file, int priority)
	{
		for (FEOverlay* found = ((FrontendMovie*)this)->overlays; found != 0; found = found->next)
		{
			if (core::StrCmp(overlay, found->name) == 0 && core::StrCmp(file, found->overlayName) == 0)
			{
				return 0;
			}
		}
		return new (GetFrontendHeap()) FEOverlay((FrontendMovie*)this, overlay, file, priority);
	}

	// FUNCTION: ENGINE 0x10872AD0
	void FrontendUpdater::Unknown10872AD0(UpdateContext context)
	{
		FEMovie::Value argument;
		argument.type = 3;
		argument.number = context.dt;
		((FrontendMovie*)this)->Invoke("AS_Update", &argument, 1);
	}
}
