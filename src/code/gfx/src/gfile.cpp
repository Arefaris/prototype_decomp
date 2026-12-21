// GFile and GDelegatedFile of the Scaleform GFx library inside the engine DLL (the unit starting at 0x10959720; file name
// guessed).
#include "code/gfx/gfile.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

// FUNCTION: ENGINE 0x10959720
unsigned int GFile::ReadUInt32()
{
	unsigned int value = 0;
	Read((unsigned char*)&value, 4);
	return value;
}

// FUNCTION: ENGINE 0x10959740
unsigned short GFile::ReadUInt16()
{
	unsigned short value = 0;
	Read((unsigned char*)&value, 2);
	return value;
}

// FUNCTION: ENGINE 0x10959760
unsigned char GFile::ReadUByte()
{
	unsigned char value = 0;
	Read(&value, 1);
	return value;
}

// FUNCTION: ENGINE 0x10959780
void GFile::WriteUInt16(unsigned short value)
{
	Write((unsigned char*)&value, 2);
}

// FUNCTION: ENGINE 0x109597A0
void GFile::WriteUByte(unsigned char value)
{
	Write(&value, 1);
}

// FUNCTION: ENGINE 0x109597C0
// EQUIVALENT: the engine also copies the argument through the (identity) conversion into its slot; the call is the same, 0 %
void GFile::WriteSByte(char value)
{
	Write((unsigned char*)&value, 1);
}

// FUNCTION: ENGINE 0x109597E0
// EQUIVALENT: the engine also copies the argument through the (identity) conversion into its slot; the call is the same, 0 %
void GFile::WriteSInt16(short value)
{
	Write((unsigned char*)&value, 2);
}

// FUNCTION: ENGINE 0x10959800
char GFile::ReadSByte()
{
	char value = 0;
	Read((unsigned char*)&value, 1);
	return value;
}

// FUNCTION: ENGINE 0x10959820
short GFile::ReadSInt16()
{
	short value = 0;
	Read((unsigned char*)&value, 2);
	return value;
}

// FUNCTION: ENGINE 0x10959840
int GFile::ReadSInt32()
{
	int value = 0;
	Read((unsigned char*)&value, 4);
	return value;
}


GFile::~GFile()
{
}

// FUNCTION: ENGINE 0x1095BF20
GDelegatedFile::GDelegatedFile(GFile* file)
{
	if (file)
	{
		file->AddRef();
	}
	mFile = file;
}

GDelegatedFile::~GDelegatedFile()
{
	if (mFile)
	{
		mFile->Release();
	}
}

// FUNCTION: ENGINE 0x1095BF60
const char* GDelegatedFile::GetFilePath()
{
	return mFile->GetFilePath();
}

// FUNCTION: ENGINE 0x1095BF70
bool GDelegatedFile::IsValid()
{
	GFile* file = mFile;
	return file != 0 && file->IsValid();
}

// FUNCTION: ENGINE 0x1095BF90
bool GDelegatedFile::IsWritable()
{
	return mFile->IsWritable();
}

// FUNCTION: ENGINE 0x1095BFA0
int GDelegatedFile::Tell()
{
	return mFile->Tell();
}

// FUNCTION: ENGINE 0x1095BFB0
long long GDelegatedFile::LTell()
{
	return mFile->LTell();
}

// FUNCTION: ENGINE 0x1095BFC0
int GDelegatedFile::GetLength()
{
	return mFile->GetLength();
}

// FUNCTION: ENGINE 0x1095BFD0
long long GDelegatedFile::LGetLength()
{
	return mFile->LGetLength();
}

// FUNCTION: ENGINE 0x1095BFE0
int GDelegatedFile::GetErrorCode()
{
	return mFile->GetErrorCode();
}

// FUNCTION: ENGINE 0x1095BFF0
int GDelegatedFile::Write(const unsigned char* buffer, int count)
{
	return mFile->Write(buffer, count);
}

// FUNCTION: ENGINE 0x1095C000
int GDelegatedFile::Read(unsigned char* buffer, int count)
{
	return mFile->Read(buffer, count);
}

// FUNCTION: ENGINE 0x1095C010
int GDelegatedFile::SkipBytes(int count)
{
	return mFile->SkipBytes(count);
}

// FUNCTION: ENGINE 0x1095C020
int GDelegatedFile::BytesAvailable()
{
	return mFile->BytesAvailable();
}

// FUNCTION: ENGINE 0x1095C030
bool GDelegatedFile::Flush()
{
	return mFile->Flush();
}

// FUNCTION: ENGINE 0x1095C040
int GDelegatedFile::Seek(int offset, int origin)
{
	return mFile->Seek(offset, origin);
}

// FUNCTION: ENGINE 0x1095C050
long long GDelegatedFile::LSeek(long long offset, int origin)
{
	return mFile->LSeek(offset, origin);
}

// FUNCTION: ENGINE 0x1095C070
bool GDelegatedFile::ChangeSize(int size)
{
	return mFile->ChangeSize(size);
}

// FUNCTION: ENGINE 0x1095C080
int GDelegatedFile::CopyFromStream(GFile* source, int count)
{
	return mFile->CopyFromStream(source, count);
}

// FUNCTION: ENGINE 0x1095C090
bool GDelegatedFile::Close()
{
	return mFile->Close();
}

// FUNCTION: ENGINE 0x10965B10
const char* GUnopenedFile::GetFilePath()
{
	return 0;
}

// FUNCTION: ENGINE 0x10965B20
bool GUnopenedFile::IsValid()
{
	return false;
}

// FUNCTION: ENGINE 0x10965B30
bool GUnopenedFile::IsWritable()
{
	return false;
}

// FUNCTION: ENGINE 0x10965B40
int GUnopenedFile::Tell()
{
	return 0;
}

// FUNCTION: ENGINE 0x10965B50
long long GUnopenedFile::LTell()
{
	return 0;
}

// FUNCTION: ENGINE 0x10965B60
int GUnopenedFile::GetLength()
{
	return 0;
}

// FUNCTION: ENGINE 0x10965B70
long long GUnopenedFile::LGetLength()
{
	return 0;
}

// FUNCTION: ENGINE 0x10965B80
int GUnopenedFile::GetErrorCode()
{
	return 0x1001;
}

// FUNCTION: ENGINE 0x10965B90
int GUnopenedFile::Write(const unsigned char* buffer, int count)
{
	return -1;
}

// FUNCTION: ENGINE 0x10965BA0
int GUnopenedFile::Read(unsigned char* buffer, int count)
{
	return -1;
}

// FUNCTION: ENGINE 0x10965BB0
int GUnopenedFile::SkipBytes(int count)
{
	return 0;
}

// FUNCTION: ENGINE 0x10965BC0
int GUnopenedFile::BytesAvailable()
{
	return 0;
}

// FUNCTION: ENGINE 0x10965BD0
bool GUnopenedFile::Flush()
{
	return false;
}

// FUNCTION: ENGINE 0x10965BE0
int GUnopenedFile::Seek(int offset, int origin)
{
	return -1;
}

// FUNCTION: ENGINE 0x10965BF0
long long GUnopenedFile::LSeek(long long offset, int origin)
{
	return -1;
}

// FUNCTION: ENGINE 0x10965C00
bool GUnopenedFile::ChangeSize(int size)
{
	return false;
}

// FUNCTION: ENGINE 0x10965C10
int GUnopenedFile::CopyFromStream(GFile* source, int count)
{
	return -1;
}

// FUNCTION: ENGINE 0x10965C20
bool GUnopenedFile::Close()
{
	return false;
}

// FUNCTION: ENGINE 0x10965C30
bool GUnopenedFile::Unknown4C()
{
	return false;
}

// FUNCTION: ENGINE 0x1097ADD0
int Unknown1097ADD0()
{
	if (errno == 2)
	{
		return 0x1001;
	}
	int result;
	if (errno == 13 || errno == 1)
	{
		result = 0x1002;
	}
	else
	{
		result = (errno == 28) + 0x1003;
	}
	return result;
}

// FUNCTION: ENGINE 0x1097AE60
const char* GFILEFile::GetFilePath()
{
	return mPath;
}

// FUNCTION: ENGINE 0x1097AE70
bool GFILEFile::IsValid()
{
	return mValid;
}

// FUNCTION: ENGINE 0x1097AE80
bool GFILEFile::IsWritable()
{
	return IsValid() && (mFlags & 2) != 0;
}

// FUNCTION: ENGINE 0x1097AEA0
int GFILEFile::Tell()
{
	int position = ftell((FILE*)mFile);
	if (position < 0)
	{
		mError = Unknown1097ADD0();
	}
	return position;
}

// FUNCTION: ENGINE 0x1097AED0
long long GFILEFile::LTell()
{
	int position = ftell((FILE*)mFile);
	if (position < 0)
	{
		mError = Unknown1097ADD0();
	}
	return position;
}

// FUNCTION: ENGINE 0x1097AF00
int GFILEFile::GetLength()
{
	int position = Tell();
	if (position >= 0)
	{
		Seek(0, 2);
		int length = Tell();
		Seek(position, 0);
		return length;
	}
	return -1;
}

// FUNCTION: ENGINE 0x1097AF50
long long GFILEFile::LGetLength()
{
	return GetLength();
}

// FUNCTION: ENGINE 0x1097AF60
int GFILEFile::GetErrorCode()
{
	return mError;
}

// FUNCTION: ENGINE 0x1097AF70
int GFILEFile::Write(const unsigned char* buffer, int count)
{
	if (mUnknown24 != 0 && mUnknown24 != 2)
	{
		fflush((FILE*)mFile);
	}
	mUnknown24 = 2;
	int written = fwrite(buffer, 1, count, (FILE*)mFile);
	if (written < count)
	{
		mError = Unknown1097ADD0();
	}
	return written;
}

// FUNCTION: ENGINE 0x1097AFD0
int GFILEFile::Read(unsigned char* buffer, int count)
{
	if (mUnknown24 != 0 && mUnknown24 != 1)
	{
		fflush((FILE*)mFile);
	}
	mUnknown24 = 1;
	int got = fread(buffer, 1, count, (FILE*)mFile);
	if (got < count)
	{
		mError = Unknown1097ADD0();
	}
	return got;
}

// FUNCTION: ENGINE 0x1097B030
int GFILEFile::SkipBytes(int count)
{
	long long position = LTell();
	long long target = LSeek(count, 1);
	if (position != -1 && target != -1)
	{
		return (int)target - (int)position;
	}
	return -1;
}

// FUNCTION: ENGINE 0x1097B080
int GFILEFile::BytesAvailable()
{
	long long position = LTell();
	long long length = LGetLength();
	if (position != -1 && length != -1)
	{
		mError = 0;
		return (int)length - (int)position;
	}
	mError = Unknown1097ADD0();
	return 0;
}

// FUNCTION: ENGINE 0x1097B0D0
bool GFILEFile::Flush()
{
	return fflush((FILE*)mFile) == 0;
}

// FUNCTION: ENGINE 0x1097B0F0
int GFILEFile::Seek(int offset, int origin)
{
	int whence = 0;
	switch (origin)
	{
	case 1:
		whence = 1;
		goto seek;
	case 2:
		whence = 2;
		goto seek;
	case 0:
		whence = 0;
		if (offset == Tell())
		{
			return Tell();
		}
		break;
	default:
		if (offset == Tell())
		{
			return Tell();
		}
		break;
	}
seek:
	if (fseek((FILE*)mFile, offset, whence) != 0)
	{
		return -1;
	}
	return Tell();
}

// FUNCTION: ENGINE 0x1097B160
long long GFILEFile::LSeek(long long offset, int origin)
{
	return Seek((int)offset, origin);
}

// FUNCTION: ENGINE 0x1097B180
bool GFILEFile::ChangeSize(int size)
{
	mError = 0x1003;
	return false;
}

// FUNCTION: ENGINE 0x1097B190
int GFILEFile::CopyFromStream(GFile* source, int count)
{
	unsigned char buffer[0x4000];
	int total = 0;
	while (count != 0)
	{
		int chunk = count > 0x4000 ? 1 : count;
		int got = source->Read(buffer, chunk);
		int written = 0;
		if (got > 0)
		{
			written = Write(buffer, got);
		}
		total += written;
		count -= written;
		if (written < chunk)
		{
			break;
		}
	}
	return total;
}

// FUNCTION: ENGINE 0x1097B230
bool GFILEFile::Close()
{
	if (fclose((FILE*)mFile) != 0)
	{
		mError = Unknown1097ADD0();
		return false;
	}
	mValid = false;
	mFile = 0;
	mError = 0;
	return true;
}
// FUNCTION: ENGINE 0x1097AB30
GBufferedFile::~GBufferedFile()
{
	if (mFile)
	{
		FlushBuffer();
	}
	if (buffer)
	{
		GMemory::FreeAligned(buffer);
	}
	if (mFile)
	{
		mFile->Release();
	}
}

// FUNCTION: ENGINE 0x1097A6D0
void GBufferedFile::FlushBuffer()
{
	switch (mode)
	{
	case 1:
		if (bufferEnd - bufferPos > 0)
		{
			position = mFile->LSeek(bufferPos - bufferEnd, 1);
		}
		bufferEnd = 0;
		bufferPos = 0;
		break;
	case 2:
		{
			int written = mFile->Write(buffer, bufferPos);
			position += written;
			bufferPos = 0;
		}
		break;
	}
}
// FUNCTION: ENGINE 0x1097AB70
bool GBufferedFile::SetBufferMode(int newMode)
{
	if (buffer == 0)
	{
		return false;
	}
	if (newMode != mode)
	{
		FlushBuffer();
	}
	if (newMode == 2)
	{
		if (mFile == 0 || !mFile->IsWritable())
		{
			return false;
		}
	}
	mode = newMode;
	bufferPos = 0;
	bufferEnd = 0;
	return true;
}

// FUNCTION: ENGINE 0x1097A780
int GBufferedFile::Tell()
{
	if (mode == 1)
	{
		return (int)position - bufferEnd + bufferPos;
	}
	int result = mFile->Tell();
	if (result != -1)
	{
		switch (mode)
		{
		case 1:
			result += bufferPos - bufferEnd;
			break;
		case 2:
			result += bufferPos;
			break;
		}
	}
	return result;
}
// FUNCTION: ENGINE 0x1097A820
int GBufferedFile::GetLength()
{
	int result = mFile->GetLength();
	if (result != -1 && mode == 2)
	{
		int current = mFile->Tell() + bufferPos;
		if (current > result)
		{
			result = current;
		}
	}
	return result;
}
// FUNCTION: ENGINE 0x1097ABD0
int GBufferedFile::Write(const unsigned char* data, int count)
{
	if (mode != 2)
	{
		if (!SetBufferMode(2))
		{
			int written = mFile->Write(data, count);
			if (written > 0)
			{
				position += written;
			}
			return written;
		}
	}
	if (0x1FF8 - bufferPos < count)
	{
		FlushBuffer();
		if (count > 0x1000)
		{
			int written = mFile->Write(data, count);
			if (written > 0)
			{
				position += written;
			}
			return written;
		}
	}
	memcpy(buffer + bufferPos, data, count);
	bufferPos += count;
	return count;
}
// FUNCTION: ENGINE 0x1097A910
int GBufferedFile::BytesAvailable()
{
	int available = mFile->BytesAvailable();
	switch (mode)
	{
	case 1:
		available += bufferEnd - bufferPos;
		break;
	case 2:
		available -= bufferPos;
		if (available < 0)
		{
			return 0;
		}
		break;
	}
	return available;
}

// FUNCTION: ENGINE 0x1097A940
bool GBufferedFile::Flush()
{
	FlushBuffer();
	return mFile->Flush();
}
// FUNCTION: ENGINE 0x1097AAE0
bool GBufferedFile::ChangeSize(int size)
{
	FlushBuffer();
	return mFile->ChangeSize(size);
}

// FUNCTION: ENGINE 0x1097A570
int GBufferedFile::CopyFromStream(GFile* source, int count)
{
	unsigned char data[0x4000];
	int total = 0;
	while (count != 0)
	{
		int chunk = count > 0x4000 ? 1 : count;
		int got = source->Read(data, chunk);
		int written = 0;
		if (got > 0)
		{
			written = Write(data, got);
		}
		total += written;
		count -= written;
		if (written < chunk)
		{
			break;
		}
	}
	return total;
}

// FUNCTION: ENGINE 0x1097AB00
bool GBufferedFile::Close()
{
	switch (mode)
	{
	case 1:
		mode = 0;
		break;
	case 2:
		FlushBuffer();
		break;
	}
	return mFile->Close();
}
