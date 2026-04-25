#pragma once

#include "CoreMinimal.h"
#include "Combat/Abilities/KariosGameplayAbility.h"
#include "GA_ChakraDash.generated.h"

UCLASS()
class KARIOS_API UGA_ChakraDash : public UKariosGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_ChakraDash();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	                             const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo,
	                             const FGameplayEventData* TriggerEventData) override;
};
