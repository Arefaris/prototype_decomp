// content::PrimitiveMetaType<T>: the slots of the meta types of the numbers and flags (bool, float, int and unsigned
// int; unit 0x10060700 - 0x10065050 and 0x100713E0 - 0x10071740, the first reflected class that uses them keeps the
// copies; the file name is guessed). The vftable of the class is declared with slots of no arguments (metatype.h),
// the functions are the ones its slots lead to (primitivemetatypeimpl.h).
#include "code/content/primitivemetatypeimpl.h"

namespace content
{
	template class PrimitiveMetaTypeImpl<float>;
	template class PrimitiveMetaTypeImpl<int>;
	template class PrimitiveMetaTypeImpl<unsigned int>;
	template class PrimitiveMetaTypeImpl<bool>;

	// FUNCTION: ENGINE 0x10060E60
	bool Unknown10060E60()
	{
		return false;
	}

	// FUNCTION: ENGINE 0x10060E70
	float Unknown10060E70()
	{
		return 0.0f;
	}

	// FUNCTION: ENGINE 0x10065080
	int Unknown10065080()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x1007A900
	void Unknown1007A900()
	{
	}

	// FUNCTION: ENGINE 0x1007A910
	void Unknown1007A910()
	{
	}

	// FUNCTION: ENGINE 0x1007A970
	void Unknown1007A970()
	{
	}

	// FUNCTION: ENGINE 0x1007A980
	void Unknown1007A980()
	{
	}

	// FUNCTION: ENGINE 0x1007A9C0
	int Unknown1007A9C0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x1007A9D0
	int Unknown1007A9D0()
	{
		return 0;
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10060760
// FUNCTION: ENGINE 0x100607A0
// FUNCTION: ENGINE 0x10060850
// FUNCTION: ENGINE 0x10060880
// FUNCTION: ENGINE 0x100609E0
// FUNCTION: ENGINE 0x100609F0
// FUNCTION: ENGINE 0x10060A00
// FUNCTION: ENGINE 0x10060A20
// FUNCTION: ENGINE 0x10060A50
// FUNCTION: ENGINE 0x10060A60
// FUNCTION: ENGINE 0x10060A80
// FUNCTION: ENGINE 0x10060B20
// FUNCTION: ENGINE 0x10060B60
// FUNCTION: ENGINE 0x10060C00
// FUNCTION: ENGINE 0x10060C30
// FUNCTION: ENGINE 0x10060D80
// FUNCTION: ENGINE 0x10060D90
// FUNCTION: ENGINE 0x10060DB0
// FUNCTION: ENGINE 0x10060DD0
// FUNCTION: ENGINE 0x10060E00
// FUNCTION: ENGINE 0x10060E10
// FUNCTION: ENGINE 0x10060E30
// FUNCTION: ENGINE 0x100612E0
// FUNCTION: ENGINE 0x10061320
// FUNCTION: ENGINE 0x10061F90
// FUNCTION: ENGINE 0x10064D50
// FUNCTION: ENGINE 0x10064D90
// FUNCTION: ENGINE 0x10064E30
// FUNCTION: ENGINE 0x10064E60
// FUNCTION: ENGINE 0x10064FB0
// FUNCTION: ENGINE 0x10064FC0
// FUNCTION: ENGINE 0x10064FD0
// FUNCTION: ENGINE 0x10064FF0
// FUNCTION: ENGINE 0x10065020
// FUNCTION: ENGINE 0x10065030
// FUNCTION: ENGINE 0x10065050
// FUNCTION: ENGINE 0x100656D0
// FUNCTION: ENGINE 0x1006A520
// FUNCTION: ENGINE 0x10071440
// FUNCTION: ENGINE 0x10071480
// FUNCTION: ENGINE 0x10071520
// FUNCTION: ENGINE 0x10071550
// FUNCTION: ENGINE 0x100716A0
// FUNCTION: ENGINE 0x100716B0
// FUNCTION: ENGINE 0x100716C0
// FUNCTION: ENGINE 0x100716E0
// FUNCTION: ENGINE 0x10071710
// FUNCTION: ENGINE 0x10071720
// FUNCTION: ENGINE 0x10071740
// FUNCTION: ENGINE 0x100737A0
// FUNCTION: ENGINE 0x1007AA50

namespace content
{
	struct Unknown10060B00
	{
		void WriteValue(const void* value);

		BinaryWriter* writer;  // 0
	};

	// FUNCTION: ENGINE 0x10060B00
	void Unknown10060B00::WriteValue(const void* value)
	{
		writer->Write(value, 1, 4);
	}

	struct Unknown10064D30
	{
		void WriteValue(const void* value);

		BinaryWriter* writer;  // 0
	};

	// FUNCTION: ENGINE 0x10064D30
	void Unknown10064D30::WriteValue(const void* value)
	{
		writer->Write(value, 1, 4);
	}

	struct Unknown10071420
	{
		void WriteValue(const void* value);

		BinaryWriter* writer;  // 0
	};

	// FUNCTION: ENGINE 0x10071420
	void Unknown10071420::WriteValue(const void* value)
	{
		writer->Write(value, 1, 4);
	}

	struct Unknown1007A920
	{
		bool EqualValue(const unsigned int* other) const;

		unsigned int value;  // 0
	};

	// FUNCTION: ENGINE 0x1007A920
	bool Unknown1007A920::EqualValue(const unsigned int* other) const
	{
		return *other == value;
	}

	struct Unknown1007A940
	{
		bool EqualValue(const unsigned int* other) const;

		unsigned int value;  // 0
	};

	// FUNCTION: ENGINE 0x1007A940
	bool Unknown1007A940::EqualValue(const unsigned int* other) const
	{
		return *other == value;
	}

	struct Unknown1007A9A0
	{
		Unknown1007A9A0* SetPair(const unsigned int* first, const unsigned int* second);

		unsigned int first;  // 0
		unsigned int second;  // 4
	};

	// FUNCTION: ENGINE 0x1007A9A0
	Unknown1007A9A0* Unknown1007A9A0::SetPair(const unsigned int* newFirst, const unsigned int* newSecond)
	{
		first = *newFirst;
		second = *newSecond;
		return this;
	}
}
