// choreo::RestPoseDriver (driver type 8; the unit after the drivers' copies, 0x109573C0 - 0x10957690). Names are
// guesses.
#include "code/choreo/drivers.h"
#include "code/choreo/poseblendjob.h"

namespace math
{
	// 0x11283234 (symbols.txt)
	extern const Vector kZeroVector;
}

namespace choreo
{
	// FUNCTION: ENGINE 0x109573C0
	RestPoseDriver::RestPoseDriver(pure3d::Skeleton* skeleton) : PartitionDriver(skeleton, 8)
	{
		Unknown1094A430(true);
	}

	// FUNCTION: ENGINE 0x109573F0
	RestPoseDriver::~RestPoseDriver()
	{
	}

	// FUNCTION: ENGINE 0x10957400
	RestPoseDriver* GetRestPoseDriver(Driver* driver)
	{
		return driver->mType == 8 ? static_cast<RestPoseDriver*>(driver) : 0;
	}

	// FUNCTION: ENGINE 0x10957420
	RestPoseDriver* Unknown10957420(Driver* driver)
	{
		return driver->mType == 8 ? static_cast<RestPoseDriver*>(driver) : 0;
	}

	// FUNCTION: ENGINE 0x10957440
	void RestPoseDriver::Update(float dt)
	{
	}

	// FUNCTION: ENGINE 0x10957450
	void RestPoseDriver::FillNode(PoseBlendNode* node, PoseBlendSample* sample)
	{
		unsigned int first = mFirstJoint;
		if (first == 0)
		{
			math::Quaternion rotation;
			rotation.z = 0.0f;
			rotation.y = 0.0f;
			rotation.x = 0.0f;
			rotation.w = 1.0f;
			node->SetRotation(rotation);
			node->SetTranslation(math::kZeroVector);
			first = 1;
		}
		else
		{
			node->SetNoRoot();
		}
		node->SetJoints(first, mLastJoint, const_cast<pure3d::JointMask*>(mJointMask));
		node->SetMode3();
	}

	struct Unknown10957540
	{
		void SetAll(unsigned int index, const unsigned int* value);
		void SetVector(unsigned int index, const float* value);

		char unknown0[4];
		unsigned int* data4;  // 4
		float* data8;  // 8
	};

	// FUNCTION: ENGINE 0x10957540
	void Unknown10957540::SetAll(unsigned int index, const unsigned int* value)
	{
		unsigned int* slot = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(data4) + index * 16);
		slot[0] = value[0];
		slot[1] = value[1];
		slot[2] = value[2];
		slot[3] = value[3];
	}

	// FUNCTION: ENGINE 0x10957570
	void Unknown10957540::SetVector(unsigned int index, const float* value)
	{
		float* slot = reinterpret_cast<float*>(reinterpret_cast<char*>(data8) + index * 16);
		slot[0] = value[0];
		slot[1] = value[1];
		slot[2] = value[2];
	}
}
