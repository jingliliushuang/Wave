// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/WaveCharacterAnimInstance.h"
#include "Character/WaveBaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"
void UWaveCharacterAnimInstance::NativeInitializeAnimation()
{
    APawn* Pawn = TryGetPawnOwner();

    UE_LOG(LogTemp, Warning,
        TEXT("AnimInstance Initialize: Pawn = %s, Class = %s"),
        *GetNameSafe(Pawn),
        Pawn ? *GetNameSafe(Pawn->GetClass()) : TEXT("None")
    );

    OwningCharacter = Cast<AWaveBaseCharacter>(Pawn);

    if (!OwningCharacter)
    {
        UE_LOG(LogTemp, Error,
            TEXT("Cast to AWaveBaseCharacter Failed!"));

        return;
    }

    OwningMovementComponent =
        OwningCharacter->GetCharacterMovement();

    UE_LOG(LogTemp, Warning,
        TEXT("OwningCharacter and MovementComponent Initialized"));
}

void UWaveCharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	if (!OwningCharacter || !OwningMovementComponent)
	{
		return;
	}
	GroundSpeed = OwningCharacter->GetVelocity().Size2D();
	bHasAcceleration = OwningMovementComponent->GetCurrentAcceleration().SizeSquared2D() > 0.f;
	LocomotionDirection = UKismetAnimationLibrary::CalculateDirection(OwningCharacter->GetVelocity(), OwningCharacter->GetActorRotation());
}
