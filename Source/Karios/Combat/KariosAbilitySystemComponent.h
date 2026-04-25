#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "KariosAbilitySystemComponent.generated.h"

/**
 * Project-specific ASC. Keeps GAS customization in one place so the
 * character class stays lean and jutsu/ability code can evolve independently.
 */
UCLASS(ClassGroup=(Karios), meta=(BlueprintSpawnableComponent))
class KARIOS_API UKariosAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UKariosAbilitySystemComponent();

	/** Grant the starter ability set. Called once on possession. */
	void GrantStartupAbilities();

	/** Ability classes to grant on possess. Wired in BP_KariosCharacter defaults. */
	UPROPERTY(EditDefaultsOnly, Category="Karios|Abilities")
	TArray<TSubclassOf<class UGameplayAbility>> StartupAbilities;

	/** Effects applied once at spawn (attribute init defaults, regen loops). */
	UPROPERTY(EditDefaultsOnly, Category="Karios|Abilities")
	TArray<TSubclassOf<class UGameplayEffect>> StartupEffects;

private:
	bool bStartupAbilitiesGranted = false;
};
