// The script method wrappers of the game top level of proto (CloudManager, GameDatabaseHelper, InGameState): the units that
// register methods of these classes with the script context instantiate engine::Function's Method and Closure templates for
// their signatures. The classes themselves are other files'; they are declared here as far as the signatures need them (a
// class with several bases has method pointers of two words, which the declarations below ask for). The global script
// functions of the game's top level (the game database helper's, the hit effect manager's) are instantiated here too.
#include "code/engine/function.h"
#include "code/engine/gameobject/gameobjectsystem.h"
#include "code/math/vector.h"
#include "code/content/metatype.h"
#include "code/core/name.h"
#include "code/engine/propspawner.h"
#include "code/proto/cloudspawnerbase.h"

namespace proto
{
	class CloudManager
	{
	};
	class GameDatabaseHelperBase0
	{
	};
	class GameDatabaseHelperBase1
	{
	};
	class GameDatabaseHelper : public GameDatabaseHelperBase0, public GameDatabaseHelperBase1
	{
	};
	class InGameStateBase0
	{
	};
	class InGameStateBase1
	{
	};
	class InGameState : public InGameStateBase0, public InGameStateBase1
	{
	};

	// FUNCTION: ENGINE 0x104E0890
	void Unknown104E0890()
	{
	}

	// FUNCTION: ENGINE 0x104E8CC0
	void Unknown104E8CC0()
	{
	}

	// FUNCTION: ENGINE 0x104F3B80
	void Unknown104F3B80()
	{
	}
}

template class Function3<void, const char*, int, const char*>;
template class Function3<int, const char*, math::Vector, float>;
template class Function4<int, const char*, math::Vector, math::Vector, float>;
template class Function2<bool, int, math::Vector>;
template void engine::LuaScriptManager::Register<void, const char*, int, const char*>(const char*, void (*)(const char*, int, const char*));
template void engine::LuaScriptManager::Register<int, const char*, math::Vector, float>(const char*, int (*)(const char*, math::Vector, float));
template void engine::LuaScriptManager::Register<int, const char*, math::Vector, math::Vector, float>(const char*, int (*)(const char*, math::Vector, math::Vector, float));
template void engine::LuaScriptManager::Register<bool, int, math::Vector>(const char*, bool (*)(int, math::Vector));

template class Method1<proto::CloudManager, bool, const char*>;
template class Closure1<proto::CloudManager, bool, const char*>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, bool, const char*>(const char*,
	proto::CloudManager*, bool (proto::CloudManager::*)(const char*));

template class Method1<proto::CloudManager, unsigned int, const char*>;
template class Closure1<proto::CloudManager, unsigned int, const char*>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, unsigned int, const char*>(const char*,
	proto::CloudManager*, unsigned int (proto::CloudManager::*)(const char*));

template class Method2<proto::CloudManager, void, const char*, proto::CloudSpawnerBase::Priority>;
template class Closure2<proto::CloudManager, void, const char*, proto::CloudSpawnerBase::Priority>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, const char*, proto::CloudSpawnerBase::Priority>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(const char*, proto::CloudSpawnerBase::Priority));

template class Method1<proto::CloudManager, void, const char*>;
template class Closure1<proto::CloudManager, void, const char*>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, const char*>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(const char*));

template class Method2<proto::CloudManager, void, const char*, bool>;
template class Closure2<proto::CloudManager, void, const char*, bool>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, const char*, bool>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(const char*, bool));

template class Method1<proto::CloudManager, void, int>;
template class Closure1<proto::CloudManager, void, int>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, int>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(int));

template class Method2<proto::CloudManager, void, engine::LuaGOH, proto::CloudSpawnerBase::Priority>;
template class Closure2<proto::CloudManager, void, engine::LuaGOH, proto::CloudSpawnerBase::Priority>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, engine::LuaGOH, proto::CloudSpawnerBase::Priority>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(engine::LuaGOH, proto::CloudSpawnerBase::Priority));

template class Method1<proto::CloudManager, void, engine::LuaGOH>;
template class Closure1<proto::CloudManager, void, engine::LuaGOH>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, engine::LuaGOH>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(engine::LuaGOH));

template class Method2<proto::CloudManager, void, core::Name<core::CaseSensitiveKey>, proto::CloudSpawnerBase::Priority>;
template class Closure2<proto::CloudManager, void, core::Name<core::CaseSensitiveKey>, proto::CloudSpawnerBase::Priority>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, core::Name<core::CaseSensitiveKey>, proto::CloudSpawnerBase::Priority>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(core::Name<core::CaseSensitiveKey>, proto::CloudSpawnerBase::Priority));

template class Method1<proto::CloudManager, void, core::Name<core::CaseSensitiveKey>>;
template class Closure1<proto::CloudManager, void, core::Name<core::CaseSensitiveKey>>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, core::Name<core::CaseSensitiveKey>>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(core::Name<core::CaseSensitiveKey>));

template class Method2<proto::CloudManager, core::Name<core::CaseSensitiveKey>, const char*, const char*>;
template class Closure2<proto::CloudManager, core::Name<core::CaseSensitiveKey>, const char*, const char*>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, core::Name<core::CaseSensitiveKey>, const char*, const char*>(const char*,
	proto::CloudManager*, core::Name<core::CaseSensitiveKey> (proto::CloudManager::*)(const char*, const char*));

template class Method1<proto::CloudManager, engine::LuaGOH, core::Name<core::CaseSensitiveKey>>;
template class Closure1<proto::CloudManager, engine::LuaGOH, core::Name<core::CaseSensitiveKey>>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, engine::LuaGOH, core::Name<core::CaseSensitiveKey>>(const char*,
	proto::CloudManager*, engine::LuaGOH (proto::CloudManager::*)(core::Name<core::CaseSensitiveKey>));

template class Method1<proto::CloudManager, bool, core::Name<core::CaseSensitiveKey>>;
template class Closure1<proto::CloudManager, bool, core::Name<core::CaseSensitiveKey>>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, bool, core::Name<core::CaseSensitiveKey>>(const char*,
	proto::CloudManager*, bool (proto::CloudManager::*)(core::Name<core::CaseSensitiveKey>));

template class Method1<proto::CloudManager, math::Vector, engine::LuaGOH>;
template class Closure1<proto::CloudManager, math::Vector, engine::LuaGOH>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, math::Vector, engine::LuaGOH>(const char*,
	proto::CloudManager*, math::Vector (proto::CloudManager::*)(engine::LuaGOH));

template class Method3<proto::CloudManager, void, engine::LuaGOH, math::Vector, math::Vector>;
template class Closure3<proto::CloudManager, void, engine::LuaGOH, math::Vector, math::Vector>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, engine::LuaGOH, math::Vector, math::Vector>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(engine::LuaGOH, math::Vector, math::Vector));

template class Method2<proto::CloudManager, void, engine::LuaGOH, bool>;
template class Closure2<proto::CloudManager, void, engine::LuaGOH, bool>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, engine::LuaGOH, bool>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(engine::LuaGOH, bool));

template class Method1<proto::CloudManager, bool, engine::LuaGOH>;
template class Closure1<proto::CloudManager, bool, engine::LuaGOH>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, bool, engine::LuaGOH>(const char*,
	proto::CloudManager*, bool (proto::CloudManager::*)(engine::LuaGOH));

template class Method1<proto::CloudManager, math::Vector, const char*>;
template class Closure1<proto::CloudManager, math::Vector, const char*>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, math::Vector, const char*>(const char*,
	proto::CloudManager*, math::Vector (proto::CloudManager::*)(const char*));

template class Method1<proto::CloudManager, float, engine::LuaGOH>;
template class Closure1<proto::CloudManager, float, engine::LuaGOH>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, float, engine::LuaGOH>(const char*,
	proto::CloudManager*, float (proto::CloudManager::*)(engine::LuaGOH));

template class Method2<proto::CloudManager, void, engine::LuaGOH, float>;
template class Closure2<proto::CloudManager, void, engine::LuaGOH, float>;
template void engine::LuaScriptManager::RegisterMethod<proto::CloudManager, void, engine::LuaGOH, float>(const char*,
	proto::CloudManager*, void (proto::CloudManager::*)(engine::LuaGOH, float));

#pragma pointers_to_members(full_generality, multiple_inheritance)

template class Method2<proto::GameDatabaseHelper, void, const char*, const char*>;
template class Closure2<proto::GameDatabaseHelper, void, const char*, const char*>;
template void engine::LuaScriptManager::RegisterMethod<proto::GameDatabaseHelper, void, const char*, const char*>(const char*,
	proto::GameDatabaseHelper*, void (proto::GameDatabaseHelper::*)(const char*, const char*));

template class Method0<proto::GameDatabaseHelper, unsigned int>;
template class Closure0<proto::GameDatabaseHelper, unsigned int>;
template void engine::LuaScriptManager::RegisterMethod<proto::GameDatabaseHelper, unsigned int>(const char*,
	proto::GameDatabaseHelper*, unsigned int (proto::GameDatabaseHelper::*)());

template class Method1<proto::GameDatabaseHelper, const char*, unsigned int>;
template class Closure1<proto::GameDatabaseHelper, const char*, unsigned int>;
template void engine::LuaScriptManager::RegisterMethod<proto::GameDatabaseHelper, const char*, unsigned int>(const char*,
	proto::GameDatabaseHelper*, const char* (proto::GameDatabaseHelper::*)(unsigned int));

template class Method2<proto::GameDatabaseHelper, void, const char*, unsigned int>;
template class Closure2<proto::GameDatabaseHelper, void, const char*, unsigned int>;
template void engine::LuaScriptManager::RegisterMethod<proto::GameDatabaseHelper, void, const char*, unsigned int>(const char*,
	proto::GameDatabaseHelper*, void (proto::GameDatabaseHelper::*)(const char*, unsigned int));

template class Method0<proto::InGameState, void>;
template class Closure0<proto::InGameState, void>;
template void engine::LuaScriptManager::RegisterMethod<proto::InGameState, void>(const char*,
	proto::InGameState*, void (proto::InGameState::*)());

template class Method1<proto::InGameState, void, bool>;
template class Closure1<proto::InGameState, void, bool>;
template void engine::LuaScriptManager::RegisterMethod<proto::InGameState, void, bool>(const char*,
	proto::InGameState*, void (proto::InGameState::*)(bool));

// The class casters of the cloud spawners (their classes are declared above as far as the casts and signatures need them)
template struct content::BaseClassCasterImpl<engine::PropSpawner, proto::CloudSpawnerBase>;
template struct content::BaseClassCasterImpl<proto::CloudSpawnerBase, proto::CloudSpawner>;

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x104E08A0
// FUNCTION: ENGINE 0x104E0920
// FUNCTION: ENGINE 0x104E0940
// FUNCTION: ENGINE 0x104E0970
// FUNCTION: ENGINE 0x104E09E0
// FUNCTION: ENGINE 0x104E0A00
// FUNCTION: ENGINE 0x104E0A30
// FUNCTION: ENGINE 0x104E0A80
// FUNCTION: ENGINE 0x104E0AA0
// FUNCTION: ENGINE 0x104E0AD0
// FUNCTION: ENGINE 0x104E0B30
// FUNCTION: ENGINE 0x104E0B60
// FUNCTION: ENGINE 0x104E0B90
// FUNCTION: ENGINE 0x104E0C00
// FUNCTION: ENGINE 0x104E0C20
// FUNCTION: ENGINE 0x104E0D00
// FUNCTION: ENGINE 0x104E0D60
// FUNCTION: ENGINE 0x104E0DA0
// FUNCTION: ENGINE 0x104E0DD0
// FUNCTION: ENGINE 0x104E0E30
// FUNCTION: ENGINE 0x104E0E50
// FUNCTION: ENGINE 0x104E0EC0
// FUNCTION: ENGINE 0x104E0EF0
// FUNCTION: ENGINE 0x104E0F30
// FUNCTION: ENGINE 0x104E0F70
// FUNCTION: ENGINE 0x104E0FE0
// FUNCTION: ENGINE 0x104E1080
// FUNCTION: ENGINE 0x104E10E0
// FUNCTION: ENGINE 0x104E4A30
// FUNCTION: ENGINE 0x104E4A80
// FUNCTION: ENGINE 0x104E4D10
// FUNCTION: ENGINE 0x104E4D70
// FUNCTION: ENGINE 0x104E4D90
// FUNCTION: ENGINE 0x104E4DF0
// FUNCTION: ENGINE 0x104E4E10
// FUNCTION: ENGINE 0x104E5090
// FUNCTION: ENGINE 0x104E5130
// FUNCTION: ENGINE 0x104E51A0
// FUNCTION: ENGINE 0x104E51C0
// FUNCTION: ENGINE 0x104E6730
// FUNCTION: ENGINE 0x104E8D00
// FUNCTION: ENGINE 0x104E8D60
// FUNCTION: ENGINE 0x104E8D80
// FUNCTION: ENGINE 0x104E8DB0
// FUNCTION: ENGINE 0x104E8E10
// FUNCTION: ENGINE 0x104E8E30
// FUNCTION: ENGINE 0x104E8E60
// FUNCTION: ENGINE 0x104E8ED0
// FUNCTION: ENGINE 0x104E8EF0
// FUNCTION: ENGINE 0x104E8F10
// FUNCTION: ENGINE 0x104E8F70
// FUNCTION: ENGINE 0x104E8F90
// FUNCTION: ENGINE 0x104E8FB0
// FUNCTION: ENGINE 0x104E9020
// FUNCTION: ENGINE 0x104E9040
// FUNCTION: ENGINE 0x104E9060
// FUNCTION: ENGINE 0x104E90C0
// FUNCTION: ENGINE 0x104E90E0
// FUNCTION: ENGINE 0x104E9100
// FUNCTION: ENGINE 0x104E9170
// FUNCTION: ENGINE 0x104E9190
// FUNCTION: ENGINE 0x104E91B0
// FUNCTION: ENGINE 0x104E9210
// FUNCTION: ENGINE 0x104E9230
// FUNCTION: ENGINE 0x104E9250
// FUNCTION: ENGINE 0x104E92C0
// FUNCTION: ENGINE 0x104E9300
// FUNCTION: ENGINE 0x104E9350
// FUNCTION: ENGINE 0x104E93B0
// FUNCTION: ENGINE 0x104E93F0
// FUNCTION: ENGINE 0x104E9430
// FUNCTION: ENGINE 0x104E94A0
// FUNCTION: ENGINE 0x104E94F0
// FUNCTION: ENGINE 0x104E9540
// FUNCTION: ENGINE 0x104E95F0
// FUNCTION: ENGINE 0x104E9650
// FUNCTION: ENGINE 0x104E96B0
// FUNCTION: ENGINE 0x104E9700
// FUNCTION: ENGINE 0x104E9750
// FUNCTION: ENGINE 0x104E97B0
// FUNCTION: ENGINE 0x104E9800
// FUNCTION: ENGINE 0x104E9860
// FUNCTION: ENGINE 0x104E98E0
// FUNCTION: ENGINE 0x104E9950
// FUNCTION: ENGINE 0x104E99D0
// FUNCTION: ENGINE 0x104E9A40
// FUNCTION: ENGINE 0x104E9A60
// FUNCTION: ENGINE 0x104E9A80
// FUNCTION: ENGINE 0x104E9AE0
// FUNCTION: ENGINE 0x104E9B00
// FUNCTION: ENGINE 0x104E9B30
// FUNCTION: ENGINE 0x104E9B90
// FUNCTION: ENGINE 0x104E9BE0
// FUNCTION: ENGINE 0x104E9C40
// FUNCTION: ENGINE 0x104E9CA0
// FUNCTION: ENGINE 0x104E9CD0
// FUNCTION: ENGINE 0x104E9D10
// FUNCTION: ENGINE 0x104E9D80
// FUNCTION: ENGINE 0x104E9DA0
// FUNCTION: ENGINE 0x104EBCF0
// FUNCTION: ENGINE 0x104EBD60
// FUNCTION: ENGINE 0x104EBD90
// FUNCTION: ENGINE 0x104EBE00
// FUNCTION: ENGINE 0x104EBE30
// FUNCTION: ENGINE 0x104EBE60
// FUNCTION: ENGINE 0x104EBE80
// FUNCTION: ENGINE 0x104EBEF0
// FUNCTION: ENGINE 0x104EBF10
// FUNCTION: ENGINE 0x104EBF40
// FUNCTION: ENGINE 0x104EBF60
// FUNCTION: ENGINE 0x104EBFD0
// FUNCTION: ENGINE 0x104EBFF0
// FUNCTION: ENGINE 0x104EC020
// FUNCTION: ENGINE 0x104EC040
// FUNCTION: ENGINE 0x104EC0B0
// FUNCTION: ENGINE 0x104EC0D0
// FUNCTION: ENGINE 0x104EC100
// FUNCTION: ENGINE 0x104EC150
// FUNCTION: ENGINE 0x104EC1C0
// FUNCTION: ENGINE 0x104EC210
// FUNCTION: ENGINE 0x104EC240
// FUNCTION: ENGINE 0x104EC290
// FUNCTION: ENGINE 0x104EC300
// FUNCTION: ENGINE 0x104EC360
// FUNCTION: ENGINE 0x104EC3D0
// FUNCTION: ENGINE 0x104EC420
// FUNCTION: ENGINE 0x104EC490
// FUNCTION: ENGINE 0x104EC4F0
// FUNCTION: ENGINE 0x104EC520
// FUNCTION: ENGINE 0x104EC5A0
// FUNCTION: ENGINE 0x104EC5D0
// FUNCTION: ENGINE 0x104EC5F0
// FUNCTION: ENGINE 0x104EC660
// FUNCTION: ENGINE 0x104EC690
// FUNCTION: ENGINE 0x104EC700
// FUNCTION: ENGINE 0x104EC760
// FUNCTION: ENGINE 0x104EC7D0
// FUNCTION: ENGINE 0x104EC810
// FUNCTION: ENGINE 0x104EC840
// FUNCTION: ENGINE 0x104ED1D0
// FUNCTION: ENGINE 0x104ED230
// FUNCTION: ENGINE 0x104ED290
// FUNCTION: ENGINE 0x104ED300
// FUNCTION: ENGINE 0x104ED360
// FUNCTION: ENGINE 0x104ED3D0
// FUNCTION: ENGINE 0x104ED430
// FUNCTION: ENGINE 0x104ED4A0
// FUNCTION: ENGINE 0x104ED500
// FUNCTION: ENGINE 0x104ED570
// FUNCTION: ENGINE 0x104ED5D0
// FUNCTION: ENGINE 0x104ED640
// FUNCTION: ENGINE 0x104ED6A0
// FUNCTION: ENGINE 0x104ED700
// FUNCTION: ENGINE 0x104ED760
// FUNCTION: ENGINE 0x104ED7D0
// FUNCTION: ENGINE 0x104ED840
// FUNCTION: ENGINE 0x104ED8A0
// FUNCTION: ENGINE 0x104ED900
// FUNCTION: ENGINE 0x104ED960
// FUNCTION: ENGINE 0x104F3BC0
// FUNCTION: ENGINE 0x104F3C40
// FUNCTION: ENGINE 0x104F3CA0
// FUNCTION: ENGINE 0x104F3D00
// FUNCTION: ENGINE 0x104F3D90
// FUNCTION: ENGINE 0x104F3E20
// FUNCTION: ENGINE 0x104F3EB0
// FUNCTION: ENGINE 0x104F3F20
// FUNCTION: ENGINE 0x104F3F70
// FUNCTION: ENGINE 0x104F4900
// FUNCTION: ENGINE 0x104F4960
// FUNCTION: ENGINE 0x104F49C0
