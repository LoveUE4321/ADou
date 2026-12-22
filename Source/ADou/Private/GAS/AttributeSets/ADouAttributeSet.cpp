
#include "GAS/AttributeSets/ADouAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"


UADouAttributeSet::UADouAttributeSet()
{
	Health = 1.0f;
	MaxHealth = 100.0f;
	Damage = 0.0f;
}


void UADouAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UADouAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UADouAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
}

void UADouAttributeSet::PreAttributeChange(const FGameplayAttribute & Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
}

void UADouAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData & Data)
{
	Super::PostGameplayEffectExecute(Data);
	if (Data.EvaluatedData.Attribute == GetDamageAttribute())
	{
		const float DamageDone = GetDamage();
		SetDamage(0.0f);
		if (DamageDone > 0.0f)
		{
			const float NewHealth = FMath::Clamp(GetHealth() - DamageDone, 0.0f, GetMaxHealth());
			SetHealth(NewHealth);
		}
	}else if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(GetHealth());
	}
}

void UADouAttributeSet::PostAttributeChange(const FGameplayAttribute & Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);
	if (Attribute == GetHealthAttribute())
	{
		if (NewValue <= 0.f)
		{
			FGameplayTagContainer AbilityTags;
			AbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName("GameplayAbility.Death")));
			bool bActivated = GetOwningAbilitySystemComponent()->TryActivateAbilitiesByTag(AbilityTags);
			UE_LOG(LogTemp, Warning, TEXT("Death ability activated: %s"), bActivated ? TEXT("true") : TEXT("false"));
		}
	}
}
