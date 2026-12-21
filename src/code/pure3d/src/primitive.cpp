// The primitive unit of pure3d (0x106F2D00 - 0x106F4400; file name guessed): primitive states, the render state
// backup and pure3d::PrimStream. Names are guesses.
#include "code/core/refptr.h"
#include "code/pure3d/effects/particletaskmanager.h"
#include "code/pure3d/pddi.h"
#include "code/pure3d/primitive.h"
#include "code/pure3d/primstream.h"
#include "code/pure3d/shader.h"

namespace engine
{
	namespace driving
	{
		extern const float gHalf;
	}
}

namespace pure3d
{
	// 0x1127EE4C
	extern ParticleManager* gParticleManager;

	// 0x106F3B10: the flush of the streams the context started
	void Unknown106F3B10();

	// GLOBAL: 0x1127EF74 (name guess): counts a frame the display drew
	int gDisplayFrameCount = 0;

	// FUNCTION: ENGINE 0x106F36C0
	void Unknown106F36C0()
	{
		gDisplayFrameCount += 1;
	}

	// FUNCTION: ENGINE 0x106F31D0
	void RenderStateBackup::Restore()
	{
		if (groups & 1)
		{
			context->SetCullMode(cullMode);
			context->SetFillMode(fillMode);
			context->SetColourWrite(colourWrite[0], colourWrite[1], colourWrite[2], colourWrite[3]);
			context->EnableAlphaTest(alphaTest);
			context->SetBlendMode(blend[0], blend[1], blend[2], blend[3]);
			context->EnableFog(fog);
			context->SetFogRange(fogNear, fogFar);
			context->SetAlphaRef(alphaRef);
		}
		if (groups & 2)
		{
			context->SetViewUnknown4(view4);
			context->SetViewUnknown8(view8);
			context->SetViewUnknownC(viewC);
			context->SetViewUnknown10(view10);
			context->SetViewUnknown14(view14[0], view14[1], view14[2], view14[3]);
			context->SetViewUnknown24(view24[0], view24[1], view24[2], view24[3], view24[4], view24[5]);
		}
		if (groups & 4)
		{
			context->EnableZBuffer(zBuffer);
			context->SetZCompare(zCompare);
			context->EnableZWrite(zWrite);
			context->SetZBias(zBias, zSlope);
		}
		if (groups & 8)
		{
			context->EnableStencilBuffer(stencil);
			context->SetStencilCompare(stencilCompare);
			context->SetStencilMask(stencilMask);
			context->SetStencilWriteMask(stencilWriteMask);
			context->SetStencilOp(stencilFail, stencilZFail, stencilZPass);
		}
	}

	// FUNCTION: ENGINE 0x106F3420
	// NONMATCHING: scheduling (17 %: the engine stores the dismissed word first and tests it again from memory)
#ifdef NONMATCHING
	RenderStateBackup::RenderStateBackup(pddiBaseContext* newContext, unsigned int newGroups, int newDismissed)
	{
		dismissed = newDismissed;
		context = newContext;
		groups = newGroups;
		view24[4] = 0.0f;
		view24[5] = 0.0f;
		if (dismissed == 0)
		{
			Save();
		}
	}
#endif

	// FUNCTION: ENGINE 0x106F3460
	RenderStateBackup::~RenderStateBackup()
	{
		if (dismissed == 0)
		{
			Restore();
		}
		context = 0;
	}

	// FUNCTION: ENGINE 0x106F3480
	ViewMatrixBackup::ViewMatrixBackup()
	{
		matrix = *pddi->GetUnknown10614840();
	}

	// FUNCTION: ENGINE 0x106F33F0
	ViewMatrixBackup::~ViewMatrixBackup()
	{
		pddi->SetViewMatrix(&matrix);
	}

	// FUNCTION: ENGINE 0x106F2D00
	void Unknown106F2D00()
	{
		if (gParticleManager == 0)
		{
			gParticleManager = new ParticleManager();
		}
		ParticleTaskManager* taskManager = new ParticleTaskManager();
		ParticleEntry** end = gParticleManager->entriesEnd;
		for (ParticleEntry** entry = gParticleManager->entries; entry < end; entry++)
		{
			taskManager->AddEntry(*entry);
		}
		gParticleManager->taskManager = taskManager;
	}

	// FUNCTION: ENGINE 0x106F2DB0
	void Unknown106F2DB0()
	{
		delete gParticleManager;
		gParticleManager = 0;
	}

	// FUNCTION: ENGINE 0x106F2DE0
	Primitive* PrimitiveState::GetPrimitive()
	{
		return primitive;
	}

	// FUNCTION: ENGINE 0x106F37E0
	PrimStream::PrimStream() : parameters(engine::driving::gHalf)
	{
		buffer = 0;
		written = false;
		shader = new Shader("unlit");
		shader->AddRef();
	}

	// FUNCTION: ENGINE 0x106F3C50
	PrimStream::~PrimStream()
	{
		Unknown106F3B10();
		if (shader)
		{
			shader->Release();
		}
		buffer = 0;
	}

	// FUNCTION: ENGINE 0x106F3630
	void PrimStream::End()
	{
		buffer->buffer->Unlock();
		if (written)
		{
			PrimBuffer* buffers = buffer->buffer;
			PrimDrawDesc desc(buffer->owner->format, 0, 1, &buffers, 0, count, type, 1);
			pddi->DrawPrimitive(&name, &desc, &parameters);
		}
		buffer->owner->Release();
		buffer->owner = 0;
		buffer = 0;
		written = false;
	}

	// FUNCTION: ENGINE 0x106F4100
	bool PrimStream::Begin(Shader* shader, int type, int format, int count,
		const core::Name<core::CaseInsensitiveKey32>& name, const PrimStreamParameters* parameters)
	{
		bool opened = Open(shader, type, format, count);
		if (opened)
		{
			this->name = name;
			if (parameters)
			{
				this->parameters = *parameters;
			}
		}
		return opened;
	}

	// FUNCTION: ENGINE 0x106F3520
	void Unknown106F3520()
	{
	}

	// FUNCTION: ENGINE 0x106F37B0
	void Unknown106F37B0()
	{
	}

	// FUNCTION: ENGINE 0x106F37C0
	void Unknown106F37C0()
	{
	}

	// FUNCTION: ENGINE 0x106F37D0
	void Unknown106F37D0()
	{
	}

	// FUNCTION: ENGINE 0x106F3A30
	void Unknown106F3A30()
	{
	}
}

// FUNCTION: ENGINE 0x106F3740
template void core::SafeRelease<pure3d::dxVertexBuffer>(pure3d::dxVertexBuffer*& object);

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x106F3CB0
// FUNCTION: ENGINE 0x106F2D90
