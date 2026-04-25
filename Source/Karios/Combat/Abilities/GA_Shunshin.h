#pragma once

#include "CoreMinimal.h"
#include "Combat/Abilities/KariosGameplayAbility.h"
#include "GA_Shunshin.generated.h"

UCLASS()
class KARIOS_API UGA_Shunshin : public UKariosGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Shunshin();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	                             const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo,
	                             const FGameplayEventData* TriggerEventData) override;
};
