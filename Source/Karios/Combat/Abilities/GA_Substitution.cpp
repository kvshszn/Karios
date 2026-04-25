#include "Combat/Abilities/GA_Substitution.h"
#include "Character/KariosCharacter.h"
#include "KariosGameplayTags.h"
#include "Engine/World.h"

UGA_Substitution::UGA_Substitution()
{
	AbilityTags.AddTag(KariosTags::Ability_Substitution);
	ChakraCost = 25.0f;
}

void UGA_Substitution::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                        const FGameplayAbilityActorInfo* ActorInfo,
                                        const FGameplayAbilityActivationInfo ActivationInfo,
                                        const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	CommitChakraCost(Handle, ActorInfo, ActivationInfo);

	AKariosCharacter* Character = Cast<AKariosCharacter>(ActorInfo->AvatarActor.Get());
	if (!Character)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	const FVector Origin = Character->GetActorLocation();
	const FVector Backward = -Character->GetActorForwardVector();
	const FVector Target = Origin + Backward * BackwardDisplacement;

	// Spawn decoy at origin (log + smoke). Actual VFX/log asset wired in BP default.
	if (DecoyClass && Character->GetWorld())
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		Character->GetWorld()->SpawnActor<AActor>(DecoyClass, Origin, Character->GetActorRotation(), Params);
	}

	// Teleport character backward. No interp — substitution is instantaneous by design.
	Character->SetActorLocation(Target, /*bSweep*/ true);

	// Brief invincibility could be applied via a GameplayEffect with Immunity.
	// Left as a TODO so the immunity GE can be authored in the editor.

	FTimerHandle TimerHandle;
	Character->GetWorldTimerManager().SetTimer(TimerHandle, [this, Handle, ActorInfo, ActivationInfo]()
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
	}, InvincibilitySeconds, false);
}
