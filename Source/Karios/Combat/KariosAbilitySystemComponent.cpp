#include "Combat/KariosAbilitySystemComponent.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayEffect.h"

UKariosAbilitySystemComponent::UKariosAbilitySystemComponent()
{
	SetIsReplicatedByDefault(true);
	ReplicationMode = EGameplayEffectReplicationMode::Mixed;
}

void UKariosAbilitySystemComponent::GrantStartupAbilities()
{
	if (bStartupAbilitiesGranted || !GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	for (const TSubclassOf<UGameplayAbility>& AbilityClass : StartupAbilities)
	{
		if (IsValid(AbilityClass))
		{
			const FGameplayAbilitySpec Spec(AbilityClass, 1, INDEX_NONE, this);
			GiveAbility(Spec);
		}
	}

	for (const TSubclassOf<UGameplayEffect>& EffectClass : StartupEffects)
	{
		if (IsValid(EffectClass))
		{
			FGameplayEffectContextHandle Context = MakeEffectContext();
			Context.AddSourceObject(GetOwner());
			const FGameplayEffectSpecHandle SpecHandle = MakeOutgoingSpec(EffectClass, 1.0f, Context);
			if (SpecHandle.IsValid())
			{
				ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
			}
		}
	}

	bStartupAbilitiesGranted = true;
}
