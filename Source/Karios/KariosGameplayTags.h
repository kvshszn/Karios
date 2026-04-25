#pragma once

#include "NativeGameplayTags.h"

namespace KariosTags
{
	// Abilities
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Substitution);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ChakraDash);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Shunshin);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_WallRun);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Jutsu_Offensive);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Jutsu_Utility);

	// States
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Dashing);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Shunshinning);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_WallRunning);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Clashing);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Guarding);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_PostureBroken);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_CloseCombat);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Dead);

	// Attributes (for set-by-caller magnitudes)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Chakra);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Posture);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Health);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Stamina);

	// Events
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Melee_LightHit);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Melee_HeavyHit);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Clash_Triggered);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Posture_Broken);
}
