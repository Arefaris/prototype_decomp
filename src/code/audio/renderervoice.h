// What the audio renderer mixes (RTTI: audio::RendererVoice)
#ifndef AUDIO_RENDERERVOICE_H
#define AUDIO_RENDERERVOICE_H

namespace audio
{
	// A voice the renderer keeps in a list (vftable slot 0: the destructor, slot 1: what the renderer calls to get
	// the voice's samples). Names are guesses.
	class RendererVoice
	{
	public:
		virtual ~RendererVoice();
		virtual void Render() = 0;
		// 0x105C5170: links the voice into the renderer's list (once)
		void Start();

		RendererVoice* next;      // 4
		RendererVoice* previous;  // 8
		bool started;             // 0xC
	};
}

#endif
