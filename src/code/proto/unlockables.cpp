#include "code/proto/unlockables.h"
#include "code/engine/database/gamedatabase.h"
#include "code/engine/luascriptmanager.h"
#include "code/engine/function.h"
#include "code/engine/gameobject/gameobjectsystem.h"
#include "code/proto/scenariomessages.h"

namespace content
{
	static const EnumValue sUnlockableValues[] =
	{
		{ "None", 0 },
		{ "Powers_Begin", 1 },
		{ "Claws", 2 },
		{ "MuscleMass", 3 },
		{ "HammerFist", 4 },
		{ "WhipFist", 5 },
		{ "Blades", 6 },
		{ "Shield", 7 },
		{ "Armour", 8 },
		{ "ChameleonicSkin", 9 },
		{ "ThermalVision", 10 },
		{ "InfectedVision", 11 },
		{ "Disguise", 12 },
		{ "Powers_End", 13 },
		{ "Upgrades_Begin", 14 },
		{ "Health1", 15 },
		{ "Health2", 16 },
		{ "Health3", 17 },
		{ "CriticalMass1", 18 },
		{ "CriticalMass2", 19 },
		{ "CriticalMass3", 20 },
		{ "AdrenalineSurge", 21 },
		{ "Jump1", 22 },
		{ "Jump2", 23 },
		{ "Jump3", 24 },
		{ "Jump4", 25 },
		{ "Sprint1", 26 },
		{ "Sprint2", 27 },
		{ "Sprint3", 28 },
		{ "StealthConsume", 29 },
		{ "StealthConsumeFast", 30 },
		{ "ConsumeExtraHealth1", 31 },
		{ "ConsumeExtraHealth2", 32 },
		{ "RegenerationRate1", 33 },
		{ "RegenerationRate2", 34 },
		{ "RegenerationDelay1", 35 },
		{ "RegenerationDelay2", 36 },
		{ "WallLatch", 37 },
		{ "DiveRoll", 38 },
		{ "Upgrades_End", 39 },
		{ "Abilities_Begin", 40 },
		{ "JackArmouredVehicle", 41 },
		{ "JackHelicopter", 42 },
		{ "ArmouredVehicle1", 43 },
		{ "ArmouredVehicle2", 44 },
		{ "ArmouredVehicle3", 45 },
		{ "Helicopter1", 46 },
		{ "Helicopter2", 47 },
		{ "Helicopter3", 48 },
		{ "ArtilleryStrike1", 49 },
		{ "ArtilleryStrike2", 50 },
		{ "ArtilleryStrike3", 51 },
		{ "ArtilleryStrike4", 52 },
		{ "ArtilleryStrike5", 53 },
		{ "ArtilleryStrike6", 54 },
		{ "Javelin1", 55 },
		{ "Javelin2", 56 },
		{ "Javelin3", 57 },
		{ "GrenadeLauncher1", 58 },
		{ "GrenadeLauncher2", 59 },
		{ "GrenadeLauncher3", 60 },
		{ "SAW1", 61 },
		{ "SAW2", 62 },
		{ "SAW3", 63 },
		{ "Rifle1", 64 },
		{ "Rifle2", 65 },
		{ "Rifle3", 66 },
		{ "Abilities_End", 67 },
		{ "Moves_Begin", 68 },
		{ "GroundPound", 69 },
		{ "AirGroundPound", 70 },
		{ "GroundSpikeDevastator", 71 },
		{ "AirGroundSpikeDevastator", 72 },
		{ "SonicClap", 73 },
		{ "AirSonicClap", 74 },
		{ "TendrilDevastator", 75 },
		{ "AirTendrilDevastator", 76 },
		{ "PalmStrike", 77 },
		{ "Cannonball", 78 },
		{ "CriticalPainDevastator", 79 },
		{ "AirCriticalPainDevastator", 80 },
		{ "ElbowDrop", 81 },
		{ "GroundStomp", 82 },
		{ "FlyingKickLong", 83 },
		{ "FlyingKickCombo", 84 },
		{ "FlyingKickComboSpecial", 85 },
		{ "Uppercut", 86 },
		{ "UppercutKick", 87 },
		{ "AirCombo", 88 },
		{ "AirComboSpike", 89 },
		{ "AirComboGrappleBounce", 90 },
		{ "AirDash", 91 },
		{ "AirDashLong", 92 },
		{ "AirDash2", 93 },
		{ "AirDash2Long", 94 },
		{ "AirRecover", 95 },
		{ "SkydiveHover", 96 },
		{ "BulletDive", 97 },
		{ "RunningGrab", 98 },
		{ "RunningThrow", 99 },
		{ "ThrowCharged", 100 },
		{ "ThrowLongRange", 101 },
		{ "GrappleSlam", 102 },
		{ "GrappleGrind", 103 },
		{ "PropDropKick", 104 },
		{ "ProneStomp", 105 },
		{ "BrawlerRiding", 106 },
		{ "ClawsUppercut", 107 },
		{ "ClawsDashAttack", 108 },
		{ "GroundSpike", 109 },
		{ "GroundSpikeMedium", 110 },
		{ "GroundSpikeLarge", 111 },
		{ "GroundSpikeRepeater", 112 },
		{ "BladesSpecialCombo", 113 },
		{ "BladesDashAttack", 114 },
		{ "BladesLunge", 115 },
		{ "BladesAirStab", 116 },
		{ "MuscleMassDamageIncrease", 117 },
		{ "MuscleMassThrowIncrease", 118 },
		{ "BrawlerThrow", 119 },
		{ "HammerFistSpecialCombo", 120 },
		{ "HammerToss", 121 },
		{ "HammerFistElbowDrop", 122 },
		{ "WhipFistSweep", 123 },
		{ "LongShot", 124 },
		{ "LongShotStrike", 125 },
		{ "Patsy", 126 },
		{ "PatsyLongRange", 127 },
		{ "SupermanPunch", 128 },
		{ "Moves_End", 129 },
		{ "Tutorial_Begin", 130 },
		{ "Move1", 131 },
		{ "JumpCharged", 132 },
		{ "WallClimb", 133 },
		{ "WallRun", 134 },
		{ "Consume", 135 },
		{ "WOI", 136 },
		{ "WOI_TUTORIAL", 137 },
		{ "Tutorial_End", 138 },
		{ "Mission_Begin", 139 },
		{ "Mission000", 140 },
		{ "Mission001", 141 },
		{ "Mission002", 142 },
		{ "Mission003", 143 },
		{ "Mission004", 144 },
		{ "Mission005", 145 },
		{ "Mission006", 146 },
		{ "Mission007", 147 },
		{ "Mission008", 148 },
		{ "Mission009", 149 },
		{ "Mission010", 150 },
		{ "Mission011", 151 },
		{ "Mission012", 152 },
		{ "Mission013", 153 },
		{ "Mission014", 154 },
		{ "Mission015", 155 },
		{ "Mission016", 156 },
		{ "Mission017", 157 },
		{ "Mission018", 158 },
		{ "Mission019", 159 },
		{ "Mission020", 160 },
		{ "Mission021", 161 },
		{ "Mission022", 162 },
		{ "Mission023", 163 },
		{ "Mission024", 164 },
		{ "Mission025", 165 },
		{ "Mission026", 166 },
		{ "Mission027", 167 },
		{ "Mission028", 168 },
		{ "Mission029", 169 },
		{ "Mission030", 170 },
		{ "Mission031", 171 },
		{ "Mission032", 172 },
		{ "Mission033", 173 },
		{ "Mission034", 174 },
		{ "Mission035", 175 },
		{ "Mission036", 176 },
		{ "Mission037", 177 },
		{ "Mission038", 178 },
		{ "Mission039", 179 },
		{ "Objective000", 180 },
		{ "Objective001", 181 },
		{ "Objective002", 182 },
		{ "Objective003", 183 },
		{ "Objective004", 184 },
		{ "Objective005", 185 },
		{ "Objective006", 186 },
		{ "Objective007", 187 },
		{ "Objective008", 188 },
		{ "Objective009", 189 },
		{ "Objective010", 190 },
		{ "Objective011", 191 },
		{ "Objective012", 192 },
		{ "Objective013", 193 },
		{ "Objective014", 194 },
		{ "Objective015", 195 },
		{ "Objective016", 196 },
		{ "Objective017", 197 },
		{ "Objective018", 198 },
		{ "Objective019", 199 },
		{ "Objective020", 200 },
		{ "Objective021", 201 },
		{ "Objective022", 202 },
		{ "Objective023", 203 },
		{ "Objective024", 204 },
		{ "Objective025", 205 },
		{ "Objective026", 206 },
		{ "Objective027", 207 },
		{ "Objective028", 208 },
		{ "Objective029", 209 },
		{ "Objective030", 210 },
		{ "Objective031", 211 },
		{ "Objective032", 212 },
		{ "Objective033", 213 },
		{ "Objective034", 214 },
		{ "Objective035", 215 },
		{ "Objective036", 216 },
		{ "Objective037", 217 },
		{ "Objective038", 218 },
		{ "Objective039", 219 },
		{ "Objective040", 220 },
		{ "Objective041", 221 },
		{ "Objective042", 222 },
		{ "Objective043", 223 },
		{ "Objective044", 224 },
		{ "Objective045", 225 },
		{ "Objective046", 226 },
		{ "Objective047", 227 },
		{ "Objective048", 228 },
		{ "Objective049", 229 },
		{ "Objective050", 230 },
		{ "Objective051", 231 },
		{ "Objective052", 232 },
		{ "Objective053", 233 },
		{ "Objective054", 234 },
		{ "Objective055", 235 },
		{ "Objective056", 236 },
		{ "Objective057", 237 },
		{ "Objective058", 238 },
		{ "Objective059", 239 },
		{ "Objective060", 240 },
		{ "Objective061", 241 },
		{ "Objective062", 242 },
		{ "Objective063", 243 },
		{ "Objective064", 244 },
		{ "Objective065", 245 },
		{ "Objective066", 246 },
		{ "Objective067", 247 },
		{ "Objective068", 248 },
		{ "Objective069", 249 },
		{ "Objective070", 250 },
		{ "Objective071", 251 },
		{ "Objective072", 252 },
		{ "Objective073", 253 },
		{ "Objective074", 254 },
		{ "Objective075", 255 },
		{ "Objective076", 256 },
		{ "Objective077", 257 },
		{ "Objective078", 258 },
		{ "Objective079", 259 },
		{ "Objective080", 260 },
		{ "Objective081", 261 },
		{ "Objective082", 262 },
		{ "Objective083", 263 },
		{ "Objective084", 264 },
		{ "Objective085", 265 },
		{ "Objective086", 266 },
		{ "Objective087", 267 },
		{ "Objective088", 268 },
		{ "Objective089", 269 },
		{ "Objective090", 270 },
		{ "Objective091", 271 },
		{ "Objective092", 272 },
		{ "Objective093", 273 },
		{ "Objective094", 274 },
		{ "Objective095", 275 },
		{ "Objective096", 276 },
		{ "Objective097", 277 },
		{ "Objective098", 278 },
		{ "Objective099", 279 },
		{ "Objective100", 280 },
		{ "Objective101", 281 },
		{ "Objective102", 282 },
		{ "Objective103", 283 },
		{ "Objective104", 284 },
		{ "Objective105", 285 },
		{ "Objective106", 286 },
		{ "Objective107", 287 },
		{ "Objective108", 288 },
		{ "Objective109", 289 },
		{ "Objective110", 290 },
		{ "Objective111", 291 },
		{ "Objective112", 292 },
		{ "Objective113", 293 },
		{ "Objective114", 294 },
		{ "Objective115", 295 },
		{ "Objective116", 296 },
		{ "Objective117", 297 },
		{ "Objective118", 298 },
		{ "Objective119", 299 },
		{ "Objective120", 300 },
		{ "Objective121", 301 },
		{ "Objective122", 302 },
		{ "Objective123", 303 },
		{ "Objective124", 304 },
		{ "Objective125", 305 },
		{ "Objective126", 306 },
		{ "Objective127", 307 },
		{ "Objective128", 308 },
		{ "Objective129", 309 },
		{ "Objective130", 310 },
		{ "Objective131", 311 },
		{ "Objective132", 312 },
		{ "Objective133", 313 },
		{ "Objective134", 314 },
		{ "Objective135", 315 },
		{ "Objective136", 316 },
		{ "Objective137", 317 },
		{ "Objective138", 318 },
		{ "Objective139", 319 },
		{ "Objective140", 320 },
		{ "Objective141", 321 },
		{ "Objective142", 322 },
		{ "Objective143", 323 },
		{ "Objective144", 324 },
		{ "Objective145", 325 },
		{ "Objective146", 326 },
		{ "Objective147", 327 },
		{ "Objective148", 328 },
		{ "Objective149", 329 },
		{ "Objective150", 330 },
		{ "Objective151", 331 },
		{ "Objective152", 332 },
		{ "Objective153", 333 },
		{ "Objective154", 334 },
		{ "Objective155", 335 },
		{ "Objective156", 336 },
		{ "Objective157", 337 },
		{ "Objective158", 338 },
		{ "Objective159", 339 },
		{ "Objective160", 340 },
		{ "Objective161", 341 },
		{ "Objective162", 342 },
		{ "Objective163", 343 },
		{ "Objective164", 344 },
		{ "Objective165", 345 },
		{ "Objective166", 346 },
		{ "Objective167", 347 },
		{ "Objective168", 348 },
		{ "Objective169", 349 },
		{ "Objective170", 350 },
		{ "Objective171", 351 },
		{ "Objective172", 352 },
		{ "Objective173", 353 },
		{ "Objective174", 354 },
		{ "Objective175", 355 },
		{ "Objective176", 356 },
		{ "Objective177", 357 },
		{ "Objective178", 358 },
		{ "Objective179", 359 },
		{ "Objective180", 360 },
		{ "Objective181", 361 },
		{ "Objective182", 362 },
		{ "Objective183", 363 },
		{ "Objective184", 364 },
		{ "Objective185", 365 },
		{ "Objective186", 366 },
		{ "Objective187", 367 },
		{ "Objective188", 368 },
		{ "Objective189", 369 },
		{ "Objective190", 370 },
		{ "Objective191", 371 },
		{ "Objective192", 372 },
		{ "Objective193", 373 },
		{ "Objective194", 374 },
		{ "Objective195", 375 },
		{ "Objective196", 376 },
		{ "Objective197", 377 },
		{ "Objective198", 378 },
		{ "Objective199", 379 },
		{ "Objective200", 380 },
		{ "Objective201", 381 },
		{ "Objective202", 382 },
		{ "Objective203", 383 },
		{ "Objective204", 384 },
		{ "Objective205", 385 },
		{ "Objective206", 386 },
		{ "Objective207", 387 },
		{ "Objective208", 388 },
		{ "Objective209", 389 },
		{ "Objective210", 390 },
		{ "Objective211", 391 },
		{ "Objective212", 392 },
		{ "Objective213", 393 },
		{ "Objective214", 394 },
		{ "Objective215", 395 },
		{ "Objective216", 396 },
		{ "Objective217", 397 },
		{ "Objective218", 398 },
		{ "Objective219", 399 },
		{ "Objective220", 400 },
		{ "Objective221", 401 },
		{ "Objective222", 402 },
		{ "Objective223", 403 },
		{ "Objective224", 404 },
		{ "Objective225", 405 },
		{ "Objective226", 406 },
		{ "Objective227", 407 },
		{ "Objective228", 408 },
		{ "Objective229", 409 },
		{ "Objective230", 410 },
		{ "Objective231", 411 },
		{ "Objective232", 412 },
		{ "Objective233", 413 },
		{ "Objective234", 414 },
		{ "Objective235", 415 },
		{ "Objective236", 416 },
		{ "Objective237", 417 },
		{ "Objective238", 418 },
		{ "Objective239", 419 },
		{ "Objective240", 420 },
		{ "Objective241", 421 },
		{ "Objective242", 422 },
		{ "Objective243", 423 },
		{ "Objective244", 424 },
		{ "Objective245", 425 },
		{ "Objective246", 426 },
		{ "Objective247", 427 },
		{ "Objective248", 428 },
		{ "Objective249", 429 },
		{ "Objective250", 430 },
		{ "Objective251", 431 },
		{ "Objective252", 432 },
		{ "Objective253", 433 },
		{ "Objective254", 434 },
		{ "Objective255", 435 },
		{ "Objective256", 436 },
		{ "Objective257", 437 },
		{ "Objective258", 438 },
		{ "Objective259", 439 },
		{ "Objective260", 440 },
		{ "Objective261", 441 },
		{ "Objective262", 442 },
		{ "Objective263", 443 },
		{ "Objective264", 444 },
		{ "Objective265", 445 },
		{ "Objective266", 446 },
		{ "Objective267", 447 },
		{ "Objective268", 448 },
		{ "Objective269", 449 },
		{ "Objective270", 450 },
		{ "Objective271", 451 },
		{ "Objective272", 452 },
		{ "Objective273", 453 },
		{ "Objective274", 454 },
		{ "Objective275", 455 },
		{ "Objective276", 456 },
		{ "Objective277", 457 },
		{ "Objective278", 458 },
		{ "Objective279", 459 },
		{ "Objective280", 460 },
		{ "Objective281", 461 },
		{ "Objective282", 462 },
		{ "Objective283", 463 },
		{ "Objective284", 464 },
		{ "Objective285", 465 },
		{ "Objective286", 466 },
		{ "Objective287", 467 },
		{ "Objective288", 468 },
		{ "Objective289", 469 },
		{ "Objective290", 470 },
		{ "Objective291", 471 },
		{ "Objective292", 472 },
		{ "Objective293", 473 },
		{ "Objective294", 474 },
		{ "Objective295", 475 },
		{ "Objective296", 476 },
		{ "Objective297", 477 },
		{ "Objective298", 478 },
		{ "Objective299", 479 },
		{ "PlatinumEvents", 480 },
		{ "UpgradesStore", 481 },
		{ "Credits", 482 },
		{ "Mission_End", 483 }
	};

	// FUNCTION: ENGINE 0x10578F10
	template<> void EnumInfo<proto::Unlockable>::Get(const char** name, const EnumValue** values, int* count, const char** code)
	{
		*name = "proto::Unlockable";
		*code = "p";
		*values = sUnlockableValues;
		*count = 484;
	}

	static const EnumValue sUnlockableTypeValues[] =
	{
		{ "Power", 0 },
		{ "Locomotion", 1 },
		{ "Health", 2 },
		{ "Combat", 3 },
		{ "Disguise", 4 },
		{ "Vehicle", 5 },
		{ "Weapon", 6 }
	};

	// FUNCTION: ENGINE 0x10578F50
	template<> void EnumInfo<proto::UnlockableType>::Get(const char** name, const EnumValue** values, int* count, const char** code)
	{
		*name = "proto::UnlockableType";
		*code = "p";
		*values = sUnlockableTypeValues;
		*count = 7;
	}

	static const EnumValue sPurchaseTypeValues[] =
	{
		{ "EP", 0 },
		{ "BWCommander", 1 },
		{ "BlackhawkBaseGuy", 2 },
		{ "ApacheBaseGuy", 3 },
		{ "APCBaseGuy", 4 },
		{ "AbramsBaseGuy", 5 },
		{ "BlackhawkEnemy", 6 },
		{ "ApacheEnemy", 7 },
		{ "APCEnemy", 8 },
		{ "AbramsEnemy", 9 },
		{ "JavelinBaseGuy", 10 },
		{ "GrenadeLauncherBaseGuy", 11 },
		{ "RifleBaseGuy", 12 },
		{ "SAWBaseGuy", 13 },
		{ "SniperRifleBaseGuy", 14 },
		{ "JavelinEnemy", 15 },
		{ "GrenadeLauncherEnemy", 16 },
		{ "RifleEnemy", 17 },
		{ "SAWEnemy", 18 },
		{ "SniperRifleEnemy", 19 },
		{ "SubCategory", 20 }
	};

	// FUNCTION: ENGINE 0x10578F90
	template<> void EnumInfo<proto::PurchaseType>::Get(const char** name, const EnumValue** values, int* count, const char** code)
	{
		*name = "proto::PurchaseType";
		*code = "p";
		*values = sPurchaseTypeValues;
		*count = 21;
	}

	static const EnumValue sNecessityTypeValues[] =
	{
		{ "General", 0 },
		{ "Core", 1 }
	};

	// FUNCTION: ENGINE 0x10578FD0
	template<> void EnumInfo<proto::NecessityType>::Get(const char** name, const EnumValue** values, int* count, const char** code)
	{
		*name = "proto::NecessityType";
		*code = "p";
		*values = sNecessityTypeValues;
		*count = 2;
	}

	static const EnumValue sUnlockableMultiplierConfigValues[] =
	{
		{ "None", 0 },
		{ "Interlaced", 1 }
	};

	// FUNCTION: ENGINE 0x10579090
	template<> void EnumInfo<proto::UnlockableMultiplierConfig>::Get(const char** name, const EnumValue** values, int* count, const char** code)
	{
		*name = "proto::UnlockableMultiplierConfig";
		*code = "pn";
		*values = sUnlockableMultiplierConfigValues;
		*count = 2;
	}

	// FUNCTION: ENGINE 0x105798D0
	void Unknown105798D0()
	{
	}
}

namespace proto
{
	// FUNCTION: ENGINE 0x10579010
	content::ClassInfo* UnlockableInfo::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::UnlockableInfo";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10579050
	content::ClassInfo* UnlockablesList::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::UnlockablesList";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10579A60
	void Unknown10579A60()
	{
	}

	// FUNCTION: ENGINE 0x10579A70
	void Unknown10579A70()
	{
	}
}

namespace engine
{
	// 0x11274808: the name "Unlockables" of the database subject
	extern core::Name<core::CaseSensitiveKey> gUnlockables;
	// 0x11274818: the name "UnlockablesPurchaseTypeCount"
	extern core::Name<core::CaseSensitiveKey> gUnlockablesPurchaseTypeCount;
	// 0x112738D0: the scenario's listeners
	extern MessageListeners gScenario10;
}

namespace proto
{
	// 0x10579210: changes one flag of an unlockable in the database (the engine's)
	void ChangeUnlockableFlag(int unlockable, int bit, bool on);

	// FUNCTION: ENGINE 0x10579140
	// NONMATCHING: the engine passes the word on the stack and the index and bit in registers, ours the word in edx too
#ifdef NONMATCHING
	// Sets or clears one flag of a word of the table (the flag counts from the byte of the unlockable)
	static __declspec(noinline) unsigned int ChangeFlag(int index, int bit, unsigned int word, bool on)
	{
		unsigned int mask = (1 << bit) << ((index % 4) * 8);
		if (on)
		{
			return word | mask;
		}
		return word & ~mask;
	}
#endif

	// FUNCTION: ENGINE 0x10579210
	// NONMATCHING: calls the word helper, whose register convention differs (30 %)
#ifdef NONMATCHING
	// Changes one flag of an unlockable in the database
	void ChangeUnlockableFlag(int unlockable, int bit, bool on)
	{
		engine::GameDatabase* database = engine::gGameDatabase;
		unsigned int word = unlockable / 4;
		int old = database->GetInt(engine::gUnlockables, 0, word);
		int changed = ChangeFlag(unlockable, bit, old, on);
		if (old != changed)
		{
			database->SetInt(engine::gUnlockables, 0, changed, word);
		}
	}
#endif

	// FUNCTION: ENGINE 0x10579310
	bool UnlockTable::IsAvailable(int player, int unlockable)
	{
		int word = engine::gGameDatabase->GetInt(engine::gUnlockables, 0, unlockable / 4);
		return ((1 << ((unlockable % 4) * 8)) & word) ? true : false;
	}

	// FUNCTION: ENGINE 0x10579370
	void UnlockTable::SetAvailable(int player, int unlockable, bool on)
	{
		ChangeUnlockableFlag(unlockable, 0, on);
	}

	// FUNCTION: ENGINE 0x10579390
	bool UnlockTable::IsUnlocked(int player, int unlockable)
	{
		int word = engine::gGameDatabase->GetInt(engine::gUnlockables, 0, unlockable / 4);
		return ((2 << ((unlockable % 4) * 8)) & word) ? true : false;
	}

	// FUNCTION: ENGINE 0x10579450
	void UnlockTable::SetActivated(int player, int unlockable, bool on)
	{
		ChangeUnlockableFlag(unlockable, 2, on);
	}

	// FUNCTION: ENGINE 0x10579470
	bool UnlockTable::HasDisplayedInFE(int player, int unlockable)
	{
		int word = engine::gGameDatabase->GetInt(engine::gUnlockables, 0, unlockable / 4);
		return ((8 << ((unlockable % 4) * 8)) & word) ? true : false;
	}

	// FUNCTION: ENGINE 0x105794D0
	void UnlockTable::SetDisplayedInFE(int player, int unlockable, bool on)
	{
		ChangeUnlockableFlag(unlockable, 3, on);
	}

	// FUNCTION: ENGINE 0x10579BF0
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	int UnlockTable::GetUnlockableEnum(unsigned int list, int index)
	{
		if (list > 6 || lists[list] == 0)
		{
			return 0;
		}
		if (index < 0 || index >= (int)lists[list]->GetCount())
		{
			return 0;
		}
		return lists[list]->begin[index].unlockable;
	}
#endif

	// FUNCTION: ENGINE 0x10579C40
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	int UnlockTable::GetNecessityType(unsigned int list, int index)
	{
		if (list > 6 || lists[list] == 0 || index < 0 || index >= (int)lists[list]->GetCount())
		{
			return 0;
		}
		return lists[list]->begin[index].necessityType;
	}
#endif

	// FUNCTION: ENGINE 0x1057A0E0
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	int UnlockTable::GetPurchaseType(unsigned int list, int index)
	{
		if (list > 6 || lists[list] == 0 || index < 0 || index >= (int)lists[list]->GetCount())
		{
			return 0;
		}
		return lists[list]->begin[index].purchaseType;
	}
#endif

	// FUNCTION: ENGINE 0x1057A130
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	int UnlockTable::GetPurchaseCost(unsigned int list, int index)
	{
		if (list > 6 || lists[list] == 0 || index < 0 || index >= (int)lists[list]->GetCount())
		{
			return 0;
		}
		return lists[list]->begin[index].purchaseCost;
	}
#endif

	// FUNCTION: ENGINE 0x1057A180
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	int* UnlockTable::GetFEIdentifier(unsigned int list, int index)
	{
		if (list > 6 || lists[list] == 0 || index < 0 || index >= (int)lists[list]->GetCount())
		{
			return 0;
		}
		return &lists[list]->begin[index].feIdentifier;
	}
#endif

	// FUNCTION: ENGINE 0x1057A1D0
	int UnlockTable::GetUnlockablesListCount(unsigned int list)
	{
		if (list > 6 || lists[list] == 0)
		{
			return 0;
		}
		return lists[list]->GetCount();
	}

	// FUNCTION: ENGINE 0x10579C90
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	bool UnlockTable::GetAvailable(unsigned int list, int index)
	{
		if (list > 6 || lists[list] == 0 || index < 0 || index >= (int)lists[list]->GetCount())
		{
			return false;
		}
		return IsAvailable(0, lists[list]->begin[index].unlockable);
	}
#endif

	// FUNCTION: ENGINE 0x10579D80
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	bool UnlockTable::GetAcquired(unsigned int list, int index)
	{
		if (list > 6 || lists[list] == 0 || index < 0 || index >= (int)lists[list]->GetCount())
		{
			return false;
		}
		return IsUnlocked(0, lists[list]->begin[index].unlockable);
	}
#endif

	// FUNCTION: ENGINE 0x10579DE0
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	bool UnlockTable::GetDisplayedInFE(unsigned int list, int index)
	{
		if (list > 6 || lists[list] == 0 || index < 0 || index >= (int)lists[list]->GetCount())
		{
			return false;
		}
		int unlockable = lists[list]->begin[index].unlockable;
		int word = engine::gGameDatabase->GetInt(engine::gUnlockables, 0, unlockable / 4);
		return ((8 << ((unlockable % 4) * 8)) & word) != 0;
	}
#endif

	// FUNCTION: ENGINE 0x10579CF0
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	bool UnlockTable::GetPrerequisiteSatisfied(unsigned int list, int index)
	{
		if (list > 6 || lists[list] == 0 || index < 0 || index >= (int)lists[list]->GetCount())
		{
			return false;
		}
		UnlockableInfo* entry = &lists[list]->begin[index];
		IsAvailable(0, entry->unlockable);
		if (entry->prerequisite != 0 && !IsUnlocked(0, entry->prerequisite))
		{
			return false;
		}
		return true;
	}
#endif

	// FUNCTION: ENGINE 0x1057A200
	// NONMATCHING: the engine puts the not found result before the found one and compares in another operand order (best 98 %, usually 60 %)
#ifdef NONMATCHING
	void UnlockTable::SetDisplayedInFE(unsigned int list, int index, bool displayed)
	{
		if (list <= 6 && lists[list] != 0 && index >= 0 && index < (int)lists[list]->GetCount())
		{
			ChangeUnlockableFlag(*(int*)((index << 5) + (int)lists[list]->begin), 3, displayed);
		}
	}
#endif

	// FUNCTION: ENGINE 0x105795A0
	void UnlockTable::SetUnlockableOfInterest(int unlockable)
	{
		unlockableOfInterest = unlockable;
	}

	// FUNCTION: ENGINE 0x105795B0
	int UnlockTable::GetUnlockableOfInterest()
	{
		return unlockableOfInterest;
	}

	// FUNCTION: ENGINE 0x10579280
	void Unknown10579280()
	{
		if (gUnlockTable != 0)
		{
			delete gUnlockTable;
		}
		gUnlockTable = 0;
	}

	// FUNCTION: ENGINE 0x105795D0
	void UnlockTable::ClearPurchaseTypeCount(int purchaseType)
	{
		engine::gGameDatabase->SetInt(engine::gUnlockablesPurchaseTypeCount, 0, 0, purchaseType);
	}

	// FUNCTION: ENGINE 0x105795C0
	int UnlockTable::GetCategoryPurchaseType()
	{
		return 20;
	}

	namespace fightitems
	{
		namespace motion
		{
			bool __stdcall IsUnlockableAvailable(int player, int unlockable);
		}
	}

	// FUNCTION: ENGINE 0x10579600
	// NONMATCHING: the engine keeps the table pointer in a register across the availability calls; the loop of ours does not (best 7 %)
#ifdef NONMATCHING
	int UnlockTable::CountUnlocked(int first, int last)
	{
		int count = 0;
		if (first != 0 && last != 0)
		{
			int index = last;
			if (last >= first)
			{
				for (; index >= first; index--)
				{
					if (fightitems::motion::IsUnlockableAvailable(0, index))
					{
						break;
					}
				}
			}
			count = index - first + 1;
		}
		return count;
	}
#endif

	// FUNCTION: ENGINE 0x10579560
	void UnlockTable::SetAllActivated(int player, bool on)
	{
		for (int i = 0; i < 484; i++)
		{
			SetActivated(player, i, on);
		}
	}

	// FUNCTION: ENGINE 0x105792D0
	void UnlockTable::SendAcquired(int unlockable)
	{
		UnlockableAcquiredScenarioMessage message(unlockable);
		engine::SendMessage(&message, &engine::gScenario10);
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			// FUNCTION: ENGINE 0x105793F0
			bool __stdcall IsUnlockableAvailable(int player, int unlockable)
			{
				int word = engine::gGameDatabase->GetInt(engine::gUnlockables, 0, unlockable / 4);
				return ((4 << ((unlockable % 4) * 8)) & word) ? true : false;
			}
		}
	}
}

// The meta types of the enumerations (explicit instances)
template content::EnumMetaType* content::GetEnumMetaType<proto::Unlockable>();
template content::EnumMetaType* content::GetEnumMetaType<proto::UnlockableType>();
template content::EnumMetaType* content::GetEnumMetaType<proto::PurchaseType>();
template content::EnumMetaType* content::GetEnumMetaType<proto::NecessityType>();
template content::EnumMetaType* content::GetEnumMetaType<proto::UnlockableMultiplierConfig>();

// Kept copies (template instances and wrappers of this unit):
// FUNCTION: ENGINE 0x105796E0
// FUNCTION: ENGINE 0x10579760
// FUNCTION: ENGINE 0x105797E0
// FUNCTION: ENGINE 0x10578EA0
// FUNCTION: ENGINE 0x103CA920
