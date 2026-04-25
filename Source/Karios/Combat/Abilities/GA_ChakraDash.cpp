#include "Combat/Abilities/GA_ChakraDash.h"
#include "Character/KariosCharacter.h"
#include "Movement/KariosMovementComponent.h"
#include "KariosGameplayTags.h"

UGA_ChakraDash::UGA_ChakraDash()
{
	AbilityTags.AddTag(KariosTags::Ability_ChakraDash);
	ActivationOwnedTags.AddTag(KariosTags::State_Dashing);
	ChakraCost = 15.0f;
}

void UGA_ChakraDash::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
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

	UKariosMovementComponent* Movement = Cast<UKariosMovementComponent>(Character->GetCharacterMovement());
	if (!Movement)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	const FVector Direction = Character->GetLastMovementInputVector().IsNearlyZero()
		? Character->GetActorForwardVector()
		: Character->GetLastMovementInputVector();

	Movement->StartChakraDash(Direction);

	// Ability ends when the movement component exits the dash custom move.
	// For simplicity we use a fixed timer matching the dash duration.
	FTimerHandle TimerHandle;
	Character->GetWorldTimerManager().SetTimer(TimerHandle, [this, Handle, ActorInfo, ActivationInfo]()
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
	}, 0.4f, false);
}
