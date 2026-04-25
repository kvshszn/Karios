#include "Combat/Abilities/GA_Shunshin.h"
#include "Character/KariosCharacter.h"
#include "Movement/KariosMovementComponent.h"
#include "KariosGameplayTags.h"

UGA_Shunshin::UGA_Shunshin()
{
	AbilityTags.AddTag(KariosTags::Ability_Shunshin);
	ActivationOwnedTags.AddTag(KariosTags::State_Shunshinning);
	ChakraCost = 40.0f;
}

void UGA_Shunshin::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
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

	// Shunshin direction = aim direction. Target = origin + aim * max range,
	// then the movement component clamps and does the interp.
	FRotator AimRot = Character->GetControlRotation();
	AimRot.Pitch = FMath::Clamp(AimRot.Pitch, -30.0f, 30.0f);
	const FVector Forward = FRotationMatrix(AimRot).GetUnitAxis(EAxis::X);
	const FVector Target = Character->GetActorLocation() + Forward * 1500.0f;

	Movement->StartShunshin(Target);

	FTimerHandle TimerHandle;
	Character->GetWorldTimerManager().SetTimer(TimerHandle, [this, Handle, ActorInfo, ActivationInfo]()
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
	}, 0.2f, false);
}
