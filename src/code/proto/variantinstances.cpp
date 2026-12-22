// The instances of proto::Variant the AI helpers use (the tables of type discriminators with their statics, the
// discriminators' vftable slots and the constructors for each held type). No assert path names the unit; the file name
// is a guess.
#include "code/core/name.h"
#include "code/engine/gameobject/gameobjecthandle.h"
#include "code/math/obb.h"
#include "code/math/sphere.h"
#include "code/math/vector.h"
#include "code/proto/variant.h"

namespace
{
	typedef proto::Variant<float, math::OBB> FloatOBBVariant;
	typedef proto::Variant<math::Sphere, math::OBB> SphereOBBVariant;
	typedef proto::Variant<math::Vector, float, int, core::Name<core::CaseSensitiveKey>, engine::GameObjectHandle,
		bool> ValueVariant;
}

template class proto::Variant<float, math::OBB>;
template FloatOBBVariant::TypeDiscriminator* FloatOBBVariant::GetDiscriminator<float>();
template FloatOBBVariant::TypeDiscriminator* FloatOBBVariant::GetDiscriminator<math::OBB>();
template FloatOBBVariant::TypeDiscriminator* FloatOBBVariant::GetDiscriminator<proto::NilVariant>();
template void FloatOBBVariant::Construct<float>(const float&);
template void FloatOBBVariant::Construct<math::OBB>(const math::OBB&);

template class proto::Variant<math::Sphere, math::OBB>;
template SphereOBBVariant::TypeDiscriminator* SphereOBBVariant::GetDiscriminator<math::Sphere>();
template SphereOBBVariant::TypeDiscriminator* SphereOBBVariant::GetDiscriminator<math::OBB>();
template SphereOBBVariant::TypeDiscriminator* SphereOBBVariant::GetDiscriminator<proto::NilVariant>();
template void SphereOBBVariant::Construct<math::Sphere>(const math::Sphere&);
template void SphereOBBVariant::Construct<math::OBB>(const math::OBB&);
template SphereOBBVariant& SphereOBBVariant::Assign(const SphereOBBVariant&);
template SphereOBBVariant::Variant(const math::Sphere&);
template SphereOBBVariant::Variant(const math::OBB&);
template SphereOBBVariant& SphereOBBVariant::operator=<math::Sphere>(const math::Sphere&);
template SphereOBBVariant& SphereOBBVariant::operator=<math::OBB>(const math::OBB&);

template class proto::Variant<math::Vector, float, int, core::Name<core::CaseSensitiveKey>, engine::GameObjectHandle,
	bool>;
template ValueVariant::TypeDiscriminator* ValueVariant::GetDiscriminator<math::Vector>();
template ValueVariant::TypeDiscriminator* ValueVariant::GetDiscriminator<float>();
template ValueVariant::TypeDiscriminator* ValueVariant::GetDiscriminator<int>();
template ValueVariant::TypeDiscriminator* ValueVariant::GetDiscriminator<core::Name<core::CaseSensitiveKey> >();
template ValueVariant::TypeDiscriminator* ValueVariant::GetDiscriminator<engine::GameObjectHandle>();
template ValueVariant::TypeDiscriminator* ValueVariant::GetDiscriminator<bool>();
template ValueVariant::TypeDiscriminator* ValueVariant::GetDiscriminator<proto::NilVariant>();
template void ValueVariant::Construct<math::Vector>(const math::Vector&);
template void ValueVariant::Construct<float>(const float&);
template void ValueVariant::Construct<core::Name<core::CaseSensitiveKey> >(const core::Name<core::CaseSensitiveKey>&);
template void ValueVariant::Construct<engine::GameObjectHandle>(const engine::GameObjectHandle&);
template void ValueVariant::Construct<bool>(const bool&);
template ValueVariant& ValueVariant::operator=<math::Vector>(const math::Vector&);
template ValueVariant& ValueVariant::operator=<float>(const float&);
template ValueVariant& ValueVariant::operator=<core::Name<core::CaseSensitiveKey> >(const core::Name<core::CaseSensitiveKey>&);
template ValueVariant& ValueVariant::operator=<engine::GameObjectHandle>(const engine::GameObjectHandle&);
template ValueVariant& ValueVariant::operator=<bool>(const bool&);


// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10367C40
// FUNCTION: ENGINE 0x10367C50
// FUNCTION: ENGINE 0x10367CC0
// FUNCTION: ENGINE 0x10369460
// FUNCTION: ENGINE 0x10369470
// FUNCTION: ENGINE 0x10369480
// FUNCTION: ENGINE 0x10369490
// FUNCTION: ENGINE 0x103694B0
// FUNCTION: ENGINE 0x103694C0
// FUNCTION: ENGINE 0x103694D0
// FUNCTION: ENGINE 0x103694E0
// FUNCTION: ENGINE 0x10369500
// FUNCTION: ENGINE 0x10369510
// FUNCTION: ENGINE 0x10369520
// FUNCTION: ENGINE 0x10369530
// FUNCTION: ENGINE 0x103745C0
// FUNCTION: ENGINE 0x103745F0
// FUNCTION: ENGINE 0x10374620
// FUNCTION: ENGINE 0x103768A0
// FUNCTION: ENGINE 0x10376AB0
// FUNCTION: ENGINE 0x10377600
// FUNCTION: ENGINE 0x10377620
// FUNCTION: ENGINE 0x10377680
// FUNCTION: ENGINE 0x10377C50
// FUNCTION: ENGINE 0x1037BE40
// FUNCTION: ENGINE 0x1037BF70
// FUNCTION: ENGINE 0x1037D0F0
// FUNCTION: ENGINE 0x1037D100
// FUNCTION: ENGINE 0x1037D110
// FUNCTION: ENGINE 0x1037D120
// FUNCTION: ENGINE 0x1037D150
// FUNCTION: ENGINE 0x1037D160
// FUNCTION: ENGINE 0x1037D170
// FUNCTION: ENGINE 0x1037D180
// FUNCTION: ENGINE 0x1037D190
// FUNCTION: ENGINE 0x1037D1A0
// FUNCTION: ENGINE 0x1037D1B0
// FUNCTION: ENGINE 0x1037D220
// FUNCTION: ENGINE 0x1037EA60
// FUNCTION: ENGINE 0x1037EA90
// FUNCTION: ENGINE 0x1037EAC0
// FUNCTION: ENGINE 0x1037EAE0
// FUNCTION: ENGINE 0x1037FB50
// FUNCTION: ENGINE 0x1037FD70
// FUNCTION: ENGINE 0x1037FED0
// FUNCTION: ENGINE 0x1037FFA0
// FUNCTION: ENGINE 0x10380010
// FUNCTION: ENGINE 0x103806C0
// FUNCTION: ENGINE 0x10380700
// FUNCTION: ENGINE 0x10380770
// FUNCTION: ENGINE 0x10380790
// FUNCTION: ENGINE 0x103807B0
// FUNCTION: ENGINE 0x103807F0
// FUNCTION: ENGINE 0x10381FE0
// FUNCTION: ENGINE 0x1038AD10
// FUNCTION: ENGINE 0x1038ADA0
// FUNCTION: ENGINE 0x1038AE40
// FUNCTION: ENGINE 0x1038AF70
// FUNCTION: ENGINE 0x1038AF80
// FUNCTION: ENGINE 0x1038AF90
// FUNCTION: ENGINE 0x1038AFA0
// FUNCTION: ENGINE 0x1038AFD0
// FUNCTION: ENGINE 0x1038AFE0
// FUNCTION: ENGINE 0x1038AFF0
// FUNCTION: ENGINE 0x1038B000
// FUNCTION: ENGINE 0x1038B020
// FUNCTION: ENGINE 0x1038B030
// FUNCTION: ENGINE 0x1038B040
// FUNCTION: ENGINE 0x1038B050
// FUNCTION: ENGINE 0x1038B070
// FUNCTION: ENGINE 0x1038B080
// FUNCTION: ENGINE 0x1038B090
// FUNCTION: ENGINE 0x1038B0B0
// FUNCTION: ENGINE 0x1038B0C0
// FUNCTION: ENGINE 0x1038B0D0
// FUNCTION: ENGINE 0x1038B0E0
// FUNCTION: ENGINE 0x1038B100
// FUNCTION: ENGINE 0x1038B110
// FUNCTION: ENGINE 0x1038B120
// FUNCTION: ENGINE 0x1038B130
// FUNCTION: ENGINE 0x1038B150
// FUNCTION: ENGINE 0x1038B160
// FUNCTION: ENGINE 0x1038B170
// FUNCTION: ENGINE 0x1038B180
// FUNCTION: ENGINE 0x1038B190
// FUNCTION: ENGINE 0x1038B1C0
// FUNCTION: ENGINE 0x1038B1F0
// FUNCTION: ENGINE 0x1038B220
// FUNCTION: ENGINE 0x1038B250
// FUNCTION: ENGINE 0x1038B260
// FUNCTION: ENGINE 0x1038B290
// FUNCTION: ENGINE 0x1038B2C0
// FUNCTION: ENGINE 0x1038B2F0
// FUNCTION: ENGINE 0x1038B530
// FUNCTION: ENGINE 0x1038B560
// FUNCTION: ENGINE 0x1038B580
// FUNCTION: ENGINE 0x1038B5E0
// FUNCTION: ENGINE 0x1038B640
// FUNCTION: ENGINE 0x1038B6A0
// FUNCTION: ENGINE 0x1038B700
// FUNCTION: ENGINE 0x1038B7A0
// FUNCTION: ENGINE 0x1038B7E0
// FUNCTION: ENGINE 0x1038B820
// FUNCTION: ENGINE 0x1038B860
// FUNCTION: ENGINE 0x1038B8A0

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x100F8350


// FUNCTION: ENGINE 0x1037BEC0
void Unknown1037BEC0()
{
}


// FUNCTION: ENGINE 0x1037BF50
void Unknown1037BF50()
{
}


// FUNCTION: ENGINE 0x1037EB60
void Unknown1037EB60()
{
}


// FUNCTION: ENGINE 0x1037FD60
void Unknown1037FD60()
{
}


// FUNCTION: ENGINE 0x103679C0
void Unknown103679C0()
{
}


// FUNCTION: ENGINE 0x10367A20
void Unknown10367A20()
{
}


// FUNCTION: ENGINE 0x10367A30
void Unknown10367A30()
{
}


// FUNCTION: ENGINE 0x10367A40
void Unknown10367A40()
{
}


// FUNCTION: ENGINE 0x10367C20
int Unknown10367C20()
{
	return 20;
}


// FUNCTION: ENGINE 0x1037BE30
void Unknown1037BE30()
{
}


// FUNCTION: ENGINE 0x1037BFA0
void Unknown1037BFA0()
{
}


// FUNCTION: ENGINE 0x1037BFB0
void Unknown1037BFB0()
{
}


// FUNCTION: ENGINE 0x1037BFC0
void Unknown1037BFC0()
{
}


// FUNCTION: ENGINE 0x1037BFF0
void Unknown1037BFF0()
{
}


// FUNCTION: ENGINE 0x1037C000
void Unknown1037C000()
{
}


// FUNCTION: ENGINE 0x1037C010
void Unknown1037C010()
{
}


// FUNCTION: ENGINE 0x10382010
int Unknown10382010()
{
	return 50;
}


// FUNCTION: ENGINE 0x10382080
int Unknown10382080()
{
	return 5;
}


// FUNCTION: ENGINE 0x103820F0
int Unknown103820F0()
{
	return 50;
}


// FUNCTION: ENGINE 0x1038AE30
void Unknown1038AE30()
{
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x103ED1A0
