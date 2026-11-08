// The meter of the audio output (0x105E47C0 - 0x105E4CC5; the file name is guessed).
#include "code/audio/outputmeter.h"
#include "code/core/criticalsection.h"
#include "code/core/time.h"

namespace audio
{
	// 0x1049BF70 (another unit's copy): the greater of two numbers
	float Maximum(const float& first, const float& second);

	static OutputMeter* sOutputMeter;  // 0x112768E0

	// FUNCTION: ENGINE 0x105E47C0
	OutputMeter::OutputMeter()
	{
		startTime = 0;
		core::CriticalSectionInit(section);
		locked = false;
		unsigned int now = static_cast<unsigned int>(core::GetMicroseconds());
		unknownE8 = false;
		for (int i = 0; i < 8; i++)
		{
			heldTime[i] = now;
		}
		for (int i = 0; i < 8; i++)
		{
			peak[i] = 0.0f;
			held[i] = 0.0f;
		}
		firstWord = 0;
		historyIndex = 0;
		unknownE9 = false;
		sOutputMeter = this;
	}

	// FUNCTION: ENGINE 0x105E4880
	OutputMeter::~OutputMeter()
	{
		sOutputMeter = 0;
		core::CriticalSectionDelete(section);
	}

	// FUNCTION: ENGINE 0x105E48F0
	OutputMeter* OutputMeter::Get()
	{
		return sOutputMeter;
	}

	// FUNCTION: ENGINE 0x105E48A0
	void OutputMeter::Lock()
	{
		core::CriticalSectionEnter(section);
		locked = true;
	}

	// FUNCTION: ENGINE 0x105E48C0
	void OutputMeter::Unlock()
	{
		locked = false;
		core::CriticalSectionLeave(section);
	}

	// FUNCTION: ENGINE 0x105E48E0
	bool OutputMeter::IsLocked() const
	{
		return locked;
	}

	// FUNCTION: ENGINE 0x105E4900
	void OutputMeter::Restart()
	{
		startTime = static_cast<unsigned int>(core::GetMicroseconds());
	}

	// FUNCTION: ENGINE 0x105E4BD0
	float OutputMeter::GetLoad(float* peakLoad)
	{
		float highest = 0.0f;
		float total = 0.0f;
		if (peakLoad != 0)
		{
			for (int i = 0; i < 32; i++)
			{
				highest = Maximum(highest, history[i]);
				total += history[i];
			}
			*peakLoad = highest;
		}
		return total * 0.03125f;
	}

	// FUNCTION: ENGINE 0x105E4980
	// NONMATCHING: register allocation (the engine keeps the frame count in ebx and the channel index in esi without strength reduction; best 44%)
#ifdef NONMATCHING
	// 0x105D12C0 (another unit's copy): whether the first number is less than the second
	bool Less(const int& first, const int& second);

	void OutputMeter::Update(float sampleRate, unsigned int frames, float** channels)
	{
		unsigned int now = static_cast<unsigned int>(core::GetMicroseconds());
		unsigned int elapsed = now - startTime;
		if (unknownE9)
		{
			for (int channel = 0; Less(channel, 8); channel++)
			{
				float level = 0.0f;
				for (unsigned int i = 0; i < frames; i++)
				{
					float value = channels[channel][i];
					if (value < 0.0f)
					{
						value = -0.0f - value;
					}
					if (value > level)
					{
						level = value;
					}
				}
				if (level > peak[channel] || unknownE8)
				{
					peak[channel] = level;
				}
				if (level > held[channel])
				{
					held[channel] = level;
					heldTime[channel] = now;
				}
				else if (now - heldTime[channel] > 1000000)
				{
					held[channel] = level;
					heldTime[channel] = now;
				}
			}
			unknownE8 = false;
		}
		float duration = frames * 1000000.0f / sampleRate;
		float load;
		if (duration > 0.0f)
		{
			load = elapsed / duration;
		}
		else
		{
			load = 0.0f;
		}
		core::CriticalSectionEnter(section);
		history[historyIndex] = load;
		historyIndex = (historyIndex + 1) & 31;
		core::CriticalSectionLeave(section);
	}
#endif
}
