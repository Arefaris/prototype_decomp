// The fight conditions that test health, object templates, attributes and velocities (unit 0x1080A6B0 - 0x1080BA40).
#include "code/engine/fight/conditions.h"
#include "code/engine/fight/effecttrack.h"
#include "code/engine/fight/fightcommon.h"
#include "code/engine/gameobject/gameobjectmessages.h"
#include "code/engine/propspawner.h"

namespace engine
{
	extern fight::EnumEntry gCompareOperatorTable[];
	extern const int gCompareOperatorCount;

	fight::Property** gHealthConditionProperties;  // 0x11284B64

	// FUNCTION: ENGINE 0x1080A6B0
	bool HealthCondition::SetCompare(int newValue)
	{
		compare = newValue;
		return true;
	}

	// FUNCTION: ENGINE 0x1080A6C0
	bool HealthCondition::SetHealthThreshold(float newValue)
	{
		healthThreshold = newValue;
		return true;
	}

	// FUNCTION: ENGINE 0x1080A6D0
	bool HealthCondition::SetUsePercentage(bool newValue)
	{
		usePercentage = newValue;
		return true;
	}

	// FUNCTION: ENGINE 0x1080A6E0
	fight::Property* HealthCondition::GetProperty(int index)
	{
		return gHealthConditionProperties[index];
	}

	// FUNCTION: ENGINE 0x1080A6F0
	void HealthCondition::ClearProperties()
	{
		fight::FreePropertyList(&gHealthConditionProperties);
	}

	// FUNCTION: ENGINE 0x1080A700
	// ctor stores: [('mov', 'dword', 0, '0x10e6ba48'), ('movss', 'dword', 12, '0.0f'), ('mov', 'dword', 16, '0'), ('mov', 'byte', 20, '0')]
	HealthCondition::HealthCondition() : fight::Condition(0), healthThreshold(0.0f), compare(0), usePercentage(false)
	{
	}

	// FUNCTION: ENGINE 0x1080A730
	HealthCondition::~HealthCondition()
	{
	}

	// FUNCTION: ENGINE 0x1080A8F0
	// EQUIVALENT: the engine saves esi in the entry block, before the guard's branch (cmp, push esi, jne); ours sinks
	// the push behind the branch and leaves the early exit without the pop; every other instruction is the engine's
	void HealthCondition::RegisterProperties()
	{
		if (gHealthConditionProperties == 0)
		{
			fight::Property* properties[256] = { 0 };
			fight::Property* property = 0;
			property = new fight::PropertyEnumConstList<HealthCondition>("compare", gCompareOperatorTable, gCompareOperatorCount, &HealthCondition::SetCompare);
			properties[0] = property;
			property = new fight::PropertyFloatConstRange<HealthCondition>("healthThreshold", &HealthCondition::SetHealthThreshold);
			properties[1] = property;
			property = new fight::PropertyBool<HealthCondition>("usePercentage", &HealthCondition::SetUsePercentage);
			properties[2] = property;
			fight::RegisterPropertyList(properties, &gHealthConditionProperties);
		}
	}

	// FUNCTION: ENGINE 0x1080A8D0
	fight::ConditionFactory* CreateHealthConditionFactory(const char* name)
	{
		fight::ConditionFactoryCasterTemplate<HealthCondition> caster;
		return fight::FindConditionFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x1080A9E0
	void RegisterHealthConditionFactory(fight::TrackRegistry* registry, const char* name)
	{
		fight::ConditionFactoryCasterTemplate<HealthCondition> caster;
		registry->AddFactory(fight::FindConditionFactory(name, &caster));
	}

	template class fight::PropertyBool<HealthCondition>;
	template class fight::PropertyEnumConstList<HealthCondition>;
	template class fight::PropertyFloatConstRange<HealthCondition>;
	template class fight::ConditionFactoryTemplate<HealthCondition>;
	template class fight::ConditionFactoryCasterTemplate<HealthCondition>;

	extern fight::EnumEntry gEqualityOperatorTable[];
	extern const int gEqualityOperatorCount;

	fight::Property** gObjectTemplateConditionProperties;  // 0x11284B68

	// FUNCTION: ENGINE 0x1080AAA0
	bool ObjectTemplateCondition::SetCompare(int newValue)
	{
		compare = newValue;
		return true;
	}

	// FUNCTION: ENGINE 0x1080AAD0
	bool ObjectTemplateCondition::SetObjectTemplate(const fight::Name& newValue)
	{
		objectTemplate = newValue;
		return true;
	}

	// FUNCTION: ENGINE 0x1080AAB0
	fight::Property* ObjectTemplateCondition::GetProperty(int index)
	{
		return gObjectTemplateConditionProperties[index];
	}

	// FUNCTION: ENGINE 0x1080AAC0
	void ObjectTemplateCondition::ClearProperties()
	{
		fight::FreePropertyList(&gObjectTemplateConditionProperties);
	}

	// FUNCTION: ENGINE 0x1080AAF0
	// ctor stores: [('mov', 'dword', 0, '0x10e6bb34'), ('mov', 'dword', 24, '0')]
	ObjectTemplateCondition::ObjectTemplateCondition() : fight::Condition(0), compare(0)
	{
	}

	extern content::ObjectName gMetaObjectTemplateName;
	extern content::ObjectName gPropSpawnerName;
}

namespace proto
{
	// FUNCTION: ENGINE 0x1082B900
	// NONMATCHING: 77.3 %, the engine ends each failed lookup in a tail jump of its own (name->IsEmpty()) right behind
	// the test and continues with the chain behind it; ours keeps the checks in a different order
#ifdef NONMATCHING
	bool MatchesObjectTemplate(engine::GameObjectHandle handle, const core::Name<core::CaseSensitiveKey>* name)
	{
		engine::GameObject* object = handle.Get();
		if (object == 0)
		{
			return name->IsEmpty();
		}
		engine::Attribute<core::Name<core::CaseSensitiveKey> >* templateName =
			(engine::Attribute<core::Name<core::CaseSensitiveKey> >*)object->FindAttribute(
				engine::gMetaObjectTemplateName);
		if (templateName != 0 && &templateName->value != 0)
		{
			return templateName->value == *name;
		}
		engine::Attribute<engine::PropSpawner*>* spawner = (engine::Attribute<engine::PropSpawner*>*)object->FindAttribute(
			engine::gPropSpawnerName);
		if (spawner == 0 || &spawner->value == 0)
		{
			return name->IsEmpty();
		}
		engine::PropSpawner* propSpawner = spawner->value;
		if (propSpawner == 0)
		{
			return name->IsEmpty();
		}
		content::MetaObjectTemplate* tmpl = propSpawner->objectTemplate;
		if (tmpl == 0)
		{
			return name->IsEmpty();
		}
		return *name == tmpl->name;
	}
#endif
}

namespace engine
{
	// FUNCTION: ENGINE 0x1082B9A0
	// NONMATCHING: 62 %, the engine keeps the handle temporary and the two flags in one four byte slot of the frame
	// (ours needs eight)
#ifdef NONMATCHING
	bool ObjectTemplateCondition::Evaluate(int a, int b, int c, int d)
	{
		bool actual = proto::MatchesObjectTemplate(GetObjectHandle((core::IRefCount*)c), &objectTemplate);
		bool expected = true;
		return fight::CompareBools(compare, &expected, &actual);
	}
#endif

	// FUNCTION: ENGINE 0x1080AB20
	ObjectTemplateCondition::~ObjectTemplateCondition()
	{
	}

	// FUNCTION: ENGINE 0x1080ACB0
	// EQUIVALENT: the engine saves esi in the entry block, before the guard's branch (cmp, push esi, jne); ours sinks
	// the push behind the branch and leaves the early exit without the pop; every other instruction is the engine's
	void ObjectTemplateCondition::RegisterProperties()
	{
		if (gObjectTemplateConditionProperties == 0)
		{
			fight::Property* properties[256] = { 0 };
			fight::Property* property = 0;
			property = new fight::PropertyEnumConstList<ObjectTemplateCondition>("compare", gEqualityOperatorTable, gEqualityOperatorCount, &ObjectTemplateCondition::SetCompare);
			properties[0] = property;
			property = new fight::PropertyName<ObjectTemplateCondition>("objectTemplate", &ObjectTemplateCondition::SetObjectTemplate);
			properties[1] = property;
			fight::RegisterPropertyList(properties, &gObjectTemplateConditionProperties);
		}
	}

	// FUNCTION: ENGINE 0x1080AC20
	fight::ConditionFactory* CreateObjectTemplateConditionFactory(const char* name)
	{
		fight::ConditionFactoryCasterTemplate<ObjectTemplateCondition> caster;
		return fight::FindConditionFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x1080AC40
	void RegisterObjectTemplateConditionFactory(fight::TrackRegistry* registry, const char* name)
	{
		fight::ConditionFactoryCasterTemplate<ObjectTemplateCondition> caster;
		registry->AddFactory(fight::FindConditionFactory(name, &caster));
	}

	template class fight::PropertyEnumConstList<ObjectTemplateCondition>;
	template class fight::PropertyName<ObjectTemplateCondition>;
	template class fight::ConditionFactoryTemplate<ObjectTemplateCondition>;
	template class fight::ConditionFactoryCasterTemplate<ObjectTemplateCondition>;

	extern fight::EnumEntry gEqualityOperatorTable[];
	extern const int gEqualityOperatorCount;

	fight::Property** gAttributeNameConditionProperties;  // 0x11284B6C

	// FUNCTION: ENGINE 0x1080AE00
	bool AttributeNameCondition::SetCompare(int newValue)
	{
		compare = newValue;
		return true;
	}

	// FUNCTION: ENGINE 0x1080AE30
	bool AttributeNameCondition::SetKey(const fight::Name& newValue)
	{
		key = newValue;
		return true;
	}

	// FUNCTION: ENGINE 0x1080AE50
	bool AttributeNameCondition::SetValue(const fight::Name& newValue)
	{
		value = newValue;
		return true;
	}

	// FUNCTION: ENGINE 0x1080AE10
	fight::Property* AttributeNameCondition::GetProperty(int index)
	{
		return gAttributeNameConditionProperties[index];
	}

	// FUNCTION: ENGINE 0x1080AE20
	void AttributeNameCondition::ClearProperties()
	{
		fight::FreePropertyList(&gAttributeNameConditionProperties);
	}

	// FUNCTION: ENGINE 0x1080AE70
	// ctor stores: [('mov', 'dword', 0, '0x10e6bbe0'), ('mov', 'dword', 32, '0')]
	AttributeNameCondition::AttributeNameCondition() : fight::Condition(0), compare(0)
	{
	}

	// FUNCTION: ENGINE 0x1080AEA0
	AttributeNameCondition::~AttributeNameCondition()
	{
	}

	// FUNCTION: ENGINE 0x1080B030
	// EQUIVALENT: the engine saves esi in the entry block, before the guard's branch (cmp, push esi, jne); ours sinks
	// the push behind the branch and leaves the early exit without the pop; every other instruction is the engine's
	void AttributeNameCondition::RegisterProperties()
	{
		if (gAttributeNameConditionProperties == 0)
		{
			fight::Property* properties[256] = { 0 };
			fight::Property* property = 0;
			property = new fight::PropertyName<AttributeNameCondition>("key", &AttributeNameCondition::SetKey);
			properties[0] = property;
			property = new fight::PropertyEnumConstList<AttributeNameCondition>("compare", gEqualityOperatorTable, gEqualityOperatorCount, &AttributeNameCondition::SetCompare);
			properties[1] = property;
			property = new fight::PropertyName<AttributeNameCondition>("value", &AttributeNameCondition::SetValue);
			properties[2] = property;
			fight::RegisterPropertyList(properties, &gAttributeNameConditionProperties);
		}
	}

	// FUNCTION: ENGINE 0x1080AFA0
	fight::ConditionFactory* CreateAttributeNameConditionFactory(const char* name)
	{
		fight::ConditionFactoryCasterTemplate<AttributeNameCondition> caster;
		return fight::FindConditionFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x1080AFC0
	void RegisterAttributeNameConditionFactory(fight::TrackRegistry* registry, const char* name)
	{
		fight::ConditionFactoryCasterTemplate<AttributeNameCondition> caster;
		registry->AddFactory(fight::FindConditionFactory(name, &caster));
	}

	template class fight::PropertyEnumConstList<AttributeNameCondition>;
	template class fight::PropertyName<AttributeNameCondition>;
	template class fight::ConditionFactoryTemplate<AttributeNameCondition>;
	template class fight::ConditionFactoryCasterTemplate<AttributeNameCondition>;

	namespace animation
	{
		fight::EnumEntry gVelocityTypeTable[2] =
			{
				{ fight::Name("Locomotion", 0) },
				{ fight::Name("Physics", 0) }
			};
		extern const int gVelocityTypeCount;
		fight::EnumEntry gVelocityDirectionTable[8] =
			{
				{ fight::Name("X", 0) },
				{ fight::Name("Y", 0) },
				{ fight::Name("Z", 0) },
				{ fight::Name("XZ", 0) },
				{ fight::Name("Magnitude", 0) },
				{ fight::Name("AbsX", 0) },
				{ fight::Name("AbsY", 0) },
				{ fight::Name("AbsZ", 0) }
			};
		extern const int gVelocityDirectionCount;
		extern fight::EnumEntry gCompareOperatorTable[];
		extern const int gCompareOperatorCount;

		fight::Property** gVelocityConditionProperties;  // 0x11284B70

		// FUNCTION: ENGINE 0x1080B1B0
		bool VelocityCondition::SetType(int newValue)
		{
			type = newValue;
			return true;
		}

		// FUNCTION: ENGINE 0x1080B1C0
		bool VelocityCondition::SetDirection(int newValue)
		{
			direction = newValue;
			return true;
		}

		// FUNCTION: ENGINE 0x1080B1D0
		bool VelocityCondition::SetCompare(int newValue)
		{
			compare = newValue;
			return true;
		}

		// FUNCTION: ENGINE 0x1080B1E0
		bool VelocityCondition::SetVelocity(float newValue)
		{
			velocity = newValue;
			return true;
		}

		// FUNCTION: ENGINE 0x1080B240
		fight::Property* VelocityCondition::GetProperty(int index)
		{
			return gVelocityConditionProperties[index];
		}

		// FUNCTION: ENGINE 0x1080B250
		void VelocityCondition::ClearProperties()
		{
			fight::FreePropertyList(&gVelocityConditionProperties);
		}

		// FUNCTION: ENGINE 0x1080B260
		// ctor stores: [('mov', 'dword', 0, '0x10e6bc8c'), ('movss', 'dword', 12, '0.0f'), ('mov', 'dword', 16, '0'), ('mov', 'dword', 20, '0'), ('mov', 'dword', 24, '0')]
		VelocityCondition::VelocityCondition() : fight::Condition(0), velocity(0.0f), compare(0), direction(0), type(0)
		{
		}

		// TODO Evaluate at 0x107F1C50: mov eax, dword ptr [esp + 0xc]; sub esp, 0xc; push esi; push edi; mov esi, ecx; push eax; lea ecx, [esp + 0x24]; push ecx; call 0x107fc7a0; movzx ecx, word ptr [eax]; add esp, 8; cmp cx, 0xffff; je 0x

		// FUNCTION: ENGINE 0x1080B2A0
		VelocityCondition::~VelocityCondition()
		{
		}

		// FUNCTION: ENGINE 0x1080B5E0
		// EQUIVALENT: the engine saves esi in the entry block, before the guard's branch (cmp, push esi, jne); ours sinks
		// the push behind the branch and leaves the early exit without the pop; every other instruction is the engine's
		void VelocityCondition::RegisterProperties()
		{
			if (gVelocityConditionProperties == 0)
			{
				fight::Property* properties[256] = { 0 };
				fight::Property* property = 0;
				property = new fight::PropertyEnumConstList<VelocityCondition>("type", gVelocityTypeTable, gVelocityTypeCount, &VelocityCondition::SetType);
				properties[0] = property;
				property = new fight::PropertyEnumConstList<VelocityCondition>("direction", gVelocityDirectionTable, gVelocityDirectionCount, &VelocityCondition::SetDirection);
				properties[1] = property;
				property = new fight::PropertyEnumConstList<VelocityCondition>("compare", gCompareOperatorTable, gCompareOperatorCount, &VelocityCondition::SetCompare);
				properties[2] = property;
				property = new fight::PropertyFloatConstRange<VelocityCondition>("velocity", &VelocityCondition::SetVelocity);
				properties[3] = property;
				fight::RegisterPropertyList(properties, &gVelocityConditionProperties);
			}
		}

		// FUNCTION: ENGINE 0x1080B5A0
		fight::ConditionFactory* CreateVelocityConditionFactory(const char* name)
		{
			fight::ConditionFactoryCasterTemplate<VelocityCondition> caster;
			return fight::FindConditionFactory(name, &caster);
		}

		// FUNCTION: ENGINE 0x1080B860
		void RegisterVelocityConditionFactory(fight::TrackRegistry* registry, const char* name)
		{
			fight::ConditionFactoryCasterTemplate<VelocityCondition> caster;
			registry->AddFactory(fight::FindConditionFactory(name, &caster));
		}

		template class fight::PropertyEnumConstList<VelocityCondition>;
		template class fight::PropertyFloatConstRange<VelocityCondition>;
		template class fight::ConditionFactoryTemplate<VelocityCondition>;
		template class fight::ConditionFactoryCasterTemplate<VelocityCondition>;

		// FUNCTION: ENGINE 0x10D89CF0
		void Unknown10D89CF0()
		{
		}
	}

	namespace animation
	{
		extern fight::EnumEntry gVelocityTypeTable[];
		extern const int gVelocityTypeCount;
		extern fight::EnumEntry gVelocityDirectionTable[];
		extern const int gVelocityDirectionCount;
		extern fight::EnumEntry gCompareOperatorTable[];
		extern const int gCompareOperatorCount;

		fight::Property** gVelocityAngularConditionProperties;  // 0x11284B74

		// FUNCTION: ENGINE 0x1080B1F0
		bool VelocityAngularCondition::SetType(int newValue)
		{
			type = newValue;
			return true;
		}

		// FUNCTION: ENGINE 0x1080B200
		bool VelocityAngularCondition::SetDirection(int newValue)
		{
			direction = newValue;
			return true;
		}

		// FUNCTION: ENGINE 0x1080B210
		bool VelocityAngularCondition::SetCompare(int newValue)
		{
			compare = newValue;
			return true;
		}

		// FUNCTION: ENGINE 0x1080B220
		bool VelocityAngularCondition::SetAngularVelocity(float newValue)
		{
			// Degrees per second in the property, radians per second in the condition
			angularVelocity = newValue * 0.017453292f;
			return true;
		}

		// FUNCTION: ENGINE 0x1080B2B0
		fight::Property* VelocityAngularCondition::GetProperty(int index)
		{
			return gVelocityAngularConditionProperties[index];
		}

		// FUNCTION: ENGINE 0x1080B2C0
		void VelocityAngularCondition::ClearProperties()
		{
			fight::FreePropertyList(&gVelocityAngularConditionProperties);
		}

		// FUNCTION: ENGINE 0x1080B2D0
		// ctor stores: [('mov', 'dword', 0, '0x10e6bcb8'), ('movss', 'dword', 12, '0.0f'), ('mov', 'dword', 16, '4'), ('mov', 'dword', 20, '0'), ('mov', 'dword', 24, '0')]
		VelocityAngularCondition::VelocityAngularCondition() : fight::Condition(0), angularVelocity(0.0f), compare(4), direction(0), type(0)
		{
		}

		// TODO Evaluate at 0x107F1D00: mov eax, dword ptr [esp + 0xc]; sub esp, 0xc; push esi; push edi; mov esi, ecx; push eax; lea ecx, [esp + 0x24]; push ecx; call 0x107fc7a0; movzx ecx, word ptr [eax]; add esp, 8; cmp cx, 0xffff; je 0x

		// FUNCTION: ENGINE 0x1080B310
		VelocityAngularCondition::~VelocityAngularCondition()
		{
		}

		// FUNCTION: ENGINE 0x1080B720
		// EQUIVALENT: the engine saves esi in the entry block, before the guard's branch (cmp, push esi, jne); ours sinks
		// the push behind the branch and leaves the early exit without the pop; every other instruction is the engine's
		void VelocityAngularCondition::RegisterProperties()
		{
			if (gVelocityAngularConditionProperties == 0)
			{
				fight::Property* properties[256] = { 0 };
				fight::Property* property = 0;
				property = new fight::PropertyEnumConstList<VelocityAngularCondition>("type", gVelocityTypeTable, gVelocityTypeCount, &VelocityAngularCondition::SetType);
				properties[0] = property;
				property = new fight::PropertyEnumConstList<VelocityAngularCondition>("direction", gVelocityDirectionTable, gVelocityDirectionCount, &VelocityAngularCondition::SetDirection);
				properties[1] = property;
				property = new fight::PropertyEnumConstList<VelocityAngularCondition>("compare", gCompareOperatorTable, gCompareOperatorCount, &VelocityAngularCondition::SetCompare);
				properties[2] = property;
				property = new fight::PropertyFloatConstRange<VelocityAngularCondition>("angularVelocity", &VelocityAngularCondition::SetAngularVelocity);
				properties[3] = property;
				fight::RegisterPropertyList(properties, &gVelocityAngularConditionProperties);
			}
		}

		// FUNCTION: ENGINE 0x1080B5C0
		fight::ConditionFactory* CreateVelocityAngularConditionFactory(const char* name)
		{
			fight::ConditionFactoryCasterTemplate<VelocityAngularCondition> caster;
			return fight::FindConditionFactory(name, &caster);
		}

		// FUNCTION: ENGINE 0x1080B890
		void RegisterVelocityAngularConditionFactory(fight::TrackRegistry* registry, const char* name)
		{
			fight::ConditionFactoryCasterTemplate<VelocityAngularCondition> caster;
			registry->AddFactory(fight::FindConditionFactory(name, &caster));
		}

		template class fight::PropertyEnumConstList<VelocityAngularCondition>;
		template class fight::PropertyFloatConstRange<VelocityAngularCondition>;
		template class fight::ConditionFactoryTemplate<VelocityAngularCondition>;
		template class fight::ConditionFactoryCasterTemplate<VelocityAngularCondition>;
	}

	// FUNCTION: ENGINE 0x108AACC0
	bool HealthCondition::Evaluate(int a, int b, int c, int d)
	{
		GameObjectHandle handle = GetObjectHandle((core::IRefCount*)c);
		GameObject* object = handle.Get();
		if (object == 0)
		{
			return false;
		}
		GetHealthMessage message(-1.0f);
		object->PostMessage(&message);
		bool result = false;
		float health = message.health;
		if (usePercentage)
		{
			if (!(message.maxHealth > 0.0f))
			{
				goto done;
			}
			health = message.health / message.maxHealth * 100.0f;
		}
		if (health >= 0.0f)
		{
			int op = compare;
			float threshold = healthThreshold;
			result = fight::CompareFloats(op, &health, &threshold);
		}
	done:
		return result;
	}

	// FUNCTION: ENGINE 0x108AADE0
	// NONMATCHING: the engine tests the handle's serial twice (the validity test and the lookup, 46.7 %); ours folds the second test away
#ifdef NONMATCHING
	bool AttributeNameCondition::Evaluate(int a, int b, int c, int d)
	{
		GameObjectHandle handle = GetObjectHandle((core::IRefCount*)c);
		if (!handle.IsValid())
		{
			return false;
		}
		BaseAttribute* attribute = handle.Get()->FindAttribute(key);
		if (attribute == 0)
		{
			return false;
		}
		core::Name<core::CaseSensitiveKey>* attributeValue = &((Attribute<core::Name<core::CaseSensitiveKey> >*)attribute)->value;
		if (attributeValue == 0)
		{
			return false;
		}
		return fight::CompareNames(compare, attributeValue, &value);
	}
#endif
}

// The dynamic initialisers and atexit stubs of the unit's names:
// FUNCTION: ENGINE 0x10D74010
// FUNCTION: ENGINE 0x10D74040
// FUNCTION: ENGINE 0x10D89D00
// FUNCTION: ENGINE 0x10D89D10

// The unit's template instances (the property and factory classes of its tracks and conditions), mapped in symbols.txt:
// FUNCTION: ENGINE 0x1080A760
// FUNCTION: ENGINE 0x1080A770
// FUNCTION: ENGINE 0x1080A7A0
// FUNCTION: ENGINE 0x1080A7D0
// FUNCTION: ENGINE 0x1080A7E0
// FUNCTION: ENGINE 0x1080A800
// FUNCTION: ENGINE 0x1080A820
// FUNCTION: ENGINE 0x1080A830
// FUNCTION: ENGINE 0x1080A850
// FUNCTION: ENGINE 0x1080A870
// FUNCTION: ENGINE 0x1080A880
// FUNCTION: ENGINE 0x1080A8A0
// FUNCTION: ENGINE 0x1080A8C0
// FUNCTION: ENGINE 0x1080AA10
// FUNCTION: ENGINE 0x1080AA40
// FUNCTION: ENGINE 0x1080AA60
// FUNCTION: ENGINE 0x1080AB30
// FUNCTION: ENGINE 0x1080AB40
// FUNCTION: ENGINE 0x1080AB90
// FUNCTION: ENGINE 0x1080ABC0
// FUNCTION: ENGINE 0x1080ABD0
// FUNCTION: ENGINE 0x1080ABF0
// FUNCTION: ENGINE 0x1080AC10
// FUNCTION: ENGINE 0x1080AC70
// FUNCTION: ENGINE 0x1080AC90
// FUNCTION: ENGINE 0x1080AD70
// FUNCTION: ENGINE 0x1080ADA0
// FUNCTION: ENGINE 0x1080ADC0
// FUNCTION: ENGINE 0x1080AEB0
// FUNCTION: ENGINE 0x1080AEC0
// FUNCTION: ENGINE 0x1080AF10
// FUNCTION: ENGINE 0x1080AF40
// FUNCTION: ENGINE 0x1080AF50
// FUNCTION: ENGINE 0x1080AF70
// FUNCTION: ENGINE 0x1080AF90
// FUNCTION: ENGINE 0x1080AFF0
// FUNCTION: ENGINE 0x1080B010
// FUNCTION: ENGINE 0x1080B120
// FUNCTION: ENGINE 0x1080B150
// FUNCTION: ENGINE 0x1080B170
// FUNCTION: ENGINE 0x1080B360
// FUNCTION: ENGINE 0x1080B370
// FUNCTION: ENGINE 0x1080B3A0
// FUNCTION: ENGINE 0x1080B3B0
// FUNCTION: ENGINE 0x1080B3E0
// FUNCTION: ENGINE 0x1080B410
// FUNCTION: ENGINE 0x1080B420
// FUNCTION: ENGINE 0x1080B440
// FUNCTION: ENGINE 0x1080B460
// FUNCTION: ENGINE 0x1080B470
// FUNCTION: ENGINE 0x1080B490
// FUNCTION: ENGINE 0x1080B4B0
// FUNCTION: ENGINE 0x1080B4C0
// FUNCTION: ENGINE 0x1080B4F0
// FUNCTION: ENGINE 0x1080B500
// FUNCTION: ENGINE 0x1080B520
// FUNCTION: ENGINE 0x1080B540
// FUNCTION: ENGINE 0x1080B550
// FUNCTION: ENGINE 0x1080B570
// FUNCTION: ENGINE 0x1080B590
// FUNCTION: ENGINE 0x1080B8C0
// FUNCTION: ENGINE 0x1080B8F0
// FUNCTION: ENGINE 0x1080B910
// FUNCTION: ENGINE 0x1080B940
// FUNCTION: ENGINE 0x1080B960
// FUNCTION: ENGINE 0x1080B9A0

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x1080A740
// FUNCTION: ENGINE 0x1080AB70
// FUNCTION: ENGINE 0x1080AEF0
// FUNCTION: ENGINE 0x1080B320
// FUNCTION: ENGINE 0x1080B340
