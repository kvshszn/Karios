#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "KariosCharacter.generated.h"

class UKariosAbilitySystemComponent;
class UKariosAttributeSet;
class UKariosMovementComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

/**
 * Base character for Karios. Owns ASC, attribute set, and the custom
 * movement component. Input bindings are Enhanced-Input based — the
 * IMC_Default and IA_* assets are authored in the editor and wired via
 * BP_KariosCharacter defaults.
 */
UCLASS(Blueprintable)
class KARIOS_API AKariosCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AKariosCharacter(const FObjectInitializer& ObjectInitializer);

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual void PawnClientRestart() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(BlueprintPure, Category="Karios")
	UKariosAttributeSet* GetKariosAttributes() const { return AttributeSet; }

protected:
	// Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Karios|Components")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Karios|Components")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Karios|Components")
	TObjectPtr<UKariosAbilitySystemComponent> AbilitySystem;

	UPROPERTY()
	TObjectPtr<UKariosAttributeSet> AttributeSet;

	// Enhanced Input — these are bound in BP defaults, not hardcoded paths.
	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> ChakraDashAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> ShunshinAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> SubstitutionAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> LightAttackAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> HeavyAttackAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> GuardAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> JutsuPrimaryAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> JutsuSecondaryAction;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Input")
	TObjectPtr<UInputAction> ThrowKunaiAction;

	// Handlers
	void Input_Move(const FInputActionValue& Value);
	void Input_Look(const FInputActionValue& Value);
	void Input_Jump();
	void Input_JumpReleased();
	void Input_ChakraDash();
	void Input_Shunshin();
	void Input_Substitution();
	void Input_LightAttack();
	void Input_HeavyAttack();
	void Input_GuardStart();
	void Input_GuardEnd();
	void Input_JutsuPrimary();
	void Input_JutsuSecondary();
	void Input_ThrowKunai();

private:
	void InitAbilitySystem();
	UKariosMovementComponent* GetKariosMovement() const;
};
