// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstance/WaveBaseAnimInstance.h"
#include "WaveCharacterAnimInstance.generated.h"

/**
 * 
 */
class AWaveBaseCharacter;
class UCharacterMovementComponent;
UCLASS()
class WAVE_API UWaveCharacterAnimInstance : public UWaveBaseAnimInstance
{
	GENERATED_BODY()
public:

	virtual void NativeInitializeAnimation()override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds)override;

protected:
	UPROPERTY()
	AWaveBaseCharacter* OwningCharacter;

	UPROPERTY()
	UCharacterMovementComponent* OwningMovementComponent;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category = "Animation|LocomotionData")
	float GroundSpeed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,Category = "Animation|LocomotionData")
	bool bHasAcceleration;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,Category = "Animation|LocomotionData")
	float LocomotionDirection;
};
