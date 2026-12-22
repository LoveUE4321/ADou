

#include "ADouCharacterBase.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "GAS/Abilities/ADouGameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"


// Sets default values
AADouCharacterBase::AADouCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(ReplicationMode);

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f); // ...at this rotation rate
	GetCharacterMovement()->JumpZVelocity = 600.f;
	GetCharacterMovement()->AirControl = 0.2f;
	GetCharacterMovement()->MaxWalkSpeed = 600.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2048.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;

	ADouAttributeSet = CreateDefaultSubobject<UADouAttributeSet>(TEXT("ADouAttributeSet"));

	AbilitySystemComponent->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("Effect.Dead"))).AddUObject(this, &AADouCharacterBase::OnDeadTagChanged);

}

TArray<FGameplayAbilitySpecHandle> AADouCharacterBase::GrantedAbilities(TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant, const int32 Level)
{
	if (!AbilitySystemComponent || !HasAuthority())
		return TArray<FGameplayAbilitySpecHandle>();

	TArray<FGameplayAbilitySpecHandle> GrantedAbilityHandles;
	for (auto Ability : AbilitiesToGrant)
	{
		if (Ability)
		{
			bool bAutoActivate = false;
			const UADouGameplayAbility* ADouAbility = Cast<UADouGameplayAbility>(Ability->GetDefaultObject());
			if (ADouAbility)
			{
				bAutoActivate = ADouAbility->bAutoActivateWhenGranted;
			}

			FGameplayAbilitySpec AbilitySpec(Ability, Level, INDEX_NONE, this);
			FGameplayAbilitySpecHandle SpecHandle = AbilitySystemComponent->GiveAbility(AbilitySpec);
			GrantedAbilityHandles.Add(SpecHandle);

			if (bAutoActivate)
			{
				AbilitySystemComponent->TryActivateAbility(SpecHandle);
				//AbilitySystemComponent->TryActivateAbilityByClass(AbilityClass); // or by class
			}
		}
	}

	SendAbilityChangedEvent();
	return GrantedAbilityHandles;
}

void AADouCharacterBase::RemoveAbilities(TArray<FGameplayAbilitySpecHandle> AbilityHandles)
{}

UAbilitySystemComponent* AADouCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AADouCharacterBase::SendAbilityChangedEvent()
{
	FGameplayEventData Payload;
	Payload.Instigator = this;
	Payload.Target = this;
	Payload.EventTag = FGameplayTag::RequestGameplayTag(FName("Event.AbilityChanged"));

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, Payload.EventTag, Payload);
}

// Called when the game starts or when spawned
void AADouCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsValid(AbilitySystemComponent))
		return;

	AbilitySystemComponent->InitAbilityActorInfo(this, this);

	if (!HasAuthority())
		return;

	GrantedAbilities(StartupAbilities);
}

void AADouCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
		GrantedAbilities(StartupAbilities);
	}
}

void AADouCharacterBase::OnRep_PlayerState()
{
	if(AbilitySystemComponent)
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
}

void AADouCharacterBase::OnDeadTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (NewCount > 0)
	{
		HandleDeath();
	}
}

// Called every frame
void AADouCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AADouCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AADouCharacterBase::HandleDeath_Implementation()
{
	//SetIsAlive(false);

	//GetMesh()->SetSimulatePhysics(true);
	//GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	//GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	//GetCharacterMovement()->DisableMovement();
	//
	//FVector Impulse = GetActorForwardVector() * -20000.0f;// +FVector(0, 0, 300.0f);
	//Impulse.Z = 15000.0f; // Add upward force
	//GetMesh()->AddImpulseAtLocation(Impulse, GetActorLocation(), NAME_None);
}
