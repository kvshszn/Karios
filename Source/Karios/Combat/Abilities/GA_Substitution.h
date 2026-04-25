#pragma once

#include "CoreMinimal.h"
#include "Combat/Abilities/KariosGameplayAbility.h"
#include "GA_Substitution.generated.h"

/**
 * Substitution Jutsu — the dodge. Swaps the character with a decoy log
 * at the current location, displaces them 500-700 units backward, and
 * grants a brief invincibility window while the decoy absorbs the incoming hit.
 */
UCLASS()
class KARIOS_API UGA_Substitution : public UKariosGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Substitution();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	                             const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo,
	                             const FGameplayEventData* TriggerEventData) override;

protected:
	/** Decoy actor to spawn at origin (a log, smoke puff VFX, etc). */
	UPROPERTY(EditDefaultsOnly, Category="Karios|Substitution")
	TSubclassOf<AActor> DecoyClass;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Substitution")
	float BackwardDisplacement = 600.0f;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Substitution")
	float InvincibilitySeconds = 0.25f;
};
