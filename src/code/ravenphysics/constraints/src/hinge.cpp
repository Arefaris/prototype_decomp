// The ball-in-socket, align-two-axes and hinge constraints and the reflection of them (the assert path of the unit is
// code/ravenphysics/constraints/src/constraints.cpp).
#include "code/content/vectormetatype.h"
#include "code/ravenphysics/constraints/constraints.h"

namespace ravenphysics
{
	// The handle a factory answers, from the new constraint's own (defined in constraints.cpp)
	CollisionHandle Unknown1065A370(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A3E0(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A450(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A4C0(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A530(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A5A0(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A610(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A680(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A6F0(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A760(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A7D0(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A840(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A8B0(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A920(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065A990(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065AA00(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065AA70(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065AAE0(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065AB50(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065ABC0(const CollisionHandle& handle, int kind);
	CollisionHandle Unknown1065AC30(const CollisionHandle& handle, int kind);

	extern const CollisionHandle gInvalidCollisionHandle;

	// FUNCTION: ENGINE 0x1065ACB0
	int Constraint::GetSide(const CollisionHandle* handle)
	{
		if (handle->value == first.value)
		{
			return 0;
		}
		return handle->value == second.value ? 1 : -1;
	}

	// FUNCTION: ENGINE 0x1065ACE0
	int Constraint::GetOtherSide(const CollisionHandle* handle)
	{
		if (handle->value == first.value)
		{
			return 1;
		}
		return handle->value == second.value ? 0 : -1;
	}

	// FUNCTION: ENGINE 0x1065AD00
	void Constraint::GetSides(const CollisionHandle* handle, int* side, int* other)
	{
		if (handle->value == first.value)
		{
			*side = 0;
			*other = 1;
		}
		else if (handle->value == second.value)
		{
			*side = 1;
			*other = 0;
		}
		else
		{
			*side = -1;
			*other = -1;
		}
	}

	// FUNCTION: ENGINE 0x1065AE40
	void CollisionHandle::Destroy()
	{
		delete static_cast<Constraint*>(GetObject());
	}

	// The factories of the constraints: one between the objects of the two handles, and below one between none
	// FUNCTION: ENGINE 0x1065AE70
	CollisionHandle CreateBallInSocketConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintBallInSocket(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A370(handle, 1);
	}

	// FUNCTION: ENGINE 0x1065AED0
	CollisionHandle CreateAlign2AxesConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintAlign2Axes(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A3E0(handle, 2);
	}

	// FUNCTION: ENGINE 0x1065AF30
	CollisionHandle CreateAngularFrictionConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintAngularFriction(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A450(handle, 3);
	}

	// FUNCTION: ENGINE 0x1065AF90
	CollisionHandle CreateAngularSpringConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintAngularSpring(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A4C0(handle, 4);
	}

	// FUNCTION: ENGINE 0x1065AFF0
	CollisionHandle CreateLimitConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintAngularVelocity(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A530(handle, 5);
	}

	// FUNCTION: ENGINE 0x1065B050
	CollisionHandle CreateDeformableFixDistanceAlongAxisConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintDeformableFixDistanceAlongAxis(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A5A0(handle, 6);
	}

	// FUNCTION: ENGINE 0x1065B0B0
	CollisionHandle CreateDeformableOrientationConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintDeformableOrientation(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A610(handle, 7);
	}

	// FUNCTION: ENGINE 0x1065B110
	CollisionHandle CreateFixDistanceConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintFixDistance(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A680(handle, 8);
	}

	// FUNCTION: ENGINE 0x1065B170
	CollisionHandle CreateFixDistanceAlongAxisConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintFixDistanceAlongAxis(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A6F0(handle, 9);
	}

	// FUNCTION: ENGINE 0x1065B1D0
	CollisionHandle CreateHingeConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintHinge(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A760(handle, 10);
	}

	// FUNCTION: ENGINE 0x1065B230
	CollisionHandle CreateInsideOfConeConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintInsideOfCone(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A7D0(handle, 11);
	}

	// FUNCTION: ENGINE 0x1065B290
	CollisionHandle CreateInsideOfSphereConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintInsideOfSphere(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A840(handle, 12);
	}

	// FUNCTION: ENGINE 0x1065B2F0
	CollisionHandle CreateLinearVelocityConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintLinearVelocity(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A8B0(handle, 13);
	}

	// FUNCTION: ENGINE 0x1065B350
	CollisionHandle CreatePerpendicular2AxesConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintPerpendicular2Axes(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A920(handle, 14);
	}

	// FUNCTION: ENGINE 0x1065B3B0
	CollisionHandle CreateMotorConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintPoweredConstraint(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065A990(handle, 15);
	}

	// FUNCTION: ENGINE 0x1065B410
	CollisionHandle CreatePoweredLinearConstraintConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintPoweredLinearConstraint(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065AA00(handle, 16);
	}

	// FUNCTION: ENGINE 0x1065B470
	CollisionHandle CreateRigidJointConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintRigidJoint(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065AA70(handle, 17);
	}

	// FUNCTION: ENGINE 0x1065B4D0
	CollisionHandle CreateSliderConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintSlider(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065AAE0(handle, 18);
	}

	// FUNCTION: ENGINE 0x1065B530
	CollisionHandle CreateSpringAlongAxisConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintSpringAlongAxis(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065AB50(handle, 19);
	}

	// FUNCTION: ENGINE 0x1065B590
	CollisionHandle CreateSpringConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintSpring(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065ABC0(handle, 20);
	}

	// FUNCTION: ENGINE 0x1065B5F0
	CollisionHandle CreateUniversalJointConstraint(const CollisionHandle* first, const CollisionHandle* second)
	{
		Constraint* constraint = new ConstraintUniversalJoint(first, second);
		CollisionHandle handle = constraint->GetHandle();
		return Unknown1065AC30(handle, 21);
	}

	// FUNCTION: ENGINE 0x1065B6E0
	CollisionHandle CreateBallInSocketConstraint()
	{
		return CreateBallInSocketConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B700
	CollisionHandle CreateAlign2AxesConstraint()
	{
		return CreateAlign2AxesConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B720
	CollisionHandle CreateAngularFrictionConstraint()
	{
		return CreateAngularFrictionConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B740
	CollisionHandle CreateAngularSpringConstraint()
	{
		return CreateAngularSpringConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B760
	CollisionHandle CreateLimitConstraint()
	{
		return CreateLimitConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B780
	CollisionHandle CreateDeformableFixDistanceAlongAxisConstraint()
	{
		return CreateDeformableFixDistanceAlongAxisConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B7A0
	CollisionHandle CreateDeformableOrientationConstraint()
	{
		return CreateDeformableOrientationConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B7C0
	CollisionHandle CreateFixDistanceConstraint()
	{
		return CreateFixDistanceConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B7E0
	CollisionHandle CreateFixDistanceAlongAxisConstraint()
	{
		return CreateFixDistanceAlongAxisConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B800
	CollisionHandle CreateHingeConstraint()
	{
		return CreateHingeConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B820
	CollisionHandle CreateInsideOfConeConstraint()
	{
		return CreateInsideOfConeConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B840
	CollisionHandle CreateInsideOfSphereConstraint()
	{
		return CreateInsideOfSphereConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B860
	CollisionHandle CreateLinearVelocityConstraint()
	{
		return CreateLinearVelocityConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B880
	CollisionHandle CreatePerpendicular2AxesConstraint()
	{
		return CreatePerpendicular2AxesConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B8A0
	CollisionHandle CreateMotorConstraint()
	{
		return CreateMotorConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B8C0
	CollisionHandle CreatePoweredLinearConstraintConstraint()
	{
		return CreatePoweredLinearConstraintConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B8E0
	CollisionHandle CreateRigidJointConstraint()
	{
		return CreateRigidJointConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B900
	CollisionHandle CreateSliderConstraint()
	{
		return CreateSliderConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B920
	CollisionHandle CreateSpringAlongAxisConstraint()
	{
		return CreateSpringAlongAxisConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B940
	CollisionHandle CreateSpringConstraint()
	{
		return CreateSpringConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}

	// FUNCTION: ENGINE 0x1065B960
	CollisionHandle CreateUniversalJointConstraint()
	{
		return CreateUniversalJointConstraint(&gInvalidCollisionHandle, &gInvalidCollisionHandle);
	}
}

namespace ravenphysics
{
	template struct content::BaseClassCasterImpl<Constraint, ConstraintBallInSocket>;

	// FUNCTION: ENGINE 0x1065B9B0
	content::ClassInfo* ConstraintBallInSocket::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "ConstraintBallInSocket";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1065B9F0
	ConstraintBallInSocket::ConstraintBallInSocket() :
		Constraint(1),
		pointA(0.0f, 0.0f, 0.0f),
		pointALocal(0.0f, 0.0f, 0.0f),
		pointB(0.0f, 0.0f, 0.0f)
	{
		flag = false;
		unknown48 = 0.0f;
		unknown4C = 0.0f;
		unknown50 = 0.0f;
		unknown54 = 0.0f;
		unknown58 = 0.0f;
		unknown5C = 0.0f;
	}

	// FUNCTION: ENGINE 0x1065BA70
	ConstraintBallInSocket::ConstraintBallInSocket(const CollisionHandle* first, const CollisionHandle* second) :
		Constraint(first, second, 1),
		pointA(0.0f, 0.0f, 0.0f),
		pointALocal(0.0f, 0.0f, 0.0f),
		pointB(0.0f, 0.0f, 0.0f)
	{
		flag = false;
		unknown48 = 0.0f;
		unknown4C = 0.0f;
		unknown50 = 0.0f;
		unknown54 = 0.0f;
		unknown58 = 0.0f;
		unknown5C = 0.0f;
	}

	// FUNCTION: ENGINE 0x1065BAF0
	void ConstraintBallInSocket::SetPointA(const math::Vector* point)
	{
		pointA.x = point->x;
		pointA.y = point->y;
		pointA.z = point->z;
		pointALocal.x = point->x;
		pointALocal.y = point->y;
		pointALocal.z = point->z;
	}

	// FUNCTION: ENGINE 0x1065BB20
	void ConstraintBallInSocket::SetPointB(const math::Vector* point)
	{
		pointB.x = point->x;
		pointB.y = point->y;
		pointB.z = point->z;
	}

	// FUNCTION: ENGINE 0x1065BB40
	void ConstraintBallInSocket::Rotate(const math::Matrix* matrix)
	{
		matrix->Transform(pointALocal, pointA);
	}

	// FUNCTION: ENGINE 0x1065BB60
	unsigned short ConstraintBallInSocket::GetKind(int unused)
	{
		return 3;
	}

	// FUNCTION: ENGINE 0x1065BB70
	bool ConstraintBallInSocket::GetFlag() const
	{
		return flag;
	}

	// FUNCTION: ENGINE 0x1065BB80
	void ConstraintBallInSocket::ClearFlag()
	{
		flag = false;
	}

	// FUNCTION: ENGINE 0x1065BB90
	// EQUIVALENT: the same nine products; the engine loads each stored component and multiplies it by the held scale component, ours multiplies the held one by the stored, 15.8 %
	void ConstraintBallInSocket::ScaleBy(const math::Vector* scale)
	{
		Multiply(pointA, *scale);
		Multiply(pointALocal, *scale);
		Multiply(pointB, *scale);
	}

	// FUNCTION: ENGINE 0x1065B9A0
	const math::Vector* ConstraintBallInSocket::GetPointA() const
	{
		return &pointA;
	}

	// FUNCTION: ENGINE 0x1065BDE0
	content::MemberList* ConstraintBallInSocket::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<Constraint>();
		static content::BaseClassCasterImpl<Constraint, ConstraintBallInSocket> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberVectorMetaType<ConstraintBallInSocket, 0>(&ConstraintBallInSocket::GetPointA,
				&ConstraintBallInSocket::SetPointA, "p"), 0, "pointA" },
			{ content::GetMemberVectorMetaType<ConstraintBallInSocket, 1>("p"),
				(int)&((ConstraintBallInSocket*)0)->pointB, "pointB" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// Kept copies: the destructor, the caster, the scalar deleting destructor and the meta type getters of the reflection
	// above
	// FUNCTION: ENGINE 0x1065BA60
	// FUNCTION: ENGINE 0x1065BC90
	// FUNCTION: ENGINE 0x1065BCD0
	// FUNCTION: ENGINE 0x1065BD00
	// FUNCTION: ENGINE 0x1065BD20
	// FUNCTION: ENGINE 0x1065BD40
	// FUNCTION: ENGINE 0x1065BD50
	// FUNCTION: ENGINE 0x1065BD70

	template struct content::BaseClassCasterImpl<Constraint, ConstraintAlign2Axes>;

	// FUNCTION: ENGINE 0x1065BEE0
	content::ClassInfo* ConstraintAlign2Axes::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "ConstraintAlign2Axes";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1065BEC0
	const math::Vector* ConstraintAlign2Axes::GetAxisA() const
	{
		return &axisA;
	}

	// FUNCTION: ENGINE 0x1065BED0
	const math::Vector* ConstraintAlign2Axes::GetAxisB() const
	{
		return &axisB;
	}

	// FUNCTION: ENGINE 0x1065BF20
	void ConstraintAlign2Axes::SetAxisA(const math::Vector* axis)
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

	// FUNCTION: ENGINE 0x1065BF60
	void ConstraintAlign2Axes::SetAxisB(const math::Vector* axis)
	{
		math::Vector* target = &axisB;
		target->x = axis->x;
		target->y = axis->y;
		target->z = axis->z;
		target->Normalize();
		perpendicular.Perpendicular(*target);
		perpendicular.NormalizeFast();
		cross.CrossProduct(*target, perpendicular);
		cross.NormalizeFast();
	}

	// FUNCTION: ENGINE 0x1065BFB0
	void ConstraintAlign2Axes::Rotate(const math::Matrix* matrix)
	{
		matrix->Rotate(axisALocal, axisA);
	}

	// FUNCTION: ENGINE 0x1065BFD0
	unsigned short ConstraintAlign2Axes::GetKind(int unused)
	{
		return 2;
	}

	// FUNCTION: ENGINE 0x1065BFE0
	ConstraintAlign2Axes::ConstraintAlign2Axes() :
		Constraint(2)
	{
		math::Vector up(0.0f, 1.0f, 0.0f);
		SetAxisA(&up);
		math::Vector up2(0.0f, 1.0f, 0.0f);
		SetAxisB(&up2);
		unknown60 = 0.0f;
		unknown64 = 0.0f;
		unknown68 = 0.0f;
		unknown6C = 0.0f;
		unknown70 = 0.0f;
		unknown74 = 0.0f;
	}

	// FUNCTION: ENGINE 0x1065C0E0
	ConstraintAlign2Axes::ConstraintAlign2Axes(const CollisionHandle* first, const CollisionHandle* second) :
		Constraint(first, second, 2)
	{
		math::Vector up(0.0f, 1.0f, 0.0f);
		SetAxisA(&up);
		math::Vector up2(0.0f, 1.0f, 0.0f);
		SetAxisB(&up2);
		unknown60 = 0.0f;
		unknown64 = 0.0f;
		unknown68 = 0.0f;
		unknown6C = 0.0f;
		unknown70 = 0.0f;
		unknown74 = 0.0f;
	}

	// FUNCTION: ENGINE 0x1065C2B0
	content::MemberList* ConstraintAlign2Axes::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<Constraint>();
		static content::BaseClassCasterImpl<Constraint, ConstraintAlign2Axes> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberVectorMetaType<ConstraintAlign2Axes, 0>(&ConstraintAlign2Axes::GetAxisA,
				&ConstraintAlign2Axes::SetAxisA, "p"), 0, "axisA" },
			{ content::GetMemberVectorMetaType<ConstraintAlign2Axes, 1>(&ConstraintAlign2Axes::GetAxisB,
				&ConstraintAlign2Axes::SetAxisB, "p"), 0, "axisB" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// Kept copies of the reflection above
	// FUNCTION: ENGINE 0x1065C070
	// FUNCTION: ENGINE 0x1065C090
	// FUNCTION: ENGINE 0x1065C0C0
	// FUNCTION: ENGINE 0x1065C180
	// FUNCTION: ENGINE 0x1065C1A0
	// FUNCTION: ENGINE 0x1065C1B0
	// FUNCTION: ENGINE 0x1065C1D0
	// FUNCTION: ENGINE 0x1065C240

	template struct content::BaseClassCasterImpl<Constraint, ConstraintHinge>;

	// FUNCTION: ENGINE 0x1066B0A0
	content::ClassInfo* ConstraintHinge::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "ConstraintHinge";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1066B0E0
	ConstraintHinge::ConstraintHinge(const CollisionHandle* first, const CollisionHandle* second) :
		Constraint(first, second, 10),
		ball(first, second),
		align(first, second)
	{
	}

	// FUNCTION: ENGINE 0x1066B140
	void ConstraintHinge::Rotate(const math::Matrix* matrix)
	{
		ball.Rotate(matrix);
		align.Rotate(matrix);
	}

	// FUNCTION: ENGINE 0x1066B170
	unsigned short ConstraintHinge::GetKind(int unused)
	{
		return 5;
	}

	// FUNCTION: ENGINE 0x1066B180
	bool ConstraintHinge::GetFlag() const
	{
		return ball.GetFlag();
	}

	// FUNCTION: ENGINE 0x1066B190
	void ConstraintHinge::ClearFlag()
	{
		ball.ClearFlag();
	}

	// FUNCTION: ENGINE 0x1066B1A0
	void ConstraintHinge::SetFirstObject(const CollisionHandle* handle)
	{
		Constraint::SetObject(0, handle);
		ball.SetObject(0, handle);
		align.SetObject(0, handle);
	}

	// FUNCTION: ENGINE 0x1066B1E0
	void ConstraintHinge::SetSecondObject(const CollisionHandle* handle)
	{
		Constraint::SetObject(1, handle);
		ball.SetObject(1, handle);
		align.SetObject(1, handle);
	}

	// FUNCTION: ENGINE 0x1066B220
	void ConstraintHinge::SetAxisA(const math::Vector* axis)
	{
		align.SetAxisA(axis);
	}

	// FUNCTION: ENGINE 0x1066B230
	void ConstraintHinge::SetAxisB(const math::Vector* axis)
	{
		align.SetAxisB(axis);
	}

	// FUNCTION: ENGINE 0x1066B240
	void ConstraintHinge::SetPointA(const math::Vector* point)
	{
		ball.SetPointA(point);
	}

	// FUNCTION: ENGINE 0x1066B250
	void ConstraintHinge::SetPointB(const math::Vector* point)
	{
		ball.SetPointB(point);
	}

	// FUNCTION: ENGINE 0x1066B260
	const math::Vector* ConstraintHinge::GetAxisA() const
	{
		return &align.axisA;
	}

	// FUNCTION: ENGINE 0x1066B270
	const math::Vector* ConstraintHinge::GetAxisB() const
	{
		return &align.axisB;
	}

	// FUNCTION: ENGINE 0x1066B280
	const math::Vector* ConstraintHinge::GetPointA() const
	{
		return &ball.pointA;
	}

	// FUNCTION: ENGINE 0x1066B290
	const math::Vector* ConstraintHinge::GetPointB() const
	{
		return &ball.pointB;
	}

	// FUNCTION: ENGINE 0x1066B2A0
	void ConstraintHinge::ScaleBy(const math::Vector* scale)
	{
		ball.ScaleBy(scale);
	}

	// FUNCTION: ENGINE 0x1066B2B0
	ConstraintHinge::ConstraintHinge() :
		Constraint(10)
	{
	}

	// FUNCTION: ENGINE 0x1066B570
	content::MemberList* ConstraintHinge::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<Constraint>();
		static content::BaseClassCasterImpl<Constraint, ConstraintHinge> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberVectorMetaType<ConstraintHinge, 0>(&ConstraintHinge::GetPointA,
				&ConstraintHinge::SetPointA, "p"), 0, "pointA" },
			{ content::GetMemberVectorMetaType<ConstraintHinge, 1>(&ConstraintHinge::GetPointB,
				&ConstraintHinge::SetPointB, "p"), 0, "pointB" },
			{ content::GetMemberVectorMetaType<ConstraintHinge, 2>(&ConstraintHinge::GetAxisA,
				&ConstraintHinge::SetAxisA, "p"), 0, "axisA" },
			{ content::GetMemberVectorMetaType<ConstraintHinge, 3>(&ConstraintHinge::GetAxisB,
				&ConstraintHinge::SetAxisB, "p"), 0, "axisB" }
		};
		sList.members = sMembers;
		sList.count = 4;
		return &sList;
	}

	// Kept copies of the reflection above
	// FUNCTION: ENGINE 0x1066B120
	// FUNCTION: ENGINE 0x1066B2F0
	// FUNCTION: ENGINE 0x1066B320
	// FUNCTION: ENGINE 0x1066B360
	// FUNCTION: ENGINE 0x1066B380
	// FUNCTION: ENGINE 0x1066B390
	// FUNCTION: ENGINE 0x1066B3B0
	// FUNCTION: ENGINE 0x1066B420
	// FUNCTION: ENGINE 0x1066B490
	// FUNCTION: ENGINE 0x1066B500

	// FUNCTION: ENGINE 0x1065AC90
	void Constraint::Rotate(math::Matrix const* a0)
	{}

	// FUNCTION: ENGINE 0x1065ACA0
	void Constraint::ScaleBy(math::Vector const* a0)
	{}

	// FUNCTION: ENGINE 0x1065AE30
	void* CollisionHandle::GetObject() const
	{
		return (PhysicsObject*)gCollisionObjectTable->entries.begin[index].object;
	}
}

template class VectorMemberGetSetter<ravenphysics::ConstraintBallInSocket>;
template class VectorMemberGetSetter<ravenphysics::ConstraintAlign2Axes>;
template class VectorMemberGetSetter<ravenphysics::ConstraintHinge>;

namespace ravenphysics
{
	// FUNCTION: ENGINE 0x1065ADA0
	int ConstraintContactJoint::GetOtherSide(const CollisionHandle* handle)
	{
		if (handle->value == first.value)
		{
			return 1;
		}
		if (handle->value == second.value)
		{
			return 0;
		}
		return -1;
	}
}

// Kept copies of inline functions and template members this unit makes (compiler-made or header-defined, so the
// annotations stand without a definition)
// FUNCTION: ENGINE 0x1066B2E0

namespace content
{
	// FUNCTION: ENGINE 0x1065BC40
	template ClassMetaType* GetClassMetaType<ravenphysics::Constraint>();
}
// FUNCTION: ENGINE 0x1065BCC0
// FUNCTION: ENGINE 0x1065C080
