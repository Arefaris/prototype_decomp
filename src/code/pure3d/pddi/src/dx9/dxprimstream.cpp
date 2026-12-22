// pure3d::dxPrimStream, the Direct3D 9 primitive stream of the pddi layer (unit around 0x1062AA90; the file name is
// guessed, no assert path survives).
#include <new>

#include "code/pure3d/pddi/dx9/dxcontext.h"
#include "code/pure3d/pddi/dx9/dxprimstream.h"
#include "code/pure3d/pddi/dx9/dxdevicestate.h"
#include "code/pure3d/pddi/vertexdeclaration.h"

namespace pure3d
{
	// The device control extension and the render counters extension (RTTI pure3d::pddiExtDX9Control and
	// pure3d::pddiExtRenderCounters, eight slots each) and their Direct3D 9 forms (method names guessed)
	class pddiExtDX9Control : public pddiExtension
	{
	public:
		virtual bool Slot1() = 0;
		virtual bool Slot2() = 0;
		virtual void Slot3() = 0;
		virtual void Slot4(unsigned int flags, unsigned int colour, float z, unsigned int stencil, const int* rect) = 0;
		virtual bool Slot5(int first, int second, int third, int fourth, int fifth) = 0;
		virtual void Slot6() = 0;
		virtual bool Slot7() = 0;
	};

	class dxExtDX9Control : public pddiExtDX9Control
	{
	public:
		virtual bool Slot1();
		virtual bool Slot2();
		virtual void Slot3();  // 0x1062BD70
		virtual void Slot4(unsigned int flags, unsigned int colour, float z, unsigned int stencil, const int* rect);  // 0x1062BDE0
		virtual bool Slot5(int first, int second, int third, int fourth, int fifth);  // 0x1062BDB0
		virtual void Slot6();
		virtual bool Slot7();  // 0x1062BE20

		bool unknown4;
		bool unknown5;
	};

	class pddiExtRenderCounters : public pddiExtension
	{
	public:
		virtual int Slot1() = 0;
		virtual int Slot2() = 0;
		virtual int Slot3() = 0;
		virtual int Slot4() = 0;
		virtual int Slot5() = 0;
		virtual int Slot6() = 0;
		virtual int Slot7() = 0;
	};

	class dxExtRenderCounters : public pddiExtRenderCounters
	{
	public:
		virtual int Slot1();
		virtual int Slot2();  // 0x10626AE0
		virtual int Slot3();  // 0x10626AF0
		virtual int Slot4();
		virtual int Slot5();
		virtual int Slot6();
		virtual int Slot7();
	};

	// 0x10627380 (not reconstructed)
	void* Unknown10627380(int first, int second, int third, int fourth, int fifth);

	// 0x110BC3B8 / 0x110BC3B4: how many vertex buffers the stream keeps and how many bytes each holds
	extern int gStreamBufferCount;
	extern unsigned int gStreamBufferLength;
	// 0x110BC3A0: a value per primitive type of a draw (name guess)
	extern int gPrimitiveValues[5];
	void Unknown1062B7B0(int format, int* declaration, int* unknown);

	// FUNCTION: ENGINE 0x1062AA90
	dxPrimStream::dxPrimStream(unsigned int bufferLength)
	{
		length = bufferLength;
		unknown138 = false;
		unknown20 = 0;
		unknown4 = 0;
		unknown8 = 0;
		unknownC = 0;
		unknown14 = 0;
		unknown18 = 0;
		unknown134 = 0;
		slot = 0;
		buffers = new IDirect3DVertexBuffer9*[gStreamBufferCount];
		IDirect3DDevice9* device = gD3DDevice;
		for (int i = 0; i < gStreamBufferCount; i++)
		{
			device->lpVtbl->CreateVertexBuffer(device, gStreamBufferLength, 8, 0, D3DPOOL_MANAGED, &buffers[i], 0);
		}
		current = buffers[slot];
		unknown140 = 0;
	}

	// FUNCTION: ENGINE 0x1062A760
	dxTechniques* dxShader::GetTechniques()
	{
		return (dxTechniques*)shaderTemplate;
	}

	// FUNCTION: ENGINE 0x1062BC80
	int dxExtRenderCounters::Slot1()
	{
		return gVertexDeclarationManager->unknown14;
	}

	// FUNCTION: ENGINE 0x1062BCB0
	int dxExtRenderCounters::Slot4()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x1062AE10
	int dxExtRenderCounters::Slot5()
	{
		return gTextureSlotCache->changes;
	}

	// FUNCTION: ENGINE 0x1062BCD0
	int dxExtRenderCounters::Slot6()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x1062BCE0
	int dxExtRenderCounters::Slot7()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x1062BD30
	bool dxExtDX9Control::Slot1()
	{
		return unknown4;
	}

	// FUNCTION: ENGINE 0x1062BD40
	bool dxExtDX9Control::Slot2()
	{
		return unknown5;
	}

	// FUNCTION: ENGINE 0x1062BDB0
	bool dxExtDX9Control::Slot5(int first, int second, int third, int fourth, int fifth)
	{
		void* result = Unknown10627380(first, second != 0, third, fourth, fifth);
		if (result != 0)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x1062BDE0
	void dxExtDX9Control::Slot4(unsigned int flags, unsigned int colour, float z, unsigned int stencil, const int* rect)
	{
		gContext->Unknown1061F8B0(flags, colour, z, stencil, rect);
	}

	// FUNCTION: ENGINE 0x1062BE10
	void dxExtDX9Control::Slot6()
	{
		gContext->Unknown10622980();
	}

	// FUNCTION: ENGINE 0x1062BE50
	int pddiExtMemoryImager::Slot2(int argument0, int argument1, int argument2)
	{
		return 0;
	}



	// FUNCTION: ENGINE 0x1062A8F0
	void dxDrawTracker::Unknown1062A8F0(int a, int b, int vertexCount)
	{
		count = vertexCount;
		format = b;
		Unknown1062B7B0(b, &unknown134, reinterpret_cast<int*>(&stride));
		unknown148 = (b & 0x20) ? 1 : ((b & 0x4000) ? ((static_cast<unsigned int>(b) >> 15) & 7) : 0);
		unknown14C = b & 0xF;
		unknown1C = static_cast<int>(gStreamBufferLength / stride) / 6 * 6;
		int type;
		switch (a)
		{
		case 1:
			type = 5;
			break;
		case 2:
			type = 2;
			break;
		case 3:
			type = 3;
			break;
		case 4:
			type = 1;
			break;
		case 0:
			type = 4;
			break;
		default:
			type = 4;
			break;
		}
		primitiveType = type;
		format = b;
		unknown24 = gPrimitiveValues[a];
		unknown20 = 0;
		Slot0(0);
		counters->draws += 1.0f;
	}

	// FUNCTION: ENGINE 0x1062AA00
	void dxDrawTracker::Unknown1062AA00()
	{
		Slot1();
		unknown134 = 0;
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x1062A890
