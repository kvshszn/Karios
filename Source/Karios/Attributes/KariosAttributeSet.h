#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "KariosAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * Core attributes for a Karios character.
 *
 * Chakra   — resource for ninja mobility and jutsu. Regens after a delay.
 * Posture  — guard/stagger resource. When broken, character is staggered.
 * Health   — lethality pool. Tuned for CoD-like TTK (fast death in ranged,
 *            longer in melee because posture is the real fight).
 * Stamina  — sprint / basic melee. Regens quickly, distinct from Chakra.
 */
UCLASS()
class KARIOS_API UKariosAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UKariosAttributeSet();

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Health, Category="Karios|Attributes")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UKariosAttributeSet, Health)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MaxHealth, Category="Karios|Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UKariosAttributeSet, MaxHealth)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Chakra, Category="Karios|Attributes")
	FGameplayAttributeData Chakra;
	ATTRIBUTE_ACCESSORS(UKariosAttributeSet, Chakra)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MaxChakra, Category="Karios|Attributes")
	FGameplayAttributeData MaxChakra;
	ATTRIBUTE_ACCESSORS(UKariosAttributeSet, MaxChakra)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Posture, Category="Karios|Attributes")
	FGameplayAttributeData Posture;
	ATTRIBUTE_ACCESSORS(UKariosAttributeSet, Posture)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MaxPosture, Category="Karios|Attributes")
	FGameplayAttributeData MaxPosture;
	ATTRIBUTE_ACCESSORS(UKariosAttributeSet, MaxPosture)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Stamina, Category="Karios|Attributes")
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(UKariosAttributeSet, Stamina)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MaxStamina, Category="Karios|Attributes")
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UKariosAttributeSet, MaxStamina)

	// Meta attribute — transient damage input, converted to Health loss in PostGameplayEffectExecute.
	UPROPERTY(BlueprintReadOnly, Category="Karios|Attributes")
	FGameplayAttributeData IncomingDamage;
	ATTRIBUTE_ACCESSORS(UKariosAttributeSet, IncomingDamage)

protected:
	UFUNCTION() void OnRep_Health(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_Chakra(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_MaxChakra(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_Posture(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_MaxPosture(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_Stamina(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_MaxStamina(const FGameplayAttributeData& OldValue);
};
