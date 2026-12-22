

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"
#include "GAS/AttributeSets/ADouAttributeSet.h"
#include "ADouCharacterBase.generated.h"

class UAbilitySystemComponent;

UCLASS()
class ADOU_API AADouCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AADouCharacterBase();

	UFUNCTION(BlueprintCallable, Category = "Abilities")
	TArray<FGameplayAbilitySpecHandle> GrantedAbilities(TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant, const int32 Level = 1);

	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void RemoveAbilities(TArray<FGameplayAbilitySpecHandle> AbilityHandles);


	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Nexus|Damage")
	void HandleDeath();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

	virtual void OnDeadTagChanged(const FGameplayTag CallbackTag, int32 NewCount);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	void SendAbilityChangedEvent();

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Abilities")
	UAbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Abilities")
	UADouAttributeSet* ADouAttributeSet;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ADou")
	EGameplayEffectReplicationMode ReplicationMode = EGameplayEffectReplicationMode::Mixed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADou")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
};
