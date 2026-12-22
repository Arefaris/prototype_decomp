// The constraints of ravenphysics and the reflection of them (the assert path of the unit is
// code/ravenphysics/constraints/src/constraints.cpp).
#include "code/content/vectormetatype.h"
#include "code/math/sincos.h"
#include "code/ravenphysics/broadphase/broadphasedetector.h"
#include "code/ravenphysics/constraints/constraints.h"
#include "code/ravenphysics/physicsobject.h"

namespace ravenphysics
{
	// The functions the constraint solver picks by constraint type: three tables filled at start-up (names guessed)
	typedef void (*ConstraintFunction)();
	// 0x110BE078
	extern ConstraintFunction gConstraintFunctionsA[22];
	// 0x110BE0D0
	extern ConstraintFunction gConstraintFunctionsB[22];
	// 0x1127CD00
	extern ConstraintFunction gConstraintFunctionsC[22];

	void Unknown1065CE60();
	void Unknown1065CE70();
	void Unknown1065CE80();
	void Unknown1065CEF0();
	void Unknown1065CF60();
	void Unknown1065CF70();
	void Unknown1065D040();
	void Unknown1065D050();
	void Unknown1065D060();
	void Unknown1065D070();
	void Unknown1065D0D0();
	void Unknown1065D100();
	void Unknown1065D110();
	void Unknown1065D120();
	void Unknown1065D130();
	void Unknown1065D140();
	void Unknown1065D150();
	void Unknown1065D160();
	void Unknown1065D170();
	void Unknown1065D1A0();
	void Unknown1065D1B0();
	void Unknown1065D1C0();
	void Unknown1065D1D0();
	void Unknown1065D1E0();
	void Unknown1065D1F0();
	void Unknown1065D200();
	void Unknown1065D210();
	void Unknown1065D220();
	void Unknown106A1520();
	void Unknown106A0B30();
	void Unknown106A01D0();
	void Unknown1069FDA0();
	void Unknown1069F980();
	void Unknown1069F5C0();
	void Unknown1069ED90();
	void Unknown1069DDC0();
	void Unknown1069D320();
	void Unknown1069CA70();
	void Unknown1069C730();
	void Unknown1069C230();
	void Unknown1069BA60();
	void Unknown1069B230();
	void Unknown1069ABF0();
	void Unknown10699FA0();
	void Unknown10699390();
	void Unknown106980B0();
	void Unknown10696C20();
	void Unknown10696290();
	void Unknown10695A50();
	void Unknown10695650();
	void Unknown1065E580();
	void Unknown1065CDF0();
	void Unknown1065CE20();
	void Unknown1065CE90();
	void Unknown1065CEB0();
	void Unknown1065CF00();
	void Unknown1065CF20();
	void Unknown1065CF40();
	void Unknown1065CF80();
	void Unknown1065CFA0();
	void Unknown1065CFF0();
	void Unknown1065D080();
	void Unknown1065D0E0();
	void Unknown1065D180();
	void Unknown1065E6B0();
	void Unknown1065D230();
}

namespace ravenphysics
{
	extern const CollisionHandle gInvalidCollisionHandle;

	// FUNCTION: ENGINE 0x1065CDE0
	void PhysicsJoint::SetQuery(const void* query)
	{
		if (unknown10 == 0)
		{
			Slot5(query);
		}
	}

	// FUNCTION: ENGINE 0x1065D250
	void Unknown1065D250()
	{
		gConstraintFunctionsA[0] = Unknown106A1520;
		gConstraintFunctionsA[1] = Unknown106A0B30;
		gConstraintFunctionsA[2] = Unknown106A01D0;
		gConstraintFunctionsA[3] = Unknown1069FDA0;
		gConstraintFunctionsA[4] = Unknown1069F980;
		gConstraintFunctionsA[5] = Unknown1069F5C0;
		gConstraintFunctionsA[6] = Unknown1069ED90;
		gConstraintFunctionsA[7] = Unknown1069DDC0;
		gConstraintFunctionsA[8] = Unknown1069D320;
		gConstraintFunctionsA[9] = Unknown1069CA70;
		gConstraintFunctionsA[10] = Unknown1069C730;
		gConstraintFunctionsA[11] = Unknown1069C230;
		gConstraintFunctionsA[12] = Unknown1069BA60;
		gConstraintFunctionsA[13] = Unknown1069B230;
		gConstraintFunctionsA[14] = Unknown1069ABF0;
		gConstraintFunctionsA[15] = Unknown10699FA0;
		gConstraintFunctionsA[16] = Unknown10699390;
		gConstraintFunctionsA[17] = Unknown106980B0;
		gConstraintFunctionsA[18] = Unknown10696C20;
		gConstraintFunctionsA[19] = Unknown10696290;
		gConstraintFunctionsA[20] = Unknown10695A50;
		gConstraintFunctionsA[21] = Unknown10695650;
	}

	// FUNCTION: ENGINE 0x1065E3E0
	// EQUIVALENT: the same stores in the same order; the engine keeps the kind in cx and minus one in edx, ours the other way round, 46.8 %
	Constraint::Constraint(int newKind)
	{
		handle.value = 0xffffffff;
		kind = (unsigned short)newKind;
		unknownC = 0;
		first.value = 0xffffffff;
		second.value = 0xffffffff;
		detector = 0;
		firstObject = 0;
		secondObject = 0;
	}

	// FUNCTION: ENGINE 0x1065CD80
	Constraint::~Constraint()
	{
		if (handle.IsValid())
		{
			gCollisionObjectTable->Remove(&handle);
		}
	}

	// The reflection of the bases' casters, kept as out-of-line instances
	template struct content::BaseClassCasterImpl<Constraint, ConstraintInsideOfSphere>;

	// FUNCTION: ENGINE 0x1065E430
	void Constraint::Register()
	{
		gCollisionObjectTable->Add(this, &handle);
	}

	// FUNCTION: ENGINE 0x1065E450
	void Constraint::SetObject(int side, const CollisionHandle* newHandle)
	{
		CollisionObject* old = (&firstObject)[side];
		(&first)[side] = *newHandle;
		(&firstObject)[side] = newHandle->value != gInvalidCollisionHandle.value
			? static_cast<CollisionObject*>(gCollisionObjectTable->entries.begin[newHandle->index].object) : 0;
		if (detector != 0)
		{
			static_cast<BroadPhaseDetector*>(detector)->ReleaseConstraintRef(old);
			static_cast<BroadPhaseDetector*>(detector)->AddConstraintRef((&firstObject)[side]);
			static_cast<BroadPhaseDetector*>(detector)->UpdateConstraint(this);
		}
	}

	// FUNCTION: ENGINE 0x1065E5D0
	void Unknown1065E5D0()
	{
		gConstraintFunctionsB[0] = Unknown1065E580;
		gConstraintFunctionsB[1] = Unknown1065CDF0;
		gConstraintFunctionsB[2] = Unknown1065CE20;
		gConstraintFunctionsB[3] = Unknown1065CE60;
		gConstraintFunctionsB[4] = Unknown1065CE70;
		gConstraintFunctionsB[5] = Unknown1065CE80;
		gConstraintFunctionsB[6] = Unknown1065CE90;
		gConstraintFunctionsB[7] = Unknown1065CEB0;
		gConstraintFunctionsB[8] = Unknown1065CEF0;
		gConstraintFunctionsB[9] = Unknown1065CF00;
		gConstraintFunctionsB[10] = Unknown1065CF20;
		gConstraintFunctionsB[11] = Unknown1065CF40;
		gConstraintFunctionsB[12] = Unknown1065CF60;
		gConstraintFunctionsB[13] = Unknown1065CF70;
		gConstraintFunctionsB[14] = Unknown1065CF80;
		gConstraintFunctionsB[15] = Unknown1065CFA0;
		gConstraintFunctionsB[16] = Unknown1065CFF0;
		gConstraintFunctionsB[17] = Unknown1065D040;
		gConstraintFunctionsB[18] = Unknown1065D050;
		gConstraintFunctionsB[19] = Unknown1065D060;
		gConstraintFunctionsB[20] = Unknown1065D070;
		gConstraintFunctionsB[21] = Unknown1065D080;
	}

	// FUNCTION: ENGINE 0x1065E6D0
	void Unknown1065E6D0()
	{
		gConstraintFunctionsC[0] = Unknown1065D0D0;
		gConstraintFunctionsC[1] = Unknown1065D0E0;
		gConstraintFunctionsC[2] = Unknown1065D100;
		gConstraintFunctionsC[3] = Unknown1065D110;
		gConstraintFunctionsC[4] = Unknown1065D120;
		gConstraintFunctionsC[5] = Unknown1065D130;
		gConstraintFunctionsC[6] = Unknown1065D140;
		gConstraintFunctionsC[7] = Unknown1065D150;
		gConstraintFunctionsC[8] = Unknown1065D160;
		gConstraintFunctionsC[9] = Unknown1065D170;
		gConstraintFunctionsC[10] = Unknown1065D180;
		gConstraintFunctionsC[11] = Unknown1065E6B0;
		gConstraintFunctionsC[12] = Unknown1065D1A0;
		gConstraintFunctionsC[13] = Unknown1065D1B0;
		gConstraintFunctionsC[14] = Unknown1065D1C0;
		gConstraintFunctionsC[15] = Unknown1065D1D0;
		gConstraintFunctionsC[16] = Unknown1065D1E0;
		gConstraintFunctionsC[17] = Unknown1065D1F0;
		gConstraintFunctionsC[18] = Unknown1065D200;
		gConstraintFunctionsC[19] = Unknown1065D210;
		gConstraintFunctionsC[20] = Unknown1065D220;
		gConstraintFunctionsC[21] = Unknown1065D230;
	}

	// FUNCTION: ENGINE 0x10661540
	content::ClassInfo* ConstraintInsideOfSphere::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "ravenphysics::ConstraintInsideOfSphere";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10661580
	ConstraintInsideOfSphere::ConstraintInsideOfSphere() :
		Constraint(12),
		pointA(0.0f, 0.0f, 0.0f),
		pointB(0.0f, 0.0f, 0.0f),
		sphereRadius(1.0f),
		unknown40(1e12f),
		unknown44(1e12f)
	{
	}

	// FUNCTION: ENGINE 0x106615F0
	ConstraintInsideOfSphere::ConstraintInsideOfSphere(const CollisionHandle* first, const CollisionHandle* second) :
		Constraint(first, second, 12),
		pointA(0.0f, 0.0f, 0.0f),
		pointB(0.0f, 0.0f, 0.0f),
		sphereRadius(1.0f),
		unknown40(1e12f),
		unknown44(1e12f)
	{
	}

	// FUNCTION: ENGINE 0x10661660
	void ConstraintInsideOfSphere::SetPointA(const math::Vector* point)
	{
		pointA.x = point->x;
		pointA.y = point->y;
		pointA.z = point->z;
	}

	// FUNCTION: ENGINE 0x10661680
	void ConstraintInsideOfSphere::SetPointB(const math::Vector* point)
	{
		pointB.x = point->x;
		pointB.y = point->y;
		pointB.z = point->z;
	}

	// FUNCTION: ENGINE 0x106616A0
	void ConstraintInsideOfSphere::SetSphereRadius(float value)
	{
		sphereRadius = value;
	}

	// FUNCTION: ENGINE 0x106616B0
	void ConstraintInsideOfSphere::SetUnknown40(float value)
	{
		unknown40 = value;
	}

	// FUNCTION: ENGINE 0x106616C0
	void ConstraintInsideOfSphere::SetUnknown44(float value)
	{
		unknown44 = value;
	}

	// FUNCTION: ENGINE 0x106616D0
	unsigned short ConstraintInsideOfSphere::GetKind(int unused)
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x106616E0
	// EQUIVALENT: the same products; the engine loads the stored value ahead of the scale component for y and z, ours the scale first, 30.5 %
	void ConstraintInsideOfSphere::ScaleBy(const math::Vector* scale)
	{
		Multiply(pointA, *scale);
		Multiply(pointB, *scale);
	}

#define CONSTRAINT_VECTOR_MEMBER(Class, index, member) \
	{ content::GetMemberVectorMetaType<Class, index>("p"), (int)&((Class*)0)->member, #member }
#define CONSTRAINT_FLOAT_MEMBER(Class, index, member) \
	{ content::GetMemberPrimitiveMetaType<Class, float, index>("p"), \
		content::MemberOffset(&((Class*)0)->member, (int)&((Class*)0)->member), #member }

	// FUNCTION: ENGINE 0x10661850
	content::MemberList* ConstraintInsideOfSphere::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<Constraint>();
		static content::BaseClassCasterImpl<Constraint, ConstraintInsideOfSphere> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			CONSTRAINT_VECTOR_MEMBER(ConstraintInsideOfSphere, 0, pointA),
			CONSTRAINT_VECTOR_MEMBER(ConstraintInsideOfSphere, 1, pointB),
			CONSTRAINT_FLOAT_MEMBER(ConstraintInsideOfSphere, 2, sphereRadius)
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	template struct content::BaseClassCasterImpl<Constraint, ConstraintInsideOfCone>;

	// FUNCTION: ENGINE 0x1066AB00
	content::ClassInfo* ConstraintInsideOfCone::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "ConstraintInsideOfCone";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1066AB40
	ConstraintInsideOfCone::ConstraintInsideOfCone() :
		Constraint(11),
		axisA(0.0f, 1.0f, 0.0f),
		axisALocal(0.0f, 1.0f, 0.0f),
		axisB(0.0f, 1.0f, 0.0f),
		sine(1.0f),
		cosine(0.0f)
	{
		flag = false;
		unknown50 = 0.0f;
		unknown54 = 0.0f;
	}

	// FUNCTION: ENGINE 0x1066ABC0
	ConstraintInsideOfCone::ConstraintInsideOfCone(const CollisionHandle* first, const CollisionHandle* second) :
		Constraint(first, second, 11),
		axisA(0.0f, 1.0f, 0.0f),
		axisALocal(0.0f, 1.0f, 0.0f),
		axisB(0.0f, 1.0f, 0.0f),
		sine(1.0f),
		cosine(0.0f)
	{
		flag = false;
		unknown50 = 0.0f;
		unknown54 = 0.0f;
	}

	// FUNCTION: ENGINE 0x1066AC40
	void ConstraintInsideOfCone::Rotate(const math::Matrix* matrix)
	{
		matrix->Rotate(axisALocal, axisA);
	}

	// FUNCTION: ENGINE 0x1066AC60
	unsigned short ConstraintInsideOfCone::GetKind(int unused)
	{
		return 1;
	}

	// FUNCTION: ENGINE 0x1066AC70
	bool ConstraintInsideOfCone::GetFlag() const
	{
		return flag;
	}

	// FUNCTION: ENGINE 0x1066AC80
	void ConstraintInsideOfCone::ClearFlag()
	{
		flag = false;
	}

	// FUNCTION: ENGINE 0x1066AC90
	void ConstraintInsideOfCone::SetConeAngle(float angle)
	{
		math::SinCos(angle, &sine, &cosine);
	}

	// FUNCTION: ENGINE 0x1066AAD0
	__declspec(naked) float ConstraintInsideOfCone::GetConeAngle() const
	{
		__asm
		{
			fld dword ptr [ecx]ConstraintInsideOfCone.sine
			fld dword ptr [ecx]ConstraintInsideOfCone.cosine
			fpatan
			ret
		}
	}

	// FUNCTION: ENGINE 0x1066AAE0
	const math::Vector* ConstraintInsideOfCone::GetAxisA() const
	{
		return &axisA;
	}

	// FUNCTION: ENGINE 0x1066AAF0
	const math::Vector* ConstraintInsideOfCone::GetAxisB() const
	{
		return &axisB;
	}

	// FUNCTION: ENGINE 0x1066ACC0
	void ConstraintInsideOfCone::SetAxisA(const math::Vector* axis)
	{
		math::Vector* target = &axisA;
		target->x = axis->x;
		target->y = axis->y;
		target->z = axis->z;
		target->Normalize();
		axisALocal.x = target->x;
		axisALocal.y = target->y;
		axisALocal.z = target->z;
	}

	// FUNCTION: ENGINE 0x1066AD00
	void ConstraintInsideOfCone::SetAxisB(const math::Vector* axis)
	{
		math::Vector* target = &axisB;
		target->x = axis->x;
		target->y = axis->y;
		target->z = axis->z;
		target->Normalize();
	}

	// FUNCTION: ENGINE 0x1066AF80
	content::MemberList* ConstraintInsideOfCone::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<Constraint>();
		static content::BaseClassCasterImpl<Constraint, ConstraintInsideOfCone> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType(&ConstraintInsideOfCone::GetConeAngle, &ConstraintInsideOfCone::SetConeAngle,
				"p"), 0, "coneAngle" },
			{ content::GetMemberVectorMetaType<ConstraintInsideOfCone, 0>(&ConstraintInsideOfCone::GetAxisA, &ConstraintInsideOfCone::SetAxisA,
				"p"), 0, "axisA" },
			{ content::GetMemberVectorMetaType<ConstraintInsideOfCone, 1>(&ConstraintInsideOfCone::GetAxisB, &ConstraintInsideOfCone::SetAxisB,
				"p"), 0, "axisB" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	// Kept copies: the destructor, the casters and meta type getters of the reflection above, and the scalar deleting
	// destructor
	// FUNCTION: ENGINE 0x106615E0
	// FUNCTION: ENGINE 0x10661750
	// FUNCTION: ENGINE 0x10661780
	// FUNCTION: ENGINE 0x106617C0
	// FUNCTION: ENGINE 0x106617F0
	// FUNCTION: ENGINE 0x10661810

	// FUNCTION: ENGINE 0x1066ABB0
	// FUNCTION: ENGINE 0x1066AD40
	// FUNCTION: ENGINE 0x1066AD70
	// FUNCTION: ENGINE 0x1066AD90
	// FUNCTION: ENGINE 0x1066ADB0
	// FUNCTION: ENGINE 0x1066ADC0
	// FUNCTION: ENGINE 0x1066ADE0
	// FUNCTION: ENGINE 0x1066AE00
	// FUNCTION: ENGINE 0x1066AE10
	// FUNCTION: ENGINE 0x1066AE30
	// FUNCTION: ENGINE 0x1066AEA0
	// FUNCTION: ENGINE 0x1066AF10

	// FUNCTION: ENGINE 0x1065CD10
	content::MemberList* Constraint::GetMembers()
	{
		static content::MemberList sList;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1065CCD0
	content::ClassInfo* Constraint::GetClassInfo()
	{
	static content::ClassInfo sInfo;
	sInfo.version = 1;
	sInfo.name = "ravenphysics::Constraint";
	sInfo.code = "p";
	return &sInfo;
}

	// FUNCTION: ENGINE 0x1065CE60
	void Unknown1065CE60()
	{
	}

	// FUNCTION: ENGINE 0x1065CE70
	void Unknown1065CE70()
	{
	}

	// FUNCTION: ENGINE 0x1065CE80
	void Unknown1065CE80()
	{
	}

	// FUNCTION: ENGINE 0x1065CEF0
	void Unknown1065CEF0()
	{
	}

	// FUNCTION: ENGINE 0x1065CF60
	void Unknown1065CF60()
	{
	}

	// FUNCTION: ENGINE 0x1065CF70
	void Unknown1065CF70()
	{
	}

	// FUNCTION: ENGINE 0x1065D040
	void Unknown1065D040()
	{
	}

	// FUNCTION: ENGINE 0x1065D050
	void Unknown1065D050()
	{
	}

	// FUNCTION: ENGINE 0x1065D060
	void Unknown1065D060()
	{
	}

	// FUNCTION: ENGINE 0x1065D070
	void Unknown1065D070()
	{
	}

	// FUNCTION: ENGINE 0x1065D0D0
	void Unknown1065D0D0()
	{
	}

	// FUNCTION: ENGINE 0x1065D100
	void Unknown1065D100()
	{
	}

	// FUNCTION: ENGINE 0x1065D110
	void Unknown1065D110()
	{
	}

	// FUNCTION: ENGINE 0x1065D120
	void Unknown1065D120()
	{
	}

	// FUNCTION: ENGINE 0x1065D130
	void Unknown1065D130()
	{
	}

	// FUNCTION: ENGINE 0x1065D140
	void Unknown1065D140()
	{
	}

	// FUNCTION: ENGINE 0x1065D150
	void Unknown1065D150()
	{
	}

	// FUNCTION: ENGINE 0x1065D160
	void Unknown1065D160()
	{
	}

	// FUNCTION: ENGINE 0x1065D170
	void Unknown1065D170()
	{
	}

	// FUNCTION: ENGINE 0x1065D1A0
	void Unknown1065D1A0()
	{
	}

	// FUNCTION: ENGINE 0x1065D1B0
	void Unknown1065D1B0()
	{
	}

	// FUNCTION: ENGINE 0x1065D1C0
	void Unknown1065D1C0()
	{
	}

	// FUNCTION: ENGINE 0x1065D1D0
	void Unknown1065D1D0()
	{
	}

	// FUNCTION: ENGINE 0x1065D1E0
	void Unknown1065D1E0()
	{
	}

	// FUNCTION: ENGINE 0x1065D1F0
	void Unknown1065D1F0()
	{
	}

	// FUNCTION: ENGINE 0x1065D200
	void Unknown1065D200()
	{
	}

	// FUNCTION: ENGINE 0x1065D210
	void Unknown1065D210()
	{
	}

	// FUNCTION: ENGINE 0x1065D220
	void Unknown1065D220()
	{
	}

	// FUNCTION: ENGINE 0x10661530
	void Unknown10661530()
	{
	}
}

namespace ravenphysics
{
	// The meta types of the constraints, built on first use (the loader of the physics objects asks for them)
	// 0x1127CD58 (name guess)
	extern bool gConstraintsUnknown1127CD58;

	// FUNCTION: ENGINE 0x1065D330
	void Unknown1065D330()
	{
		gConstraintsUnknown1127CD58 = true;
	}

	// FUNCTION: ENGINE 0x1065D3D0
	content::ClassMetaType* GetBallInSocketMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintBallInSocket::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintBallInSocket::GetMembers());
		}
		return sType;
	}

	// FUNCTION: ENGINE 0x1065D510
	content::ClassMetaType* GetPerpendicular2AxesMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintPerpendicular2Axes::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintPerpendicular2Axes::GetMembers());
		}
		return sType;
	}

	// FUNCTION: ENGINE 0x1065D5B0
	content::ClassMetaType* GetHingeMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintHinge::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintHinge::GetMembers());
		}
		return sType;
	}

	// FUNCTION: ENGINE 0x1065D830
	content::ClassMetaType* GetSliderMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintSlider::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintSlider::GetMembers());
		}
		return sType;
	}

	// FUNCTION: ENGINE 0x1065D8D0
	content::ClassMetaType* GetInsideOfConeMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintInsideOfCone::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintInsideOfCone::GetMembers());
		}
		return sType;
	}

	// FUNCTION: ENGINE 0x1065D970
	content::ClassMetaType* GetInsideOfSphereMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintInsideOfSphere::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintInsideOfSphere::GetMembers());
		}
		return sType;
	}

	// FUNCTION: ENGINE 0x1065DA10
	content::ClassMetaType* GetAngularVelocityMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintAngularVelocity::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintAngularVelocity::GetMembers());
		}
		return sType;
	}

	// FUNCTION: ENGINE 0x1065DBF0
	content::ClassMetaType* GetAngularSpringMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintAngularSpring::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintAngularSpring::GetMembers());
		}
		return sType;
	}

	// FUNCTION: ENGINE 0x1065DD30
	content::ClassMetaType* GetSpringAlongAxisMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintSpringAlongAxis::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintSpringAlongAxis::GetMembers());
		}
		return sType;
	}

	// FUNCTION: ENGINE 0x1065DDD0
	content::ClassMetaType* GetAlign2AxesMetaType()
	{
		static content::ClassMetaType* sType;
		if (sType == 0)
		{
			static content::ClassMetaType sStorage(ConstraintAlign2Axes::GetClassInfo());
			sType = &sStorage;
			sStorage.SetMembers(ConstraintAlign2Axes::GetMembers());
		}
		return sType;
	}
}

// The lazily built reflection types of the constraint classes, kept as out-of-line instances
// FUNCTION: ENGINE 0x1065D470
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintUniversalJoint>();
// FUNCTION: ENGINE 0x1065D650
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintFixDistance>();
// FUNCTION: ENGINE 0x1065D6F0
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintFixDistanceAlongAxis>();
// FUNCTION: ENGINE 0x1065D790
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintRigidJoint>();
// FUNCTION: ENGINE 0x1065DAB0
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintLinearVelocity>();
// FUNCTION: ENGINE 0x1065DB50
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintAngularFriction>();
// FUNCTION: ENGINE 0x1065DC90
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintSpring>();
// FUNCTION: ENGINE 0x1065DE70
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintPoweredConstraint>();
// FUNCTION: ENGINE 0x1065DF10
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintPoweredLinearConstraint>();
// FUNCTION: ENGINE 0x1065DFB0
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintDeformableOrientation>();
// FUNCTION: ENGINE 0x1065E050
template content::ClassMetaType* content::GetClassMetaType<ravenphysics::ConstraintDeformableFixDistanceAlongAxis>();

// The getter / setter helpers of the cone's reflection, kept as out-of-line instances
template class PrimitiveMemberGetSetter<ravenphysics::ConstraintInsideOfCone, float>;
template class VectorMemberGetSetter<ravenphysics::ConstraintInsideOfCone>;

// Kept copies of inline functions and template members this unit makes (compiler-made or header-defined, so the
// annotations stand without a definition)
// FUNCTION: ENGINE 0x106617B0
// FUNCTION: ENGINE 0x1066AD30
// FUNCTION: ENGINE 0x10069C10
// FUNCTION: ENGINE 0x1065E410

namespace ravenphysics
{
	// The handle a factory of hinge.cpp answers, from the new constraint's own (one copy for each class; the second argument is the
	// class's kind and is not used by the copies; names unknown)
	// FUNCTION: ENGINE 0x1065A370
	CollisionHandle Unknown1065A370(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A3E0
	CollisionHandle Unknown1065A3E0(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A450
	CollisionHandle Unknown1065A450(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A4C0
	CollisionHandle Unknown1065A4C0(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A530
	CollisionHandle Unknown1065A530(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A5A0
	CollisionHandle Unknown1065A5A0(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A610
	CollisionHandle Unknown1065A610(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A680
	CollisionHandle Unknown1065A680(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A6F0
	CollisionHandle Unknown1065A6F0(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A760
	CollisionHandle Unknown1065A760(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A7D0
	CollisionHandle Unknown1065A7D0(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A840
	CollisionHandle Unknown1065A840(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A8B0
	CollisionHandle Unknown1065A8B0(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A920
	CollisionHandle Unknown1065A920(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065A990
	CollisionHandle Unknown1065A990(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065AA00
	CollisionHandle Unknown1065AA00(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065AA70
	CollisionHandle Unknown1065AA70(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065AAE0
	CollisionHandle Unknown1065AAE0(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065AB50
	CollisionHandle Unknown1065AB50(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065ABC0
	CollisionHandle Unknown1065ABC0(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x1065AC30
	CollisionHandle Unknown1065AC30(const CollisionHandle& handle, int kind)
	{
		return handle;
	}

	// FUNCTION: ENGINE 0x102F3890 @ public: __thiscall content::VectorMetaTypeGetSet::VectorMetaTypeGetSet(struct content::VectorMetaTypeGetSetter *,char const *)
}
