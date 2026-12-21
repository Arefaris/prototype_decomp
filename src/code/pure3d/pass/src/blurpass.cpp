// pure3d::BlurPass (unit around 0x1075D590 - 0x1075F2A0; the file name is guessed from the class). Names are guesses.
#include <new>

#include "code/core/heap.h"
#include "code/pure3d/pass/rendertargetmanager.h"
#include "code/pure3d/pddi/dx9/dxcontext.h"
#include "code/pure3d/postprocesspass.h"
#include "code/pure3d/shader.h"

namespace pure3d
{
	const char* gShaderGaussianBlur = "pp_gaussianblur";
	// 0x111B8EC0: the heap the shaders of the pass are made in (-1: the heap in use; name guessed)
	int gBlurPassHeap = -1;

	// FUNCTION: ENGINE 0x1075D590
	bool BlurPass::IsVisible()
	{
		if (GetUnknown24Bit1())
		{
			return true;
		}
		int previousHeap = -1;
		if (gBlurPassHeap != -1)
		{
			previousHeap = core::SetCurrentHeap(gBlurPassHeap);
		}
		bool ready = true;
		if (shader == 0)
		{
			ready = false;
			if (gPddiDx->Unknown1061BC00(gShaderGaussianBlur))
			{
				shader = new Shader(gShaderGaussianBlur);
				shader->AddRef();
				unknown24Bit1 = 1;
				ready = true;
			}
		}
		if (unlitShader == 0)
		{
			unlitShader = new Shader("unlit");
			unlitShader->AddRef();
		}
		if (previousHeap != -1)
		{
			core::SetCurrentHeap(previousHeap);
		}
		return ready;
	}
	// FUNCTION: ENGINE 0x1075DA00
	ParameterHandlerTypeless* BlurPass::GetParameterHandler()
	{
		return &parameters;
	}

	// FUNCTION: ENGINE 0x1075D6B0
	void BlurPass::Begin()
	{
		if (!GetUnknown24Bit1())
		{
			CallIsVisible();
		}
	}

	// FUNCTION: ENGINE 0x1075D6D0
	void BlurPass::SetUnknownE8(int value)
	{
		unknownE8 = value;
	}

	// FUNCTION: ENGINE 0x1075DB10
	void BlurPass::SetBlurSize(float value)
	{
		SetBlurKernel(value, value, value, value);
	}

	// FUNCTION: ENGINE 0x1075D660
	void BlurPass::SetTextures(Texture* first, Texture* second, Texture* third)
	{
		textureEC = first;
		textureF0 = second;
		textureF4 = third;
		textureEC->AddRef();
		textureF0->AddRef();
		textureF4->AddRef();
	}

	// FUNCTION: ENGINE 0x1075D6E0
	void BlurPass::SetBlurRatio(float value)
	{
		blurRatio = value;
	}

	// FUNCTION: ENGINE 0x1075EBD0
	void BlurPass::Render(PassContext* context)
	{
		dxTexture* source = textures[0];
		dxTexture* target = textures[4];
		if (source == 0)
		{
			source = RenderTargetManager::sSingleton->source == 0 ? RenderTargetManager::sSingleton->colours[RenderTargetManager::sSingleton->index] : RenderTargetManager::sSingleton->source;
		}
		Blur(context->width, context->height, source, target);
	}

	// FUNCTION: ENGINE 0x1075DA30
	void Unknown1075DA30()
	{
	}

	// FUNCTION: ENGINE 0x1075EB40
	void Unknown1075EB40()
	{
	}
}

// ---- the instances of the parameter handler ----

	// FUNCTION: ENGINE 0x1075DA40
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Pair::Pair(const core::Name<core::CaseSensitiveKey>&, const pure3d::ParameterHandler<pure3d::BlurPass>::Entry&);

	// FUNCTION: ENGINE 0x1075DA70
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Iterator::operator!=(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Iterator&) const;

	// FUNCTION: ENGINE 0x1075DA90
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Pair& container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Iterator::operator*() const;

	// FUNCTION: ENGINE 0x1075DAA0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Pair::Pair(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1075DA20
	template void pure3d::ParameterHandler<pure3d::BlurPass>::SetObject(pure3d::BlurPass*);

	// FUNCTION: ENGINE 0x1075EB50
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Map(pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator);

	// FUNCTION: ENGINE 0x1075EB60
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Pair* container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Iterator::operator->() const;

	// FUNCTION: ENGINE 0x1075EB70
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::MapNode::MapNode(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1075EBB0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Iterator::Iterator(container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::MapNode*, container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>*);

	// FUNCTION: ENGINE 0x1075EC30
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::End();

	// FUNCTION: ENGINE 0x1075EC50
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::CompareNodes(const container::TreeBase::Node*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x1075EC90
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::CompareKey(const void*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x1075ECD0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Insert(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1075ED40
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Find(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x1075ED70
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::DeleteNode(container::TreeBase::Node*, void*);

	// FUNCTION: ENGINE 0x1075ED80
	template pure3d::ParameterHandler<pure3d::BlurPass>::Entry& pure3d::ParameterHandler<pure3d::BlurPass>::EntryMap::At(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x1075EDF0
	template bool pure3d::ParameterHandler<pure3d::BlurPass>::SetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool);

	// FUNCTION: ENGINE 0x1075EE50
	template bool pure3d::ParameterHandler<pure3d::BlurPass>::GetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool*);

	// FUNCTION: ENGINE 0x1075EED0
	template void container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::Clear();

	// FUNCTION: ENGINE 0x1075EEE0
	template void pure3d::ParameterHandler<pure3d::BlurPass>::AddBool(const core::Name<core::CaseSensitiveKey>*, bool (pure3d::BlurPass::*)(bool), bool (pure3d::BlurPass::*)());

	// FUNCTION: ENGINE 0x1075EF90
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::BlurPass>::Entry, pure3d::ParameterHandler<pure3d::BlurPass>::EntryAllocator>::~Map();

	// FUNCTION: ENGINE 0x1075EFA0
	template pure3d::ParameterHandler<pure3d::BlurPass>::ParameterHandler();

	// FUNCTION: ENGINE 0x1075EFD0
	template pure3d::ParameterHandler<pure3d::BlurPass>::~ParameterHandler();

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x1075F060
