#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"

#include "CombatAttributeSet.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))

class UCombatAttributeSet :  public UAttributeSet
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCombatAttributeSet();

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_AttackRange)
	FGameplayAttributeData AttackRange;
	ATTRIBUTE_ACCESSORS_BASIC(UCombatAttributeSet, AttackRange);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_MaxAttackRange)
	FGameplayAttributeData MaxAttackRange;
	ATTRIBUTE_ACCESSORS_BASIC(UCombatAttributeSet, MaxAttackRange);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_AttackSpeed)
	FGameplayAttributeData AttackSpeed;
	ATTRIBUTE_ACCESSORS_BASIC(UCombatAttributeSet, AttackSpeed);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_MaxAttackSpeed)
	FGameplayAttributeData MaxAttackSpeed;
	ATTRIBUTE_ACCESSORS_BASIC(UCombatAttributeSet, MaxAttackSpeed);

protected:
	UFUNCTION()
	void OnRep_AttackRange(const FGameplayAttributeData& OldAttackRange)
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UCombatAttributeSet, AttackRange, OldAttackRange);
	}
	UFUNCTION()
	void OnRep_MaxAttackRange(const FGameplayAttributeData& OldMaxAttackRange)
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UCombatAttributeSet, MaxAttackRange, OldMaxAttackRange);
	}
	UFUNCTION()
	void OnRep_AttackSpeed(const FGameplayAttributeData& OldAttackSpeed)
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UCombatAttributeSet, AttackSpeed, OldAttackSpeed);
	}

	UFUNCTION()
	void OnRep_MaxAttackSpeed(const FGameplayAttributeData& OldMaxAttackSpeed)
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UCombatAttributeSet, MaxAttackSpeed, OldMaxAttackSpeed);
	}

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
};

 