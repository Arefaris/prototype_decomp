// proto::DeformShaderBehaviour: see the header. The file name and the names are guesses.
#include "code/container/arraydynamicstatic.h"
#include "code/container/constructcopies.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/core/heap.h"
#include "code/math/mathutils.h"
#include "code/pure3d/pddi/dx9/dxcontext.h"
#include "code/proto/render/deformshaderbehaviour.h"

namespace pure3d
{
	// 0x106184E0: the inputs of a shader (the object its sort key answers in the engine; the header calls that an
	// int): the number of the input of that kind and name, 0xFFFF when the shader has none
	class ShaderInputs
	{
	public:
		unsigned int Find(int kind, const core::Name<core::CaseInsensitiveKey32>& name);
	};
}

namespace proto
{
	// The binding source of a part the way DrawablePart::GetBindingSource (0x102D3D30) answers; the modifier has it inline
	static inline pure3d::PartBindingSource* FindBindingSource(pure3d::DrawablePart* part)
	{
		if (part->binding)
		{
			return (pure3d::PartBindingSource*)part->binding;
		}
		if (part->state && part->state->GetBindingSource())
		{
			return (pure3d::PartBindingSource*)part->state->GetBindingSource();
		}
		if (part->primitive && part->primitive->unknown18)
		{
			return (pure3d::PartBindingSource*)part->primitive->unknown18;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x102D3ED0
	void Unknown102D3ED0()
	{
	}

	// FUNCTION: ENGINE 0x102D40E0
	void Unknown102D40E0()
	{
	}

	// FUNCTION: ENGINE 0x100A85D0
	void Unknown100A85D0()
	{
	}

	// FUNCTION: ENGINE 0x100A8620
	void Unknown100A8620()
	{
	}

	// FUNCTION: ENGINE 0x100A89D0
	void Unknown100A89D0()
	{
	}

	// FUNCTION: ENGINE 0x102D5980
	void Unknown102D5980()
	{
	}

	// FUNCTION: ENGINE 0x102D5A00
	void Unknown102D5A00()
	{
	}

	// FUNCTION: ENGINE 0x102D5A80
	void Unknown102D5A80()
	{
	}

	// FUNCTION: ENGINE 0x102D5AB0
	void Unknown102D5AB0()
	{
	}

	// FUNCTION: ENGINE 0x102D5AE0
	void Unknown102D5AE0()
	{
	}

	// FUNCTION: ENGINE 0x102D5AF0
	void Unknown102D5AF0()
	{
	}

	// FUNCTION: ENGINE 0x102D6390
	void Unknown102D6390()
	{
	}

	// FUNCTION: ENGINE 0x102D63A0
	void Unknown102D63A0()
	{
	}

	// FUNCTION: ENGINE 0x102D63B0
	void Unknown102D63B0()
	{
	}
}

namespace proto
{
	// FUNCTION: ENGINE 0x102D3D90
	content::ClassInfo* DeformShaderBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::DeformShaderBehaviour";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102D4140
	content::MemberList* DeformShaderBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, DeformShaderBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102D41C0
	bool DentBuffer::Push(const Dent& dent)
	{
		Dent* slot = end;
		if ((((unsigned char*)slot - (unsigned char*)this) & ~0x1Fu) != sizeof(dents))
		{
			end = slot + 1;
			if (slot != 0)
			{
				*slot = dent;
			}
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x102D4350
	bool DeformShaderBehaviour::DeformShaderModifier::AddDent(const math::Vector& position, float unknownC, float unknown14, float unknown18)
	{
		Dent dent;
		dent.position.x = position.x;
		dent.position.y = position.y;
		dent.position.z = position.z;
		dent.unknownC = unknownC;
		dent.unknown10 = 0.0f;
		dent.unknown14 = unknown14;
		dent.unknown18 = unknown18;
		dent.unknown1C = 0.0f;
		return dents.Push(dent);
	}

	// FUNCTION: ENGINE 0x102D4920
	// Fades the live dents in and runs the modifier again whenever one changed
	void DeformShaderBehaviour::Update(float dt, unsigned short mask)
	{
		bool changed = false;
		if (dirty)
		{
			dirty = false;
			engine::render::Drawable drawable = GetDrawable();
			if (drawable.IsValid())
			{
				DeformShaderModifier* modifier = new DeformShaderModifier();
				modifier->dents = current.dents;
				modifier->bias = current.bias;
				drawable.ApplyModifierAgain(modifier);
			}
		}
		if (count > 0)
		{
			engine::render::Drawable drawable = GetDrawable();
			if (drawable.IsValid())
			{
				DeformShaderModifier* modifier = new DeformShaderModifier();
				modifier->dents = current.dents;
				modifier->bias = current.bias;
				drawable.ApplyModifierAgain(modifier);
			}
		}
		bool faded = false;
		for (int i = 0; i < count; i++)
		{
			Dent& dent = current.dents.dents[i];
			if (dent.unknown14 > 0.0f)
			{
				float step = dt / dent.unknown14;
				dent.unknown10 = (dent.unknownC - dent.unknown10) * step + dent.unknown10;
				dent.unknown10 = math::Min(dent.unknown10, dent.unknownC);
				dent.unknown1C = (dent.unknown18 - dent.unknown1C) * step + dent.unknown1C;
				dent.unknown1C = math::Min(dent.unknown1C, dent.unknown18);
				if (!biasSent && dent.unknown1C > 0.75f)
				{
					biasSent = true;
					SetLODBiasMessage message(0.4f);
					owner->SendMessage(&message);
				}
				dent.unknown14 = dent.unknown14 - dt;
				faded = true;
			}
		}
		if (faded)
		{
			changed = true;
			engine::render::Drawable drawable = GetDrawable();
			if (drawable.IsValid())
			{
				DeformShaderModifier* modifier = new DeformShaderModifier();
				modifier->dents = current.dents;
				modifier->bias = current.bias;
				drawable.ApplyModifierAgain(modifier);
			}
		}
		Listen2(0x100, changed);
	}

	// FUNCTION: ENGINE 0x102D43F0
	// NONMATCHING: the copies and the branches are the engine's; the engine forms the middle of the source in another
	// register (about 70 %)
#ifdef NONMATCHING
	DentBuffer& DentBuffer::operator=(const DentBuffer& other)
	{
		unsigned int otherSize = other.end - other.dents;
		unsigned int size = end - dents;
		if (otherSize <= size)
		{
			end = container::AssignRange(other.dents, other.end, dents);
			return *this;
		}
		const Dent* middle = other.dents + size;
		container::AssignRange(other.dents, middle, dents);
		end = container::ConstructCopiesN(middle, otherSize - size, end);
		return *this;
	}
#endif

	// FUNCTION: ENGINE 0x102D3FA0
	engine::render::Drawable DeformShaderBehaviour::GetDrawable()
	{
		engine::render::Drawable result;
		GetHighLODMessage message;
		owner->SendMessage(&message);
		if (message.drawable.IsValid())
		{
			result = message.drawable;
		}
		else
		{
			engine::GetCurrentDrawable current;
			owner->SendMessage(&current);
			result = current.drawable;
		}
		return result;
	}

	// FUNCTION: ENGINE 0x102D4880
	DeformShaderBehaviour::DeformShaderBehaviour(engine::GameObject* newOwner) : engine::Behaviour(newOwner)
	{
		count = 0;
		dirty = false;
		biasSent = false;
		Listen(0x14, true);
		Listen(0x3D, true);
		Listen(2, true);
		Listen2(0x100, true);
	}

	// FUNCTION: ENGINE 0x102D4C10
	void DeformShaderBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 2:
			ClearDents();
			break;
		case 0x3D:
			switch ((unsigned short)message->id)
			{
			case 7:
				ClearDents();
				break;
			case 0xB:
				AddCollisionDent(message);
				break;
			}
			break;
		}
	}

	// FUNCTION: ENGINE 0x102D4900
	DeformShaderBehaviour::~DeformShaderBehaviour()
	{
	}

	// FUNCTION: ENGINE 0x102D42C0
	void DeformShaderBehaviour::ClearDents()
	{
		current.dents.Clear();
		count = 0;
		dirty = true;
		biasSent = false;
		Listen2(0x100, true);
		SetLODBiasMessage message(1.0f);
		owner->SendMessage(&message);
	}

	// FUNCTION: ENGINE 0x102D4810
	DeformShaderBehaviour::DeformShaderModifier::DeformShaderModifier()
	{
	}

	// FUNCTION: ENGINE 0x102D4830
	DeformShaderBehaviour::DeformShaderModifier::~DeformShaderModifier()
	{
	}

	// FUNCTION: ENGINE 0x102D4C50
	void DeformShaderBehaviour::DeformShaderModifier::Apply(engine::render::DrawableImpl* drawable)
	{
		core::HeapScope scope(0xA8);
		static core::Name<core::CaseInsensitiveKey32> damage1("damage_pt1", 0);
		static core::Name<core::CaseInsensitiveKey32> damage2("damage_pt2", 0);
		static core::Name<core::CaseInsensitiveKey32> damage3("damage_pt3", 0);
		static core::Name<core::CaseInsensitiveKey32> damage4("damage_pt4", 0);
		static core::Name<core::CaseInsensitiveKey32> crush("crush_params", 0);
		const core::Name<core::CaseInsensitiveKey32>* damage[4] = { &damage1, &damage2, &damage3, &damage4 };
		if (drawable != 0)
		{
			for (unsigned int part = 0, partCount = drawable->parts.Size(); part < partCount; part++)
			{
				bool usable = true;
				for (unsigned int i = 0; i < 4; i++)
				{
					pure3d::PartRef ref(drawable, part);
					usable &= ((pure3d::ShaderInputs*)((pure3d::PartBindingSource*)ref->primitive->unknown18)->shader->GetSortKey())->Find(4, *damage[i]) != 0xFFFF;
				}
				if (usable)
				{
					pure3d::PartRef ref(drawable, part);
					if (ref->primitive->type == 2)
					{
						pure3d::PartRef meshRef(drawable, part);
						pure3d::Primitive* primitive = meshRef->primitive;
						usable &= (((pure3d::Mesh*)primitive)->GetUnknown148() >> 29) & 1;
					}
					if (usable)
					{
						pure3d::PartRef bindingRef(drawable, part);
						pure3d::PartBinding* binding = bindingRef.GetBinding();
						if (binding == 0)
						{
							pure3d::PartRef sourceRef(drawable, part);
							pure3d::PartBindingSource* source = FindBindingSource(sourceRef.Get());
							binding = source->CreateBinding();
							pure3d::PartRef setRef(drawable, part);
							setRef.SetBinding(binding);
						}
						if (!dents.IsEmpty())
						{
							float values[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
							for (unsigned int i = 0; i < dents.Size(); i++)
							{
								const Dent& dent = dents.dents[i];
								binding->shader->SetVector4(*damage[i],
									math::Vector4(dent.position.x, dent.position.y, dent.position.z, dent.unknown10));
								values[i] = dent.unknown1C;
							}
							binding->shader->SetVector4(crush, *(math::Vector4*)values);
						}
						else
						{
							binding->shader->SetVector4(crush, math::Vector4(0.0f, 0.0f, 0.0f, 0.0f));
							for (unsigned int i = 0; i < 4; i++)
							{
								binding->shader->SetVector4(*damage[i], math::Vector4(0.0f, 0.0f, 0.0f, 0.0f));
							}
						}
					}
				}
			}
		}
		delete this;
	}

	// The atexit stubs of the five function-local names of Apply (the names have a user-declared destructor)
	// FUNCTION: ENGINE 0x10D829F0
	// FUNCTION: ENGINE 0x10D829E0
	// FUNCTION: ENGINE 0x10D829D0
	// FUNCTION: ENGINE 0x10D829C0
	// FUNCTION: ENGINE 0x10D829B0

	// FUNCTION: ENGINE 0x100610E0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void DeformShaderBehaviour::Slot0()
	{
	}
#endif

	// FUNCTION: ENGINE 0x102D3DD0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void DeformShaderBehaviour::Slot1()
	{
	}
#endif
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x102D3BC0
// FUNCTION: ENGINE 0x102D3BD0
// FUNCTION: ENGINE 0x102D3C90
// FUNCTION: ENGINE 0x102D3CD0
// FUNCTION: ENGINE 0x102D3D00
// FUNCTION: ENGINE 0x102D3DF0
// FUNCTION: ENGINE 0x102D3E00
// FUNCTION: ENGINE 0x102D3E10
// FUNCTION: ENGINE 0x102D3E30
// FUNCTION: ENGINE 0x102D3F10
// FUNCTION: ENGINE 0x102D3F60
// FUNCTION: ENGINE 0x102D3F70
// FUNCTION: ENGINE 0x102D4240
// FUNCTION: ENGINE 0x102D4850

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x102CC9A0
// FUNCTION: ENGINE 0x102D3C50
// FUNCTION: ENGINE 0x102D3EE0
// FUNCTION: ENGINE 0x102D43E0
// FUNCTION: ENGINE 0x102D51C0
// FUNCTION: ENGINE 0x100A8310
// FUNCTION: ENGINE 0x1007E940
// FUNCTION: ENGINE 0x100A82D0
