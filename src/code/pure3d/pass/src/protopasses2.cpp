// The small passes of the render pipeline and the constructors and destructors of the others (0x10764D20 - 0x10775000;
// the file name is a guess, the units of this range are not told apart). Names are guesses.
#include "code/pure3d/drawable.h"
#include "code/core/refptr.h"
#include "code/engine/driving/carattributes.h"
#include "code/engine/render/async/shaderparameter.h"
#include "code/math/pddicolour.h"
#include "code/pure3d/pddi.h"
#include "code/pure3d/framebufferpass.h"
#include "code/pure3d/passnames.h"
#include "code/pure3d/primitive.h"
#include "code/pure3d/protopass.h"
#include "code/pure3d/renderscheme.h"
#include "code/pure3d/scene.h"
#include "code/pure3d/shader.h"
#include "code/pure3d/shaderconstants.h"
#include "code/pure3d/view.h"

namespace pure3d
{
	// 0x11280D98: the texture constant the light decal buffer is bound to (name guessed)
	extern ConstantSlot gConstantLightDecalBuffer;

	namespace
	{
		// Binds a texture to a texture constant: the table is taken before the group is marked
		__forceinline void BindTexture(int& slot, pddiSurface* surface)
		{
			pddiBaseContext::Constants* table = pddi->constants;
			pddi->constantsDirty |= pddiBaseContext::CONSTANT_TEXTURE;
			table->SetTexture(&slot, surface);
		}
	}

	// FUNCTION: ENGINE 0x10764D20
	ProtoLightDecalPass::~ProtoLightDecalPass()
	{
	}

	// FUNCTION: ENGINE 0x10764D40
	bool ProtoLightDecalPass::IsVisible()
	{
		BindTexture(gConstantLightDecalBuffer.index, 0);
		unsigned int* constant = pddi->GetTextureConstant(gConstantLightDecalBuffer.index);
		constant[1] = (constant[1] & 0xf8444754) | 0x444454;
		constant = pddi->GetTextureConstant(gConstantLightDecalBuffer.index);
		constant[1] = (constant[1] & 0xf84047ff) | 0x404400;
		return true;
	}

	// FUNCTION: ENGINE 0x10764DC0
	void ProtoLightDecalPass::Begin()
	{
	}

	// FUNCTION: ENGINE 0x10764DD0
	ProtoLightDecalPass::ProtoLightDecalPass(const PassDesc* desc) : Pass(desc)
	{
		texture = 0;
		entries.SetBit(2);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(0xF, false);
	}

	// FUNCTION: ENGINE 0x10764E50
	void ProtoLightDecalPass::End()
	{
		core::SafeRelease(texture);
	}

	// FUNCTION: ENGINE 0x10764E60
	void ProtoLightDecalPass::SetTexture(Texture* newTexture)
	{
		core::RefAssign(texture, newTexture);
	}

	// FUNCTION: ENGINE 0x10765310
	ProtoDecalPass::~ProtoDecalPass()
	{
	}

	// FUNCTION: ENGINE 0x10765420
	void ProtoDecalPass::Begin()
	{
	}

	// FUNCTION: ENGINE 0x10765330
	bool ProtoDecalPass::IsVisible()
	{
		BindTexture(gConstantDecalColourBuffer.index, 0);
		unsigned int* constant = pddi->GetTextureConstant(gConstantDecalColourBuffer.index);
		constant[1] = (constant[1] & 0xf8444754) | 0x444454;
		constant = pddi->GetTextureConstant(gConstantDecalColourBuffer.index);
		constant[1] = (constant[1] & 0xf84047ff) | 0x404400;
		BindTexture(gConstantDecalNormalBuffer.index, 0);
		constant = pddi->GetTextureConstant(gConstantDecalNormalBuffer.index);
		constant[1] = (constant[1] & 0xf8444752) | 0x444452;
		constant = pddi->GetTextureConstant(gConstantDecalColourBuffer.index);
		constant[1] = (constant[1] & 0xf84047ff) | 0x404400;
		return true;
	}

	// FUNCTION: ENGINE 0x10765430
	ProtoDecalPass::ProtoDecalPass(const PassDesc* desc) : Pass(desc)
	{
		decalTarget = 0;
		entries.SetBit(2);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(0x10, false);
	}

	// FUNCTION: ENGINE 0x107654B0
	void ProtoDecalPass::End()
	{
		core::SafeRelease(*(Texture**)&decalTarget);
	}

	// FUNCTION: ENGINE 0x107654C0
	void ProtoDecalPass::SetTexture(Texture* texture)
	{
		core::RefAssign(*(Texture**)&decalTarget, texture);
	}

	// FUNCTION: ENGINE 0x10765C60
	LetterBoxPass::LetterBoxPass(const PassDesc* desc) : Pass(desc)
	{
	}

	// FUNCTION: ENGINE 0x10765C80
	LetterBoxPass::~LetterBoxPass()
	{
	}

	// FUNCTION: ENGINE 0x10765C90
	void LetterBoxPass::Render(PassContext* context)
	{
		RunChildren(context);
	}

	// FUNCTION: ENGINE 0x10765CE0
	RootPass::~RootPass()
	{
	}

	// FUNCTION: ENGINE 0x10765CF0
	void RootPass::Render(PassContext* context)
	{
		context->scene->Unknown10712760();
		RunChildren(context);
	}

	// FUNCTION: ENGINE 0x10765D10
	RootPass::RootPass(const RootPassConfig* config) : Pass(&PassDesc(&config->name, 1))
	{
	}

	// FUNCTION: ENGINE 0x10765DA0
	ProtoOpaquePass::~ProtoOpaquePass()
	{
	}

	// FUNCTION: ENGINE 0x10766340
	ProtoOpaquePass::ProtoOpaquePass(const PassDesc* desc) : ProtoLitPass(desc)
	{
		PassColour black = *(const PassColour*)&math::pddiColour::BLACK;
		clearColour = black.bits;
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(7, false);
		entries.AddEntry(10, true);
		entries.AddEntry(0x17, true);
		entries.AddEntry(0x24, true);
		unknown138 = entries;
		unknownB0 = entries;
		entries.AddEntry(0x20, true);
		entries.AddEntry(0x1F, true);
		unknown138.AddEntry(0x20, false);
		unknownB0.AddEntry(0x1F, false);
	}

	// FUNCTION: ENGINE 0x1076AFF0
	ProtoLitPass::ProtoLitPass(const PassDesc* desc) : Pass(desc)
	{
	}

	// FUNCTION: ENGINE 0x1076B010
	ProtoLitPass::~ProtoLitPass()
	{
	}

	// FUNCTION: ENGINE 0x1076E600
	ProtoCapturePass::ProtoCapturePass(const PassDesc* desc) : CapturePass(desc)
	{
		unknown100 = 0;
	}

	// FUNCTION: ENGINE 0x1076E630
	ProtoCapturePass::~ProtoCapturePass()
	{
	}

	// FUNCTION: ENGINE 0x1076E640
	void ProtoCapturePass::SetUnknown100(void* value)
	{
		unknown100 = value;
	}

	// FUNCTION: ENGINE 0x1076E7F0
	ProtoMidgroundZPass::ProtoMidgroundZPass(const PassDesc* desc) : Pass(desc)
	{
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(10, true);
		entries.AddEntry(0x17, false);
		entries.AddEntry(0x12, true);
		entries.AddEntry(0x11, true);
		entries.AddEntry(0x24, true);
	}

	// FUNCTION: ENGINE 0x1076E870
	ProtoMidgroundZPass::~ProtoMidgroundZPass()
	{
	}

	// FUNCTION: ENGINE 0x1076E880
	ProtoSlowZPass::ProtoSlowZPass(const PassDesc* desc, bool flag) : Pass(desc)
	{
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(7, false);
		entries.AddEntry(10, true);
		entries.AddEntry(0x17, true);
		entries.AddEntry(0x18, true);
		entries.AddEntry(0x24, true);
		if (flag)
		{
			entries.AddEntry(9, false);
		}
	}

	// FUNCTION: ENGINE 0x1076E910
	ProtoSlowZPass::~ProtoSlowZPass()
	{
	}

	// FUNCTION: ENGINE 0x1076E920
	ProtoFastZPass::~ProtoFastZPass()
	{
	}

	// FUNCTION: ENGINE 0x1076E950
	ProtoAlphaTestZPass::ProtoAlphaTestZPass(const PassDesc* desc) : Pass(desc)
	{
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(0x18, false);
		entries.AddEntry(0x24, true);
	}

	// FUNCTION: ENGINE 0x1076E9B0
	ProtoAlphaTestZPass::~ProtoAlphaTestZPass()
	{
	}

	// FUNCTION: ENGINE 0x1076E9C0
	ProtoZPass::~ProtoZPass()
	{
		delete midgroundPass;
		delete alphaTestPass;
		delete slowPass;
		delete fastPass;
		core::SafeRelease(shader);
	}

	// FUNCTION: ENGINE 0x1076F560
	ProtoFastZPass::ProtoFastZPass(const PassDesc* desc) : Pass(desc)
	{
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(7, false);
		entries.AddEntry(9, true);
		entries.AddEntry(10, true);
		entries.AddEntry(0x17, true);
		entries.AddEntry(0x18, true);
		entries.AddEntry(0x24, true);
		unknown138 = entries;
		entries.AddEntry(0x20, true);
		unknown138.AddEntry(0x20, false);
	}

	// FUNCTION: ENGINE 0x1076F620
	// NONMATCHING: the engine builds the names of the four passes in one local that the pass descriptions point at; ours builds a temporary per pass (47.9 %)
#ifdef NONMATCHING
	ProtoZPass::ProtoZPass(const PassDesc* desc) : Pass(desc)
	{
		midgroundPass = 0;
		alphaTestPass = 0;
		slowPass = 0;
		fastPass = 0;
		shader = 0;
		slowPass = new ProtoSlowZPass(&PassDesc(&core::Name<core::CaseSensitiveKey>("SlowZ", 1), 1), true);
		fastPass = new ProtoFastZPass(&PassDesc(&core::Name<core::CaseSensitiveKey>("FastZ", 1), 1));
		AddChild(fastPass, 0);
		AddChild(slowPass, 0);
		alphaTestPass = new ProtoAlphaTestZPass(&PassDesc(&core::Name<core::CaseSensitiveKey>("Prototype TestBlendZ", 1), 1));
		AddChild(alphaTestPass, 0);
		midgroundPass = new ProtoMidgroundZPass(&PassDesc(&core::Name<core::CaseSensitiveKey>("Prototype MidgroundZ", 1), 1));
		AddChild(midgroundPass, 0);
		core::RefAssign(shader, new Shader("unlit"));
	}
#endif

	// FUNCTION: ENGINE 0x1076FDD0
	ParameterHandlerTypeless* ProtoWireframePass::GetParameterHandler()
	{
		return &parameters;
	}

	// FUNCTION: ENGINE 0x10770830
	ProtoWireframePass::~ProtoWireframePass()
	{
	}

	// FUNCTION: ENGINE 0x10770890
	ProtoWireframePass::ProtoWireframePass(const PassDesc* desc) : Pass(desc)
	{
		parameters.object = this;
		parameters.AddBool(&engine::render::gParameterEnable, &ProtoWireframePass::SetParameterEnable, 0);
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(7, false);
	}

	// FUNCTION: ENGINE 0x10770940
	ProtoBloodPass::ProtoBloodPass(const PassDesc* desc) : Pass(desc)
	{
		entries.SetBit(3);
		entries.AddEntry(1, false);
		entries.AddEntry(0x14, false);
	}

	// FUNCTION: ENGINE 0x10770980
	ProtoBloodPass::~ProtoBloodPass()
	{
	}

	// FUNCTION: ENGINE 0x10770AC0
	ParameterHandlerTypeless* ProtoShaderLODDebugPass::GetParameterHandler()
	{
		return &parameters;
	}

	// FUNCTION: ENGINE 0x10771180
	ProtoShaderLODDebugPass::~ProtoShaderLODDebugPass()
	{
	}

	// FUNCTION: ENGINE 0x107711E0
	ProtoShaderLODDebugPass::ProtoShaderLODDebugPass(const PassDesc* desc) : Pass(desc)
	{
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		parameters.object = this;
		parameters.AddBool(&engine::render::gParameterEnable, &ProtoShaderLODDebugPass::SetParameterEnable, 0);
	}

	// FUNCTION: ENGINE 0x107683D0
	void ViewPass::Unknown9(const unsigned int* value)
	{
		clearColour = *(const PassColour*)value;
	}

	// FUNCTION: ENGINE 0x10768400
	void ViewPass::Unknown10(unsigned int value)
	{
		clearMask = value;
	}

	// FUNCTION: ENGINE 0x10768410
	void ViewPass::Unknown11(bool value)
	{
		unknownB8 = value;
	}

	// FUNCTION: ENGINE 0x10768420
	void ViewPass::SetWindowLeft(float value)
	{
		windowLeft = value;
	}

	// FUNCTION: ENGINE 0x10768440
	void ViewPass::SetWindowTop(float value)
	{
		windowTop = value;
	}

	// FUNCTION: ENGINE 0x10768460
	void ViewPass::SetWindowRight(float value)
	{
		windowRight = value;
	}

	// FUNCTION: ENGINE 0x10768480
	void ViewPass::SetWindowBottom(float value)
	{
		windowBottom = value;
	}

	// FUNCTION: ENGINE 0x107684A0
	void ViewPass::SetViewLevel(unsigned int value)
	{
		viewLevel = value;
	}

	// FUNCTION: ENGINE 0x107684B0
	void ViewPass::SetClearAlpha(bool value)
	{
		clearAlpha = value;
	}

	// FUNCTION: ENGINE 0x107684C0
	void ViewPass::SetAlpha(float value)
	{
		alpha = value;
	}

	// FUNCTION: ENGINE 0x107684E0
	ParameterHandlerTypeless* ViewPass::GetParameterHandler()
	{
		return &parameters;
	}

	// FUNCTION: ENGINE 0x10769640
	ViewPass::~ViewPass()
	{
		core::SafeRelease(view);
	}

	// FUNCTION: ENGINE 0x107696C0
	// EQUIVALENT: the engine loads the constant once and stores it three times, ours loads it per store; the same stores in a different order, the same calls (53.7 %)
	ViewPass::ViewPass(const ViewPassDesc* desc) : Pass(desc), clearColour(desc->clearColour), clearMask(desc->clearMask),
		unknownB8(false), view(0), windowLeft(0.0f), windowTop(0.0f), windowRight(engine::driving::gOne),
		windowBottom(engine::driving::gOne), viewLevel(desc->viewLevel), clearAlpha(false), alpha(engine::driving::gOne),
		shadowView(desc->shadowView), unknownDD(desc->unknown25)
	{
		core::RefAssign(view, new View());
		parameters.object = this;
		parameters.AddBool(&engine::render::gParameterEnable, &ViewPass::SetParameterEnable, 0);
		parameters.AddColour(&gCaptureColour, (void (ViewPass::*)(const unsigned int*))&ViewPass::Unknown9, 0);
		parameters.AddUnsigned(&gCaptureAmount, (void (ViewPass::*)(unsigned int))&ViewPass::Unknown10, 0);
		parameters.AddBool(&gParamCheckerboard, (bool (ViewPass::*)(bool))&ViewPass::Unknown11, 0);
		parameters.AddFloat(&gParamWindowLeft, &ViewPass::SetWindowLeft, (float (ViewPass::*)())0);
		parameters.AddFloat(&gParamWindowTop, &ViewPass::SetWindowTop, (float (ViewPass::*)())0);
		parameters.AddFloat(&gParamWindowRight, &ViewPass::SetWindowRight, (float (ViewPass::*)())0);
		parameters.AddFloat(&gParamWindowBottom, &ViewPass::SetWindowBottom, (float (ViewPass::*)())0);
		parameters.AddUnsigned(&gParamViewIndex, &ViewPass::SetViewLevel, 0);
		parameters.AddBool(&gParamForceDestAlpha, (bool (ViewPass::*)(bool))&ViewPass::SetClearAlpha, 0);
		parameters.AddFloat(&gParamDestAlpha, &ViewPass::SetAlpha, (float (ViewPass::*)())0);
	}

	// FUNCTION: ENGINE 0x10774570
	ProtoHUDPass::ProtoHUDPass(const PassDesc* desc) : Pass(desc)
	{
		entries.SetBit(3);
		entries.AddEntry(1, false);
		entries.AddEntry(0x15, false);
	}

	// FUNCTION: ENGINE 0x107745B0
	ProtoHUDPass::~ProtoHUDPass()
	{
	}

	// FUNCTION: ENGINE 0x107747D0
	SlowZPass::~SlowZPass()
	{
	}

	// FUNCTION: ENGINE 0x107747E0
	FastZPass::~FastZPass()
	{
	}

	// FUNCTION: ENGINE 0x10774E60
	void FastZPass::Render(PassContext* context)
	{
		PartList* list = GetParts(context->scene);
		int count = 0;
		for (DrawablePart** it = list->begin; it != list->end; it++)
		{
			batches[count++] = &(*it)->batch;
		}
		if (count != 0)
		{
			pddi->DrawBatches(batches, count);
		}
	}

	// FUNCTION: ENGINE 0x107747F0
	ZPassDesc::ZPassDesc(const core::Name<core::CaseSensitiveKey>* name) : PassDesc(name, 1)
	{
		unknown18 = 2;
		unknown1C = 1;
		unknown20 = false;
		unknown14 = 5;
	}

	// FUNCTION: ENGINE 0x10774830
	ZPass::~ZPass()
	{
		delete slowPass;
		delete fastPass;
		core::SafeRelease(shader);
	}

	// FUNCTION: ENGINE 0x10774CA0
	SlowZPass::SlowZPass(const core::Name<core::CaseSensitiveKey>* name, bool flag) : Pass(&PassDesc(name, 1))
	{
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(7, false);
		if (flag)
		{
			entries.AddEntry(9, false);
		}
	}

	// FUNCTION: ENGINE 0x10774DD0
	FastZPass::FastZPass(const core::Name<core::CaseSensitiveKey>* name) : Pass(&PassDesc(name, 1))
	{
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(7, false);
		entries.AddEntry(9, true);
	}

	// FUNCTION: ENGINE 0x107A65F0
	// EQUIVALENT: the end of the room is formed with lea into another register and stored after the begin pointer's neighbours; the same stores, the same allocation (55.1 %)
	PartPointerList::PartPointerList(unsigned int size)
	{
		begin = 0;
		end = 0;
		capacity = 0;
		if (size != 0)
		{
			unsigned int bytes = size * 4;
			begin = (DrawablePart**)operator new[](bytes);
			if (begin != 0)
			{
				capacity = (DrawablePart**)(bytes + (unsigned int)begin);
				end = begin;
				return;
			}
		}
		else
		{
			begin = 0;
		}
		end = 0;
		capacity = 0;
	}

	// FUNCTION: ENGINE 0x107A6640
	PartPointerList::~PartPointerList()
	{
		if (begin != 0)
		{
			operator delete[](begin);
		}
		capacity = 0;
		begin = 0;
		end = 0;
	}

	// FUNCTION: ENGINE 0x10767870
	ProtoShadowPass::~ProtoShadowPass()
	{
	}

	// FUNCTION: ENGINE 0x10767970
	ProtoShadowPass::ProtoShadowPass(const PassDesc* desc) : ShadowPass(desc)
	{
		unknown1B0 = false;
		entries.AddEntry(0x17, true);
		entries.AddEntry(0x20, true);
		entries.AddEntry(0x1F, true);
		entries.AddEntry(0x21, true);
		entries.AddEntry(10, true);
		entries.AddEntry(0xF, false);
		shadowEntries.AddEntry(0x18, true);
		shadowEntries.AddEntry(0x17, true);
		shadowEntries.AddEntry(10, true);
		shadowEntries.AddEntry(0x20, true);
		shadowEntries.AddEntry(0x21, true);
		shadowEntries.AddEntry(0x1F, true);
		entries.AddEntry(0x23, true);
		shadowEntries.AddEntry(0x23, true);
	}

	// FUNCTION: ENGINE 0x10765CA0
	void LetterBoxPass::Unknown10765CA0(int a0)
	{}

	// FUNCTION: ENGINE 0x10765CB0
	void LetterBoxPass::Unknown10765CB0(int a0, int a1, int a2, int a3)
	{}

	// FUNCTION: ENGINE 0x10764D30
	void Unknown10764D30()
	{
	}

	// FUNCTION: ENGINE 0x10765320
	void Unknown10765320()
	{
	}

	// FUNCTION: ENGINE 0x10768580
	void Unknown10768580()
	{
	}

	// FUNCTION: ENGINE 0x1076FDF0
	void Unknown1076FDF0()
	{
	}

	// FUNCTION: ENGINE 0x10770AE0
	void Unknown10770AE0()
	{
	}

	// FUNCTION: ENGINE 0x107714A0
	void Unknown107714A0()
	{
	}

	// FUNCTION: ENGINE 0x10771680
	void Unknown10771680()
	{
	}

	// FUNCTION: ENGINE 0x10771E90
	void Unknown10771E90()
	{
	}

	// FUNCTION: ENGINE 0x10770400
	void Unknown10770400()
	{
	}

	// FUNCTION: ENGINE 0x107683B0
	void Unknown107683B0()
	{
	}

	// FUNCTION: ENGINE 0x107683C0
	void Unknown107683C0()
	{
	}

	// FUNCTION: ENGINE 0x10768D70
	void Unknown10768D70()
	{
	}

	// FUNCTION: ENGINE 0x107698C0
	void Unknown107698C0()
	{
	}

	// FUNCTION: ENGINE 0x1076B610
	void Unknown1076B610()
	{
	}

	// FUNCTION: ENGINE 0x1076B620
	void Unknown1076B620()
	{
	}

	// FUNCTION: ENGINE 0x1076B630
	void Unknown1076B630()
	{
	}

	// FUNCTION: ENGINE 0x1076B670
	int Unknown1076B670()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x1076B680
	int Unknown1076B680()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x107A6570
	void Unknown107A6570()
	{
	}
}

// ---- the instances of the parameter handlers ----

	// FUNCTION: ENGINE 0x1076FE00
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Pair::Pair(const core::Name<core::CaseSensitiveKey>&, const pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry&);

	// FUNCTION: ENGINE 0x1076FE30
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Iterator::operator!=(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Iterator&) const;

	// FUNCTION: ENGINE 0x1076FE50
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Pair& container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Iterator::operator*() const;

	// FUNCTION: ENGINE 0x1076FE60
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Pair::Pair(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1076FDE0
	template void pure3d::ParameterHandler<pure3d::ProtoWireframePass>::SetObject(pure3d::ProtoWireframePass*);

	// FUNCTION: ENGINE 0x10770410
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Map(pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator);

	// FUNCTION: ENGINE 0x10770420
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Pair* container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Iterator::operator->() const;

	// FUNCTION: ENGINE 0x10770430
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::MapNode::MapNode(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x10770470
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Iterator::Iterator(container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::MapNode*, container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>*);

	// FUNCTION: ENGINE 0x107704B0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::End();

	// FUNCTION: ENGINE 0x107704D0
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::CompareNodes(const container::TreeBase::Node*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x10770510
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::CompareKey(const void*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x10770550
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Insert(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x107705C0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Find(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x107705F0
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::DeleteNode(container::TreeBase::Node*, void*);

	// FUNCTION: ENGINE 0x10770600
	template pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry& pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryMap::At(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x10770670
	template bool pure3d::ParameterHandler<pure3d::ProtoWireframePass>::SetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool);

	// FUNCTION: ENGINE 0x107706D0
	template bool pure3d::ParameterHandler<pure3d::ProtoWireframePass>::GetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool*);

	// FUNCTION: ENGINE 0x10770750
	template void container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::Clear();

	// FUNCTION: ENGINE 0x10770760
	template void pure3d::ParameterHandler<pure3d::ProtoWireframePass>::AddBool(const core::Name<core::CaseSensitiveKey>*, bool (pure3d::ProtoWireframePass::*)(bool), bool (pure3d::ProtoWireframePass::*)());

	// FUNCTION: ENGINE 0x107707D0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::Entry, pure3d::ParameterHandler<pure3d::ProtoWireframePass>::EntryAllocator>::~Map();

	// FUNCTION: ENGINE 0x107707E0
	template pure3d::ParameterHandler<pure3d::ProtoWireframePass>::ParameterHandler();

	// FUNCTION: ENGINE 0x10770810
	template pure3d::ParameterHandler<pure3d::ProtoWireframePass>::~ParameterHandler();

	// FUNCTION: ENGINE 0x10770AF0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Pair::Pair(const core::Name<core::CaseSensitiveKey>&, const pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry&);

	// FUNCTION: ENGINE 0x10770B20
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Iterator::operator!=(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Iterator&) const;

	// FUNCTION: ENGINE 0x10770B40
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Pair& container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Iterator::operator*() const;

	// FUNCTION: ENGINE 0x10770B50
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Pair::Pair(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x10770AD0
	template void pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::SetObject(pure3d::ProtoShaderLODDebugPass*);

	// FUNCTION: ENGINE 0x10770D60
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Map(pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator);

	// FUNCTION: ENGINE 0x10770D70
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Pair* container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Iterator::operator->() const;

	// FUNCTION: ENGINE 0x10770D80
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::MapNode::MapNode(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x10770DC0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Iterator::Iterator(container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::MapNode*, container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>*);

	// FUNCTION: ENGINE 0x10770E00
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::End();

	// FUNCTION: ENGINE 0x10770E20
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::CompareNodes(const container::TreeBase::Node*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x10770E60
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::CompareKey(const void*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x10770EA0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Insert(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x10770F10
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Find(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x10770F40
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::DeleteNode(container::TreeBase::Node*, void*);

	// FUNCTION: ENGINE 0x10770F50
	template pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry& pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryMap::At(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x10770FC0
	template bool pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::SetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool);

	// FUNCTION: ENGINE 0x10771020
	template bool pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::GetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool*);

	// FUNCTION: ENGINE 0x107710A0
	template void container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::Clear();

	// FUNCTION: ENGINE 0x107710B0
	template void pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::AddBool(const core::Name<core::CaseSensitiveKey>*, bool (pure3d::ProtoShaderLODDebugPass::*)(bool), bool (pure3d::ProtoShaderLODDebugPass::*)());

	// FUNCTION: ENGINE 0x10771120
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::Entry, pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::EntryAllocator>::~Map();

	// FUNCTION: ENGINE 0x10771130
	template pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::ParameterHandler();

	// FUNCTION: ENGINE 0x10771160
	template pure3d::ParameterHandler<pure3d::ProtoShaderLODDebugPass>::~ParameterHandler();

	// FUNCTION: ENGINE 0x10768590
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Pair::Pair(const core::Name<core::CaseSensitiveKey>&, const pure3d::ParameterHandler<pure3d::ViewPass>::Entry&);

	// FUNCTION: ENGINE 0x107685C0
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Iterator::operator!=(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Iterator&) const;

	// FUNCTION: ENGINE 0x107685E0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Pair& container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Iterator::operator*() const;

	// FUNCTION: ENGINE 0x107685F0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Pair::Pair(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x10768520
	template void pure3d::ParameterHandler<pure3d::ViewPass>::SetObject(pure3d::ViewPass*);

	// FUNCTION: ENGINE 0x10768D80
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Map(pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator);

	// FUNCTION: ENGINE 0x10768D90
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Pair* container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Iterator::operator->() const;

	// FUNCTION: ENGINE 0x10768DA0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::MapNode::MapNode(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x10768DE0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Iterator::Iterator(container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::MapNode*, container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>*);

	// FUNCTION: ENGINE 0x10768E20
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::End();

	// FUNCTION: ENGINE 0x10768E40
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::CompareNodes(const container::TreeBase::Node*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x10768E80
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::CompareKey(const void*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x10768EC0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Insert(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Pair&);

	// FUNCTION: ENGINE 0x10768F30
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Find(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x10768F60
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::DeleteNode(container::TreeBase::Node*, void*);

	// FUNCTION: ENGINE 0x10768F70
	template pure3d::ParameterHandler<pure3d::ViewPass>::Entry& pure3d::ParameterHandler<pure3d::ViewPass>::EntryMap::At(const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x10768FE0
	template bool pure3d::ParameterHandler<pure3d::ViewPass>::SetFloatAdapter(void*, const core::Name<core::CaseSensitiveKey>*, float);

	// FUNCTION: ENGINE 0x10769040
	template bool pure3d::ParameterHandler<pure3d::ViewPass>::SetUnsignedAdapter(void*, const core::Name<core::CaseSensitiveKey>*, unsigned int);

	// FUNCTION: ENGINE 0x107690A0
	template bool pure3d::ParameterHandler<pure3d::ViewPass>::SetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool);

	// FUNCTION: ENGINE 0x10769100
	template bool pure3d::ParameterHandler<pure3d::ViewPass>::SetColourAdapter(void*, const core::Name<core::CaseSensitiveKey>*, const unsigned int*);

	// FUNCTION: ENGINE 0x10769160
	template bool pure3d::ParameterHandler<pure3d::ViewPass>::GetFloatAdapter(void*, const core::Name<core::CaseSensitiveKey>*, float*);

	// FUNCTION: ENGINE 0x107691E0
	template bool pure3d::ParameterHandler<pure3d::ViewPass>::GetUnsignedAdapter(void*, const core::Name<core::CaseSensitiveKey>*, unsigned int*);

	// FUNCTION: ENGINE 0x10769260
	template bool pure3d::ParameterHandler<pure3d::ViewPass>::GetBoolAdapter(void*, const core::Name<core::CaseSensitiveKey>*, bool*);

	// FUNCTION: ENGINE 0x107692E0
	template bool pure3d::ParameterHandler<pure3d::ViewPass>::GetColourAdapter(void*, const core::Name<core::CaseSensitiveKey>*, unsigned int*);

	// FUNCTION: ENGINE 0x10769370
	template void pure3d::ParameterHandler<pure3d::ViewPass>::AddAdapters(const core::Name<core::CaseSensitiveKey>*, bool (*)(void*, const core::Name<core::CaseSensitiveKey>*, const unsigned int*), bool (*)(void*, const core::Name<core::CaseSensitiveKey>*, unsigned int*));

	// FUNCTION: ENGINE 0x107693C0
	template void pure3d::ParameterHandler<pure3d::ViewPass>::AddAdapters(const core::Name<core::CaseSensitiveKey>*, bool (*)(void*, const core::Name<core::CaseSensitiveKey>*, unsigned int), bool (*)(void*, const core::Name<core::CaseSensitiveKey>*, unsigned int*));

	// FUNCTION: ENGINE 0x10769410
	template void container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::Clear();

	// FUNCTION: ENGINE 0x10769420
	template void pure3d::ParameterHandler<pure3d::ViewPass>::AddColour(const core::Name<core::CaseSensitiveKey>*, void (pure3d::ViewPass::*)(const unsigned int*), pure3d::ColourResult (pure3d::ViewPass::*)());

	// FUNCTION: ENGINE 0x10769490
	template void pure3d::ParameterHandler<pure3d::ViewPass>::AddFloat(const core::Name<core::CaseSensitiveKey>*, void (pure3d::ViewPass::*)(float), float (pure3d::ViewPass::*)());

	// FUNCTION: ENGINE 0x10769500
	template void pure3d::ParameterHandler<pure3d::ViewPass>::AddUnsigned(const core::Name<core::CaseSensitiveKey>*, void (pure3d::ViewPass::*)(unsigned int), unsigned int (pure3d::ViewPass::*)());

	// FUNCTION: ENGINE 0x10769570
	template void pure3d::ParameterHandler<pure3d::ViewPass>::AddBool(const core::Name<core::CaseSensitiveKey>*, bool (pure3d::ViewPass::*)(bool), bool (pure3d::ViewPass::*)());

	// FUNCTION: ENGINE 0x107695E0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ViewPass>::Entry, pure3d::ParameterHandler<pure3d::ViewPass>::EntryAllocator>::~Map();

	// FUNCTION: ENGINE 0x107695F0
	template pure3d::ParameterHandler<pure3d::ViewPass>::ParameterHandler();

	// FUNCTION: ENGINE 0x10769620
	template pure3d::ParameterHandler<pure3d::ViewPass>::~ParameterHandler();

	// FUNCTION: ENGINE 0x10771690
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoTranslucentPassBase>::Entry, pure3d::ParameterHandler<pure3d::ProtoTranslucentPassBase>::EntryAllocator>::Map(pure3d::ParameterHandler<pure3d::ProtoTranslucentPassBase>::EntryAllocator);

	// FUNCTION: ENGINE 0x10771EA0
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoTranslucentPassBase>::Entry, pure3d::ParameterHandler<pure3d::ProtoTranslucentPassBase>::EntryAllocator>::DeleteNode(container::TreeBase::Node*, void*);

	// FUNCTION: ENGINE 0x10771EC0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::ParameterHandler<pure3d::ProtoTranslucentPassBase>::Entry, pure3d::ParameterHandler<pure3d::ProtoTranslucentPassBase>::EntryAllocator>::~Map();

	// FUNCTION: ENGINE 0x10771ED0
	template pure3d::ParameterHandler<pure3d::ProtoTranslucentPassBase>::ParameterHandler();

	// FUNCTION: ENGINE 0x10771F00
	template pure3d::ParameterHandler<pure3d::ProtoTranslucentPassBase>::~ParameterHandler();

namespace pure3d
{
	core::Name<core::CaseSensitiveKey> gParamCheckerboard("Checkerboard", 0);
	core::Name<core::CaseSensitiveKey> gParamDestAlpha("destAlpha", 0);
	core::Name<core::CaseSensitiveKey> gFarPlane("far_plane", 0);
	core::Name<core::CaseSensitiveKey> gFocalLength("focal_length", 0);
	core::Name<core::CaseSensitiveKey> gParamForceDestAlpha("forceDestAlpha", 0);
	core::Name<core::CaseSensitiveKey> gParamViewIndex("viewIndex", 0);
	core::Name<core::CaseSensitiveKey> gParamWindowLeft("windowLeft", 0);
	core::Name<core::CaseSensitiveKey> gParamWindowTop("windowTop", 0);
	core::Name<core::CaseSensitiveKey> gParamWindowRight("windowRight", 0);
	core::Name<core::CaseSensitiveKey> gParamWindowBottom("windowBottom", 0);
}

// The dynamic initialisers and atexit stubs of the unit's names:
// FUNCTION: ENGINE 0x10D71B70
// FUNCTION: ENGINE 0x10D71BD0
// FUNCTION: ENGINE 0x10D71C10
// FUNCTION: ENGINE 0x10D71C30
// FUNCTION: ENGINE 0x10D71C50
// FUNCTION: ENGINE 0x10D71EB0
// FUNCTION: ENGINE 0x10D71EF0
// FUNCTION: ENGINE 0x10D71F10
// FUNCTION: ENGINE 0x10D71F30
// FUNCTION: ENGINE 0x10D71F50
// FUNCTION: ENGINE 0x10D89030
// FUNCTION: ENGINE 0x10D89060
// FUNCTION: ENGINE 0x10D89080
// FUNCTION: ENGINE 0x10D89090
// FUNCTION: ENGINE 0x10D890A0
// FUNCTION: ENGINE 0x10D891D0
// FUNCTION: ENGINE 0x10D891F0
// FUNCTION: ENGINE 0x10D89200
// FUNCTION: ENGINE 0x10D89210
// FUNCTION: ENGINE 0x10D89220

namespace pure3d
{
	// FUNCTION: ENGINE 0x10771490
	ParameterHandlerTypeless* ProtoTranslucentPassBase::GetParameterHandler()
	{
		return &parameters;
	}

	// FUNCTION: ENGINE 0x1076F940
	ProtoMidgroundPass::ProtoMidgroundPass(const PassDesc* desc) : ProtoTranslucentPassBase(desc)
	{
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(0x17, false);
		entries.AddEntry(0x11, true);
		entries.AddEntry(0xF, false);
	}

	// FUNCTION: ENGINE 0x10772080
	ProtoTranslucentPass::ProtoTranslucentPass(const PassDesc* desc) : ProtoTranslucentPassBase(desc)
	{
		entries.SetWord(1);
		entries.AddEntry(2, false);
		entries.AddEntry(1, false);
		entries.AddEntry(0x1D, true);
		entries.AddEntry(0x17, true);
		entries.AddEntry(0x16, true);
		entries.AddEntry(0x24, true);
		entries.AddEntry(0xF, false);
	}

	// FUNCTION: ENGINE 0x10771F60
	ProtoTranslucentPass::~ProtoTranslucentPass()
	{
	}

	// FUNCTION: ENGINE 0x1076F9A0
	ProtoMidgroundPass::~ProtoMidgroundPass()
	{
	}

	// FUNCTION: ENGINE 0x1076F9B0
	void ProtoMidgroundPass::VisitChildren(void* context)
	{
	}

	// FUNCTION: ENGINE 0x1076F9C0 @ public: virtual void * __thiscall pure3d::ProtoMidgroundPass::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10772100 @ public: virtual void * __thiscall pure3d::ProtoTranslucentPass::`scalar deleting destructor'(unsigned int)

	// FUNCTION: ENGINE 0x10767860 @ public: void __thiscall pure3d::PartPointerList::`default constructor closure'(void)
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10764E30
// FUNCTION: ENGINE 0x10765490
// FUNCTION: ENGINE 0x10765CC0
// FUNCTION: ENGINE 0x10765D40
// FUNCTION: ENGINE 0x10765F20
// FUNCTION: ENGINE 0x10767A60
// FUNCTION: ENGINE 0x10768640
// FUNCTION: ENGINE 0x10768650
// FUNCTION: ENGINE 0x10768660
// FUNCTION: ENGINE 0x10769690
// FUNCTION: ENGINE 0x107698A0
// FUNCTION: ENGINE 0x1076B810
// FUNCTION: ENGINE 0x1076E7D0
// FUNCTION: ENGINE 0x1076EE50
// FUNCTION: ENGINE 0x1076EFF0
// FUNCTION: ENGINE 0x1076F140
// FUNCTION: ENGINE 0x1076F160
// FUNCTION: ENGINE 0x1076F350
// FUNCTION: ENGINE 0x10770860
// FUNCTION: ENGINE 0x10770920
// FUNCTION: ENGINE 0x10770990
// FUNCTION: ENGINE 0x107711B0
// FUNCTION: ENGINE 0x10771260
// FUNCTION: ENGINE 0x10771F70
// FUNCTION: ENGINE 0x107745C0
// FUNCTION: ENGINE 0x10774D10
// FUNCTION: ENGINE 0x10774E40
// FUNCTION: ENGINE 0x10774ED0
// FUNCTION: ENGINE 0x10775010
// FUNCTION: ENGINE 0x10768560
