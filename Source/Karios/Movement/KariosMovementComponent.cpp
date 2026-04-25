#include "Movement/KariosMovementComponent.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"

UKariosMovementComponent::UKariosMovementComponent()
{
	MaxWalkSpeed = 600.0f;
	MaxAcceleration = 2048.0f;
	BrakingDecelerationWalking = 2048.0f;
	GroundFriction = 8.0f;
	JumpZVelocity = 560.0f;
	AirControl = 0.35f;
	bCanWalkOffLedgesWhenCrouching = true;
	NavAgentProps.bCanCrouch = true;
}

EKariosCustomMove UKariosMovementComponent::GetCustomMove() const
{
	if (MovementMode != MOVE_Custom)
	{
		return EKariosCustomMove::None;
	}
	return static_cast<EKariosCustomMove>(CustomMovementMode);
}

float UKariosMovementComponent::GetMaxSpeed() const
{
	switch (GetCustomMove())
	{
	case EKariosCustomMove::ChakraDashing:
		return MaxWalkSpeed * DashSpeedMultiplier;
	case EKariosCustomMove::WallRunning:
		return MaxWalkSpeed * WallRunSpeedMultiplier;
	case EKariosCustomMove::Shunshinning:
		// Shunshin uses interpolated translation, not velocity.
		return 0.0f;
	default:
		return Super::GetMaxSpeed();
	}
}

bool UKariosMovementComponent::CanAttemptJump() const
{
	return Super::CanAttemptJump() || GetCustomMove() == EKariosCustomMove::WallRunning;
}

void UKariosMovementComponent::PhysCustom(float DeltaTime, int32 Iterations)
{
	Super::PhysCustom(DeltaTime, Iterations);

	switch (GetCustomMove())
	{
	case EKariosCustomMove::WallRunning:
		TickWallRun(DeltaTime);
		break;
	case EKariosCustomMove::ChakraDashing:
		TickDash(DeltaTime);
		break;
	case EKariosCustomMove::Shunshinning:
		TickShunshin(DeltaTime);
		break;
	default:
		break;
	}
}

bool UKariosMovementComponent::TryStartWallRun()
{
	if (!IsFalling() || MovementMode == MOVE_Custom)
	{
		return false;
	}

	FVector Normal;
	if (!FindWallToRun(Normal))
	{
		return false;
	}

	WallNormal = Normal;
	WallRunElapsed = 0.0f;
	SetMovementMode(MOVE_Custom, static_cast<uint8>(EKariosCustomMove::WallRunning));
	return true;
}

void UKariosMovementComponent::StartChakraDash(const FVector& Direction)
{
	DashDirection = Direction.GetSafeNormal2D();
	if (DashDirection.IsNearlyZero())
	{
		DashDirection = CharacterOwner ? CharacterOwner->GetActorForwardVector() : FVector::ForwardVector;
	}
	DashElapsed = 0.0f;
	Velocity = DashDirection * (MaxWalkSpeed * DashSpeedMultiplier);
	SetMovementMode(MOVE_Custom, static_cast<uint8>(EKariosCustomMove::ChakraDashing));
}

void UKariosMovementComponent::StartShunshin(const FVector& TargetLocation)
{
	if (!CharacterOwner)
	{
		return;
	}
	ShunshinStart = CharacterOwner->GetActorLocation();
	const FVector Delta = TargetLocation - ShunshinStart;
	const FVector Clamped = Delta.GetClampedToMaxSize(ShunshinMaxRange);
	ShunshinTarget = ShunshinStart + Clamped;
	ShunshinElapsed = 0.0f;
	Velocity = FVector::ZeroVector;
	SetMovementMode(MOVE_Custom, static_cast<uint8>(EKariosCustomMove::Shunshinning));
}

void UKariosMovementComponent::ExitCustomMove()
{
	if (MovementMode != MOVE_Custom)
	{
		return;
	}
	SetMovementMode(IsMovingOnGround() ? MOVE_Walking : MOVE_Falling);
}

bool UKariosMovementComponent::TryChakraJump()
{
	if (!IsFalling() || bUsedChakraJump)
	{
		return false;
	}
	Velocity.Z = JumpZVelocity * 1.1f;
	bUsedChakraJump = true;
	return true;
}

void UKariosMovementComponent::TickWallRun(float DeltaTime)
{
	WallRunElapsed += DeltaTime;
	if (WallRunElapsed >= WallRunDurationSeconds)
	{
		ExitCustomMove();
		return;
	}

	const FVector Along = FVector::CrossProduct(WallNormal, FVector::UpVector).GetSafeNormal();
	Velocity = Along * (MaxWalkSpeed * WallRunSpeedMultiplier);
	Velocity.Z = FMath::Max(Velocity.Z, -50.0f);
	if (CharacterOwner)
	{
		const FVector Delta = Velocity * DeltaTime;
		FHitResult Hit;
		SafeMoveUpdatedComponent(Delta, UpdatedComponent->GetComponentQuat(), true, Hit);
	}
}

void UKariosMovementComponent::TickDash(float DeltaTime)
{
	DashElapsed += DeltaTime;
	if (DashElapsed >= DashDurationSeconds)
	{
		ExitCustomMove();
		return;
	}
	const FVector Delta = DashDirection * (MaxWalkSpeed * DashSpeedMultiplier) * DeltaTime;
	FHitResult Hit;
	SafeMoveUpdatedComponent(Delta, UpdatedComponent->GetComponentQuat(), true, Hit);
}

void UKariosMovementComponent::TickShunshin(float DeltaTime)
{
	ShunshinElapsed += DeltaTime;
	const float Alpha = FMath::Clamp(ShunshinElapsed / ShunshinTravelTime, 0.0f, 1.0f);
	if (CharacterOwner)
	{
		const FVector NewLoc = FMath::Lerp(ShunshinStart, ShunshinTarget, Alpha);
		FHitResult Hit;
		SafeMoveUpdatedComponent(NewLoc - CharacterOwner->GetActorLocation(),
		                          UpdatedComponent->GetComponentQuat(), true, Hit);
	}
	if (Alpha >= 1.0f)
	{
		ExitCustomMove();
	}
}

bool UKariosMovementComponent::FindWallToRun(FVector& OutNormal) const
{
	if (!CharacterOwner)
	{
		return false;
	}
	const UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	const FVector Origin = CharacterOwner->GetActorLocation();
	const FVector Right = CharacterOwner->GetActorRightVector();
	const float TraceDist = 70.0f;

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(KariosWallRun), false, CharacterOwner);

	if (World->LineTraceSingleByChannel(Hit, Origin, Origin + Right * TraceDist, ECC_Visibility, Params)
	    || World->LineTraceSingleByChannel(Hit, Origin, Origin - Right * TraceDist, ECC_Visibility, Params))
	{
		if (FMath::Abs(Hit.Normal.Z) < 0.2f)
		{
			OutNormal = Hit.Normal;
			return true;
		}
	}
	return false;
}
