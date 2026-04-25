#include "Character/KariosCharacter.h"
#include "Movement/KariosMovementComponent.h"
#include "Combat/KariosAbilitySystemComponent.h"
#include "Attributes/KariosAttributeSet.h"
#include "KariosGameplayTags.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"

AKariosCharacter::AKariosCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UKariosMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw   = false;
	bUseControllerRotationRoll  = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 350.0f;
	CameraBoom->SocketOffset = FVector(0.0f, 45.0f, 50.0f);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 640.0f, 0.0f);

	AbilitySystem = CreateDefaultSubobject<UKariosAbilitySystemComponent>(TEXT("AbilitySystem"));
	AbilitySystem->SetIsReplicated(true);
	AbilitySystem->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UKariosAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* AKariosCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

UKariosMovementComponent* AKariosCharacter::GetKariosMovement() const
{
	return Cast<UKariosMovementComponent>(GetCharacterMovement());
}

void AKariosCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitAbilitySystem();
	if (AbilitySystem)
	{
		AbilitySystem->GrantStartupAbilities();
	}
}

void AKariosCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilitySystem();
}

void AKariosCharacter::InitAbilitySystem()
{
	if (AbilitySystem)
	{
		AbilitySystem->InitAbilityActorInfo(this, this);
	}
}

void AKariosCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->ClearAllMappings();
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void AKariosCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)            EIC->BindAction(MoveAction,            ETriggerEvent::Triggered, this, &AKariosCharacter::Input_Move);
		if (LookAction)            EIC->BindAction(LookAction,            ETriggerEvent::Triggered, this, &AKariosCharacter::Input_Look);
		if (JumpAction)            EIC->BindAction(JumpAction,            ETriggerEvent::Started,   this, &AKariosCharacter::Input_Jump);
		if (JumpAction)            EIC->BindAction(JumpAction,            ETriggerEvent::Completed, this, &AKariosCharacter::Input_JumpReleased);
		if (ChakraDashAction)      EIC->BindAction(ChakraDashAction,      ETriggerEvent::Started,   this, &AKariosCharacter::Input_ChakraDash);
		if (ShunshinAction)        EIC->BindAction(ShunshinAction,        ETriggerEvent::Started,   this, &AKariosCharacter::Input_Shunshin);
		if (SubstitutionAction)    EIC->BindAction(SubstitutionAction,    ETriggerEvent::Started,   this, &AKariosCharacter::Input_Substitution);
		if (LightAttackAction)     EIC->BindAction(LightAttackAction,     ETriggerEvent::Started,   this, &AKariosCharacter::Input_LightAttack);
		if (HeavyAttackAction)     EIC->BindAction(HeavyAttackAction,     ETriggerEvent::Started,   this, &AKariosCharacter::Input_HeavyAttack);
		if (GuardAction)           EIC->BindAction(GuardAction,           ETriggerEvent::Started,   this, &AKariosCharacter::Input_GuardStart);
		if (GuardAction)           EIC->BindAction(GuardAction,           ETriggerEvent::Completed, this, &AKariosCharacter::Input_GuardEnd);
		if (JutsuPrimaryAction)    EIC->BindAction(JutsuPrimaryAction,    ETriggerEvent::Started,   this, &AKariosCharacter::Input_JutsuPrimary);
		if (JutsuSecondaryAction)  EIC->BindAction(JutsuSecondaryAction,  ETriggerEvent::Started,   this, &AKariosCharacter::Input_JutsuSecondary);
		if (ThrowKunaiAction)      EIC->BindAction(ThrowKunaiAction,      ETriggerEvent::Started,   this, &AKariosCharacter::Input_ThrowKunai);
	}
}

void AKariosCharacter::Input_Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (!Controller || Axis.IsNearlyZero())
	{
		return;
	}
	const FRotator YawRot(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector Right   = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
	AddMovementInput(Forward, Axis.Y);
	AddMovementInput(Right,   Axis.X);
}

void AKariosCharacter::Input_Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(-Axis.Y);
}

void AKariosCharacter::Input_Jump()           { Jump(); if (UKariosMovementComponent* M = GetKariosMovement()) { M->TryChakraJump(); } }
void AKariosCharacter::Input_JumpReleased()   { StopJumping(); }

void AKariosCharacter::Input_ChakraDash()
{
	if (AbilitySystem)
	{
		AbilitySystem->TryActivateAbilitiesByTag(FGameplayTagContainer(KariosTags::Ability_ChakraDash));
	}
}

void AKariosCharacter::Input_Shunshin()
{
	if (AbilitySystem)
	{
		AbilitySystem->TryActivateAbilitiesByTag(FGameplayTagContainer(KariosTags::Ability_Shunshin));
	}
}

void AKariosCharacter::Input_Substitution()
{
	if (AbilitySystem)
	{
		AbilitySystem->TryActivateAbilitiesByTag(FGameplayTagContainer(KariosTags::Ability_Substitution));
	}
}

// Combat stubs — wired to BP-driven combo system or future C++ combat component.
void AKariosCharacter::Input_LightAttack()     {}
void AKariosCharacter::Input_HeavyAttack()     {}
void AKariosCharacter::Input_GuardStart()      {}
void AKariosCharacter::Input_GuardEnd()        {}
void AKariosCharacter::Input_JutsuPrimary()
{
	if (AbilitySystem)
	{
		AbilitySystem->TryActivateAbilitiesByTag(FGameplayTagContainer(KariosTags::Ability_Jutsu_Offensive));
	}
}
void AKariosCharacter::Input_JutsuSecondary()
{
	if (AbilitySystem)
	{
		AbilitySystem->TryActivateAbilitiesByTag(FGameplayTagContainer(KariosTags::Ability_Jutsu_Utility));
	}
}
void AKariosCharacter::Input_ThrowKunai()      {}
