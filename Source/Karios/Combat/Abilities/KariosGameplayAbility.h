#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "KariosGameplayAbility.generated.h"

/**
 * Base class for all Karios abilities. Provides a convenience hook for
 * chakra-cost commits (as a uniform set-by-caller magnitude) so every
 * ability doesn't need a bespoke GE asset just to drain N chakra.
 */
UCLASS(Abstract)
class KARIOS_API UKariosGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UKariosGameplayAbility();

	/** Chakra to consume on successful activation. */
	UPROPERTY(EditDefaultsOnly, Category="Karios|Cost")
	float ChakraCost = 0.0f;

	/** Effect used to apply the chakra cost. Typically a GE with set-by-caller Attribute.Chakra. */
	UPROPERTY(EditDefaultsOnly, Category="Karios|Cost")
	TSubclassOf<class UGameplayEffect> ChakraCostEffect;

protected:
	bool CommitChakraCost(const FGameplayAbilitySpecHandle Handle,
	                      const FGameplayAbilityActorInfo* ActorInfo,
	                      const FGameplayAbilityActivationInfo ActivationInfo);
};
