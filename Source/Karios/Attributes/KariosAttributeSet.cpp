#include "Attributes/KariosAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"
#include "KariosGameplayTags.h"

UKariosAttributeSet::UKariosAttributeSet()
{
	InitHealth(100.0f);
	InitMaxHealth(100.0f);
	InitChakra(100.0f);
	InitMaxChakra(100.0f);
	InitPosture(100.0f);
	InitMaxPosture(100.0f);
	InitStamina(100.0f);
	InitMaxStamina(100.0f);
}

void UKariosAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	else if (Attribute == GetChakraAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxChakra());
	}
	else if (Attribute == GetPostureAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxPosture());
	}
	else if (Attribute == GetStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxStamina());
	}
}

void UKariosAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		const float DamageDone = GetIncomingDamage();
		SetIncomingDamage(0.0f);
		if (DamageDone > 0.0f)
		{
			SetHealth(FMath::Clamp(GetHealth() - DamageDone, 0.0f, GetMaxHealth()));
		}
	}
}

void UKariosAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UKariosAttributeSet, Health,      COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UKariosAttributeSet, MaxHealth,   COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UKariosAttributeSet, Chakra,      COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UKariosAttributeSet, MaxChakra,   COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UKariosAttributeSet, Posture,     COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UKariosAttributeSet, MaxPosture,  COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UKariosAttributeSet, Stamina,     COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UKariosAttributeSet, MaxStamina,  COND_None, REPNOTIFY_Always);
}

void UKariosAttributeSet::OnRep_Health(const FGameplayAttributeData& Old)     { GAMEPLAYATTRIBUTE_REPNOTIFY(UKariosAttributeSet, Health, Old); }
void UKariosAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& Old)  { GAMEPLAYATTRIBUTE_REPNOTIFY(UKariosAttributeSet, MaxHealth, Old); }
void UKariosAttributeSet::OnRep_Chakra(const FGameplayAttributeData& Old)     { GAMEPLAYATTRIBUTE_REPNOTIFY(UKariosAttributeSet, Chakra, Old); }
void UKariosAttributeSet::OnRep_MaxChakra(const FGameplayAttributeData& Old)  { GAMEPLAYATTRIBUTE_REPNOTIFY(UKariosAttributeSet, MaxChakra, Old); }
void UKariosAttributeSet::OnRep_Posture(const FGameplayAttributeData& Old)    { GAMEPLAYATTRIBUTE_REPNOTIFY(UKariosAttributeSet, Posture, Old); }
void UKariosAttributeSet::OnRep_MaxPosture(const FGameplayAttributeData& Old) { GAMEPLAYATTRIBUTE_REPNOTIFY(UKariosAttributeSet, MaxPosture, Old); }
void UKariosAttributeSet::OnRep_Stamina(const FGameplayAttributeData& Old)    { GAMEPLAYATTRIBUTE_REPNOTIFY(UKariosAttributeSet, Stamina, Old); }
void UKariosAttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& Old) { GAMEPLAYATTRIBUTE_REPNOTIFY(UKariosAttributeSet, MaxStamina, Old); }
