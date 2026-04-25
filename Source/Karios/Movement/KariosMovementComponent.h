#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KariosMovementComponent.generated.h"

/**
 * Movement states specific to Karios parkour.
 *
 * Dashing and Shunshinning are short (sub-second) and authoritative — the
 * ability drives them via SetMovementMode(MOVE_Custom, EKariosCustomMove::X).
 * WallRunning is time-boxed and drains chakra (see DefaultGame.ini limits).
 */
UENUM(BlueprintType)
enum class EKariosCustomMove : uint8
{
	None            UMETA(DisplayName="None"),
	WallRunning     UMETA(DisplayName="Wall Running"),
	ChakraDashing   UMETA(DisplayName="Chakra Dashing"),
	Shunshinning    UMETA(DisplayName="Shunshinning")
};

UCLASS(ClassGroup=(Karios), meta=(BlueprintSpawnableComponent))
class KARIOS_API UKariosMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UKariosMovementComponent();

	virtual void PhysCustom(float DeltaTime, int32 Iterations) override;
	virtual float GetMaxSpeed() const override;
	virtual bool CanAttemptJump() const override;

	/** Returns the active custom move, or None if in a standard mode. */
	UFUNCTION(BlueprintPure, Category="Karios|Movement")
	EKariosCustomMove GetCustomMove() const;

	/** Enter wall-running. Returns true if a valid wall surface was found and entered. */
	UFUNCTION(BlueprintCallable, Category="Karios|Movement")
	bool TryStartWallRun();

	/** Enter chakra dash in the given world-space direction (normalized). */
	UFUNCTION(BlueprintCallable, Category="Karios|Movement")
	void StartChakraDash(const FVector& Direction);

	/** Enter shunshin toward TargetLocation. Handled as an ability-driven teleport with brief travel. */
	UFUNCTION(BlueprintCallable, Category="Karios|Movement")
	void StartShunshin(const FVector& TargetLocation);

	/** Exit any custom move back to walking/falling. */
	UFUNCTION(BlueprintCallable, Category="Karios|Movement")
	void ExitCustomMove();

	/** Double-jump helper — single chakra-powered second air jump. */
	UFUNCTION(BlueprintCallable, Category="Karios|Movement")
	bool TryChakraJump();

protected:
	UPROPERTY(EditDefaultsOnly, Category="Karios|Movement|WallRun")
	float WallRunDurationSeconds = 2.5f;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Movement|WallRun")
	float WallRunSpeedMultiplier = 1.2f;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Movement|Dash")
	float DashDurationSeconds = 0.35f;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Movement|Dash")
	float DashSpeedMultiplier = 2.8f;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Movement|Shunshin")
	float ShunshinMaxRange = 1500.0f;

	UPROPERTY(EditDefaultsOnly, Category="Karios|Movement|Shunshin")
	float ShunshinTravelTime = 0.12f;

private:
	// Wall-run internal state
	FVector WallNormal = FVector::ZeroVector;
	float WallRunElapsed = 0.0f;

	// Dash internal state
	FVector DashDirection = FVector::ZeroVector;
	float DashElapsed = 0.0f;

	// Shunshin internal state
	FVector ShunshinStart = FVector::ZeroVector;
	FVector ShunshinTarget = FVector::ZeroVector;
	float ShunshinElapsed = 0.0f;

	bool bUsedChakraJump = false;

	void TickWallRun(float DeltaTime);
	void TickDash(float DeltaTime);
	void TickShunshin(float DeltaTime);

	bool FindWallToRun(FVector& OutNormal) const;
};
