// The audio renderer (RTTI: audio::Renderer, the interface of audio::RendererImpl). Only what the reflection
// templates need so far.
#ifndef AUDIO_RENDERER_H
#define AUDIO_RENDERER_H

#include "code/om/string.h"
#include "code/om/tree.h"
#include "code/audio/rendererdrivermodel.h"

namespace audio
{
	class RendererDriver;

	// The renderer's implementation, which the renderer keeps at its first word (RTTI: audio::RendererImpl; only the
	// members the driver list uses are named)
	class RendererImpl : public RenderDriverModelHarness
	{
	public:
		// Slot 1: the value at 0x68 (name guessed)
		virtual int Slot1();

		unsigned char unknown4[0x48];
		RendererDriver* driver;  // 0x4C: the driver in use
		unsigned char unknown50[4];
		om::TreeHead drivers;  // 0x54: the drivers the renderer may use, ordered by name
		int unknown68;           // 0x68
	};

	class Renderer
	{
	public:
		// 0x105D10E0 (name guessed): the driver the renderer uses, null when there is none
		RendererDriver* GetDriver();
		// 0x105D1420 / 0x105D1D70 / 0x105D1DE0 (names guessed): the driver the renderer uses, and the drivers it may use
		void SetDriver(RendererDriver* driver);
		void AddDriverKey(char* key);
		void RemoveDriverKey(char* key);
		// 0x105D1120 / 0x105D2340 (names guessed): reads the settings of the drivers from a file, and writes them
		bool LoadSettings(const om::String& file);
		void SaveSettings(const om::String& file);
		// 0x105D1D10 / 0x105D1D30 / 0x105D1D60 (names guessed): the drivers in turn, and the driver of a name
		RendererDriver* GetFirstDriver();
		RendererDriver* GetNextDriver(RendererDriver* driver);
		RendererDriver* FindDriver(const om::String& name);
		void Unknown105D1080();
		void Unknown105D10C0(float value);
	};
	// The instance (0x11276854)
	extern Renderer* gRenderer;
}

#endif
