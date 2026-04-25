#include "KariosGameplayTags.h"

namespace KariosTags
{
	UE_DEFINE_GAMEPLAY_TAG(Ability_Substitution,       "Ability.Substitution");
	UE_DEFINE_GAMEPLAY_TAG(Ability_ChakraDash,         "Ability.ChakraDash");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Shunshin,           "Ability.Shunshin");
	UE_DEFINE_GAMEPLAY_TAG(Ability_WallRun,            "Ability.WallRun");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Jutsu_Offensive,    "Ability.Jutsu.Offensive");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Jutsu_Utility,      "Ability.Jutsu.Utility");

	UE_DEFINE_GAMEPLAY_TAG(State_Dashing,              "State.Dashing");
	UE_DEFINE_GAMEPLAY_TAG(State_Shunshinning,         "State.Shunshinning");
	UE_DEFINE_GAMEPLAY_TAG(State_WallRunning,          "State.WallRunning");
	UE_DEFINE_GAMEPLAY_TAG(State_Clashing,             "State.Clashing");
	UE_DEFINE_GAMEPLAY_TAG(State_Guarding,             "State.Guarding");
	UE_DEFINE_GAMEPLAY_TAG(State_PostureBroken,        "State.PostureBroken");
	UE_DEFINE_GAMEPLAY_TAG(State_CloseCombat,          "State.CloseCombat");
	UE_DEFINE_GAMEPLAY_TAG(State_Dead,                 "State.Dead");

	UE_DEFINE_GAMEPLAY_TAG(Attribute_Chakra,           "Attribute.Chakra");
	UE_DEFINE_GAMEPLAY_TAG(Attribute_Posture,          "Attribute.Posture");
	UE_DEFINE_GAMEPLAY_TAG(Attribute_Health,           "Attribute.Health");
	UE_DEFINE_GAMEPLAY_TAG(Attribute_Stamina,          "Attribute.Stamina");

	UE_DEFINE_GAMEPLAY_TAG(Event_Melee_LightHit,       "Event.Melee.LightHit");
	UE_DEFINE_GAMEPLAY_TAG(Event_Melee_HeavyHit,       "Event.Melee.HeavyHit");
	UE_DEFINE_GAMEPLAY_TAG(Event_Clash_Triggered,      "Event.Clash.Triggered");
	UE_DEFINE_GAMEPLAY_TAG(Event_Posture_Broken,       "Event.Posture.Broken");
}
