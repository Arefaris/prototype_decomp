// pure3d::RenderOptions: the switches of a render (see the header). The file name is a guess.
#include <string.h>

#include "code/core/name.h"
#include "code/engine/display.h"
#include "code/pure3d/context.h"
#include "code/pure3d/parameterhandler.h"
#include "code/pure3d/renderoptions.h"

namespace pure3d
{
	// FUNCTION: ENGINE 0x1074DF40
	RenderOptions::RenderOptions()
	{
		enableLightsLOD = 0;
		enableShaderSorting = 0;
		showDebugLights = 0;
		showDebugLightsLOD = 0;
		showLightBoundingSphere = 0;
		showDebugOverlays = 1;
		showDebugPose = 0;
		showDrawableAABB = 0;
		showDrawableBoundingSphere = 0;
		showNormals = 0;
		showPrimitiveAABB = 0;
		showPrimitiveBoundingSphere = 0;
		showWireframeOverlay = 0;
		useDebugLights = 0;
		isInCapturePass = 0;
		enableOcclusionQueryConditionalRendering = 0;
		enableShaderLOD = 0;
	}

	// FUNCTION: ENGINE 0x1074DD30
	void RenderOptions::SetEnableLightsLOD(bool value)
	{
		enableLightsLOD = value;
	}

	// FUNCTION: ENGINE 0x1074DD40
	void RenderOptions::SetEnableShaderSorting(bool value)
	{
		enableShaderSorting = value;
	}

	// FUNCTION: ENGINE 0x1074DD60
	void RenderOptions::SetShowDebugLights(bool value)
	{
		showDebugLights = value;
	}

	// FUNCTION: ENGINE 0x1074DD80
	void RenderOptions::SetShowDebugLightsLOD(bool value)
	{
		showDebugLightsLOD = value;
	}

	// FUNCTION: ENGINE 0x1074DDA0
	void RenderOptions::SetShowLightBoundingSphere(bool value)
	{
		showLightBoundingSphere = value;
	}

	// FUNCTION: ENGINE 0x1074DDC0
	void RenderOptions::SetShowDebugOverlays(bool value)
	{
		showDebugOverlays = value;
	}

	// FUNCTION: ENGINE 0x1074DDE0
	void RenderOptions::SetShowDebugPose(bool value)
	{
		showDebugPose = value;
	}

	// FUNCTION: ENGINE 0x1074DE00
	void RenderOptions::SetShowDrawableAABB(bool value)
	{
		showDrawableAABB = value;
	}

	// FUNCTION: ENGINE 0x1074DE20
	void RenderOptions::SetShowDrawableBoundingSphere(bool value)
	{
		showDrawableBoundingSphere = value;
	}

	// FUNCTION: ENGINE 0x1074DE40
	void RenderOptions::SetShowNormals(bool value)
	{
		showNormals = value;
	}

	// FUNCTION: ENGINE 0x1074DE60
	void RenderOptions::SetShowPrimitiveAABB(bool value)
	{
		showPrimitiveAABB = value;
	}

	// FUNCTION: ENGINE 0x1074DE80
	void RenderOptions::SetShowPrimitiveBoundingSphere(bool value)
	{
		showPrimitiveBoundingSphere = value;
	}

	// FUNCTION: ENGINE 0x1074DEA0
	void RenderOptions::SetShowWireframeOverlay(bool value)
	{
		showWireframeOverlay = value;
	}

	// FUNCTION: ENGINE 0x1074DEC0
	void RenderOptions::SetUseDebugLights(bool value)
	{
		useDebugLights = value;
	}

	// FUNCTION: ENGINE 0x1074DEE0
	void RenderOptions::SetIsInCapturePass(bool value)
	{
		isInCapturePass = value;
	}

	// FUNCTION: ENGINE 0x1074DF00
	void RenderOptions::SetEnableOcclusionQueryConditionalRendering(bool value)
	{
		enableOcclusionQueryConditionalRendering = value;
	}

	// FUNCTION: ENGINE 0x1074DF20
	void RenderOptions::SetEnableShaderLOD(bool value)
	{
		enableShaderLOD = value;
	}

	// The parameters of a render (the engine's pure3d::RenderParams, 0x88 bytes; context.h calls the class
	// TargetParams)

	// FUNCTION: ENGINE 0x1074E540
	// NONMATCHING: the engine stores the vftable before it loads the address of the options (86.1 %)
#ifdef NONMATCHING
	TargetParams::TargetParams() : unknown4(0), unknown8(0), unknownC(0), colour(0), depth(0)
	{
		width = engine::gDisplay->GetWidth();
		height = engine::gDisplay->GetUnknown8();
	}
#endif

	// FUNCTION: ENGINE 0x1074E590
	TargetParams::~TargetParams()
	{
	}

	// FUNCTION: ENGINE 0x1074E5A0
	// NONMATCHING: the engine stores the vftable before it loads the address of the options (88.5 %)
#ifdef NONMATCHING
	TargetParams::TargetParams(const TargetParams* source) : colour(0), depth(0)
	{
		memcpy(this, source, sizeof(TargetParams));
	}
#endif

	// FUNCTION: ENGINE 0x1074E8F0
	ParameterHandler<RenderOptions>* RenderOptions::CreateParameterHandler()
	{
		ParameterHandler<RenderOptions>* handler = new ParameterHandler<RenderOptions>();
		handler->object = this;
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("EnableLightsLOD", 1), &RenderOptions::SetEnableLightsLOD, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("EnableShaderSorting", 1), &RenderOptions::SetEnableShaderSorting, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowDebugLights", 1), &RenderOptions::SetShowDebugLights, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowDebugLightsLOD", 1), &RenderOptions::SetShowDebugLightsLOD, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowLightBoundingSphere", 1), &RenderOptions::SetShowLightBoundingSphere, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowDebugOverlays", 1), &RenderOptions::SetShowDebugOverlays, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowDebugPose", 1), &RenderOptions::SetShowDebugPose, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowDrawableAABB", 1), &RenderOptions::SetShowDrawableAABB, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowDrawableBoundingSphere", 1), &RenderOptions::SetShowDrawableBoundingSphere, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowNormals", 1), &RenderOptions::SetShowNormals, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowPrimitiveAABB", 1), &RenderOptions::SetShowPrimitiveAABB, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowPrimitiveBoundingSphere", 1), &RenderOptions::SetShowPrimitiveBoundingSphere, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("ShowWireframeOverlay", 1), &RenderOptions::SetShowWireframeOverlay, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("UseDebugLights", 1), &RenderOptions::SetUseDebugLights, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("IsInCapturePass", 1), &RenderOptions::SetIsInCapturePass, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("EnableOcclusionQueryConditionalRendering", 1), &RenderOptions::SetEnableOcclusionQueryConditionalRendering, 0);
		handler->AddBool(&core::Name<core::CaseSensitiveKey>("EnableShaderLOD", 1), &RenderOptions::SetEnableShaderLOD, 0);
		return handler;
	}

	// FUNCTION: ENGINE 0x1074DF90
	void Unknown1074DF90()
	{
	}

	// FUNCTION: ENGINE 0x1074E050
	void Unknown1074E050()
	{
	}

	// FUNCTION: ENGINE 0x1074E060
	void Unknown1074E060()
	{
	}

	// FUNCTION: ENGINE 0x1074E070
	void Unknown1074E070()
	{
	}

	// FUNCTION: ENGINE 0x1074E120
	void Unknown1074E120()
	{
	}
}

// ---- the instances of the parameter handler ----

	// FUNCTION: ENGINE 0x1074DFC0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Pair::Pair(const core::Name<core::CaseSensitiveKey>&, const pure3d::ParameterHandler<pure3d::RenderOptions>::Entry&);

	// FUNCTION: ENGINE 0x1074DFA0
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Iterator::operator!=(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Iterator&) const;

	// FUNCTION: ENGINE 0x1074DFF0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Pair& container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Iterator::operator*() const;

	// FUNCTION: ENGINE 0x1074E000
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Pair::Pair(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1074DF80
	template void pure3d::ParameterHandler<pure3d::RenderOptions>::SetObject(pure3d::RenderOptions*);

	// FUNCTION: ENGINE 0x1074E130
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Map(pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator);

	// FUNCTION: ENGINE 0x1074E140
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Pair* container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Iterator::operator->() const;

	// FUNCTION: ENGINE 0x1074E170
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::MapNode::MapNode(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1074E150
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Iterator::Iterator(container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::MapNode*, container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>*);

	// FUNCTION: ENGINE 0x1074E2B0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::End();

	// FUNCTION: ENGINE 0x1074E2D0
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::CompareNodes(const container::TreeBase::Node*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x1074E310
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::CompareKey(const void*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x1074E430
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Insert(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1074E4A0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Find(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x1074E4D0
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::DeleteNode(container::TreeBase::Node*, void*);

	// FUNCTION: ENGINE 0x1074E630
	template pure3d::ParameterHandler<pure3d::RenderOptions>::Entry& pure3d::ParameterHandler<pure3d::RenderOptions>::EntryMap::At(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x1074E6B0
	template bool pure3d::ParameterHandler<pure3d::RenderOptions>::SetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool);

	// FUNCTION: ENGINE 0x1074E710
	template bool pure3d::ParameterHandler<pure3d::RenderOptions>::GetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool*);

	// FUNCTION: ENGINE 0x1074E6A0
	template void container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::Clear();

	// FUNCTION: ENGINE 0x1074E820
	template void pure3d::ParameterHandler<pure3d::RenderOptions>::AddBool(const core::Name<core::CaseSensitiveKey>*, void (pure3d::RenderOptions::*)(bool), bool (pure3d::RenderOptions::*)());

	// FUNCTION: ENGINE 0x1074E890
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::RenderOptions>::Entry, pure3d::ParameterHandler<pure3d::RenderOptions>::EntryAllocator>::~Map();

	// FUNCTION: ENGINE 0x1074E8A0
	template pure3d::ParameterHandler<pure3d::RenderOptions>::ParameterHandler();

	// FUNCTION: ENGINE 0x1074E8D0
	template pure3d::ParameterHandler<pure3d::RenderOptions>::~ParameterHandler();

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x1074EB50
// FUNCTION: ENGINE 0x1074E7E0

namespace pure3d
{
	// FUNCTION: ENGINE 0x1074E220
	int CompareParameter(const void* key, const container::TreeBase::Node* node)
	{
		const ParameterTree::ParameterName& name = *(const ParameterTree::ParameterName*)key;
		const ParameterTree::ParameterName& nodeName = ((const ParameterHandlerTypeless::Node*)node)->name;
		if (name < nodeName)
		{
			return -1;
		}
		return nodeName < name ? 1 : 0;
	}
}
