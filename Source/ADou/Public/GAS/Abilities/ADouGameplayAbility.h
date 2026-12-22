

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "ADouGameplayAbility.generated.h"

/**
 * 
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))

class ADOU_API UADouGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
	
public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ADou|Ability")
	bool bAutoActivateWhenGranted = false;
	
};
