// pure3d::RenderScheme (unit around 0x1074D860 - 0x1074DD00; the file name is guessed from the class). Names are guesses.
#include "code/pure3d/renderscheme.h"
#include "code/pure3d/context.h"
#include "code/pure3d/pass.h"
#include "code/pure3d/protorenderscheme.h"

namespace pure3d
{
	extern core::Name<core::CaseSensitiveKey> gRootPass;

	// FUNCTION: ENGINE 0x1074DC20
	// NONMATCHING: the engine stores the flag byte between the pass and the three words, ours after them (86 %)
#ifdef NONMATCHING
	RenderScheme::RenderScheme(const ContextKey& newKey, bool newFlag) : key(newKey)
	{
		pass = 0;
		lastFoundHash[0] = 0;
		flag = newFlag;
		lastFoundHash[1] = 0;
		lastFound = 0;
	}
#endif

	// FUNCTION: ENGINE 0x1074DB90
	bool RenderScheme::RegisterPass(Pass* newPass)
	{
		if (passes.Find(newPass->name).node != 0)
		{
			return false;
		}
		passes[newPass->name].pass = newPass;
		return true;
	}

	// FUNCTION: ENGINE 0x1074DBE0
	bool RenderScheme::RegisterRootPass(Pass* newPass)
	{
		if (RegisterPass(newPass))
		{
			pass = newPass;
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x1074DC80
	RenderScheme::~RenderScheme()
	{
		for (PassMap::Iterator it = passes.Begin(); it.node != 0; ++it)
		{
			delete it->value.pass;
			it->value.pass = 0;
		}
		pass = 0;
	}

	// FUNCTION: ENGINE 0x1074D860
	void RenderScheme::Begin()
	{
		if (pass != 0)
		{
			pass->BeginOnce();
		}
	}

	// FUNCTION: ENGINE 0x1074D870
	void RenderScheme::End()
	{
		if (pass != 0)
		{
			pass->EndOnce();
		}
	}

	// FUNCTION: ENGINE 0x1074DC60
	void RenderScheme::Unknown4(int a)
	{
	}

	// FUNCTION: ENGINE 0x1074DC70
	void RenderScheme::Unknown5(int a, int b, int c, int d)
	{
	}

	// FUNCTION: ENGINE 0x1074D960
	core::Name<core::CaseSensitiveKey> RenderScheme::Unknown3()
	{
		return gRootPass;
	}

	// FUNCTION: ENGINE 0x1074D920
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void RenderScheme::Unknown6()
	{
		core::GetStringHeapCounter1();
	}
#endif

	// FUNCTION: ENGINE 0x1074D990
	void Unknown1074D990()
	{
	}

	// FUNCTION: ENGINE 0x1074D9E0
	void Unknown1074D9E0()
	{
	}

	// FUNCTION: ENGINE 0x1074DB00
	void Unknown1074DB00()
	{
	}

	// FUNCTION: ENGINE 0x1074D850
	void Unknown1074D850()
	{
	}

	// A render context of the context's tree is a scheme of passes to this lookup
	// FUNCTION: ENGINE 0x1074DB10
	ParameterHandlerTypeless* RenderContext::Unknown1074DB10(const core::Name<core::CaseSensitiveKey>* name)
	{
		Pass* pass = reinterpret_cast<ProtoRenderScheme*>(this)->FindPass(*name);
		if (pass != 0)
		{
			return pass->GetParameterHandler();
		}
		return 0;
	}
}

// ---- the instances of the tree of passes ----

	// FUNCTION: ENGINE 0x1074D9C0
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::Pair::Pair(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1074D9F0
	template int container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::CompareNodes(const container::TreeBase::Node*, const container::TreeBase::Node*);

	// FUNCTION: ENGINE 0x1074DA30
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::MapNode::MapNode(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1074DA80
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::Iterator container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::Insert(const container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::Pair&);

	// FUNCTION: ENGINE 0x1074DB30
	template pure3d::PassSlot& container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::operator[](const core::Name<core::CaseSensitiveKey>&);

	// FUNCTION: ENGINE 0x1074DB80
	template bool container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::DeleteNode(container::TreeBase::Node*, void*);

	// FUNCTION: ENGINE 0x1074DBD0
	template void container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::Clear();

	// FUNCTION: ENGINE 0x1074DC10
	template container::Map<core::Name<core::CaseSensitiveKey>, pure3d::PassSlot, pure3d::PassMapAllocator>::~Map();

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x1074DCF0
// FUNCTION: ENGINE 0x1074E100
