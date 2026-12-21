#include "code/proto/reflectedstubs.h"

// The ClassInfo of proto classes that are declared in proto/reflectedstubs.h until their layouts are recovered (the
// units have no assert path; the file name is a guess).
namespace proto
{
	// FUNCTION: ENGINE 0x100872C0
	content::ClassInfo* TransformationDescription::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::TransformationDescription";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102EA090
	content::ClassInfo* AttachBillboardBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::AttachBillboardBehaviour";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102EF680
	content::ClassInfo* LightDecalInfo::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::LightDecalInfo";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102EF6C0
	content::ClassInfo* LightDecalBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::LightDecalBehaviour";
		sInfo.code = "p";
		return &sInfo;
	}
}
