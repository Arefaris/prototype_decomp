// The audio file entity of the content (0x10AB64C0 - 0x10AB7000).
#include "code/audio/drivers.h"
#include "code/core/hash.h"
#include "code/om/metaenum.h"

namespace audio
{
	// 0x10AB6B10 (name guessed): the description of the formats of the audio files
	void CreateAudioFileTypeType(const om::ClassName& name);

	// FUNCTION: ENGINE 0x10AB6B10
	void CreateAudioFileTypeType(const om::ClassName& name)
	{
		om::MetaTypeBase* type = om::FindMetaType(typeid(AudioFileType));
		if (type == 0)
		{
			type = new om::MetaEnum<AudioFileType>(name);
		}
		om::ThreadSafeRefCount::AddRef(&type->count);
	}

	// FUNCTION: ENGINE 0x10AB7110
	void RegisterAudioFile()
	{
		new om::EntityType<AudioFile>("AudioFile", 0x40, 8, 2);
		om::FindEntityType(typeid(AudioFile))->registered = false;
		{
			om::String text("AudioFileType", false);
			CreateAudioFileTypeType(om::ClassName(core::Hash64(text.GetText(), 0)));
		}
		{
			om::String text("AudioFileType_Clip", true);
			om::ClassName valueName(core::Hash64(text.GetText(), 0));
			om::MetaEnumBase* type = static_cast<om::MetaEnumBase*>(om::FindMetaType(typeid(AudioFileType)));
			type->AddValue(valueName, 0);
		}
		{
			om::String text("AudioFileType_Stream", true);
			om::ClassName valueName(core::Hash64(text.GetText(), 0));
			om::MetaEnumBase* type = static_cast<om::MetaEnumBase*>(om::FindMetaType(typeid(AudioFileType)));
			type->AddValue(valueName, 1);
		}
		{
			om::String text("AudioFileType_ClipStream", true);
			om::ClassName valueName(core::Hash64(text.GetText(), 0));
			om::MetaEnumBase* type = static_cast<om::MetaEnumBase*>(om::FindMetaType(typeid(AudioFileType)));
			type->AddValue(valueName, 2);
		}
	}

	// FUNCTION: ENGINE 0x10AB67F0
	AudioFile::AudioFile(const om::ClassName& newName) :
		Entity(newName),
		fileType(static_cast<AudioFileType>(3))
	{
	}

	// FUNCTION: ENGINE 0x10AB64C0
	bool AudioFile::Slot3(void* argument)
	{
		return false;
	}

	// FUNCTION: ENGINE 0x10AB64D0
	void AudioFile::Slot4(void* argument)
	{
	}

	// FUNCTION: ENGINE 0x10AB64E0
	bool AudioFile::Slot5(void* argument)
	{
		return false;
	}

	// FUNCTION: ENGINE 0x10AB64F0
	bool AudioFile::Slot7(void* argument)
	{
		return false;
	}

	// FUNCTION: ENGINE 0x10AB6850
	om::EntityTypeBase* AudioFile::GetEntityType()
	{
		return om::FindEntityType(typeid(AudioFile));
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10AB67C0
// FUNCTION: ENGINE 0x10AB6830
// FUNCTION: ENGINE 0x10AB6C70
// FUNCTION: ENGINE 0x10AB6D90
// FUNCTION: ENGINE 0x10AB6FD0
