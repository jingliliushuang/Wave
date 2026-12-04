// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstance/WaveCharacterAnimInstance.h"
#include "WaveHeroAnimInstance.generated.h"

/**
 * 
 */
class AWaveHeroCharacter;
UCLASS()
class WAVE_API UWaveHeroAnimInstance : public UWaveCharacterAnimInstance
{
	GENERATED_BODY()
public:

	virtual void NativeInitializeAnimation()override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds)override;
protected:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Animation|LocomotionData")
	AWaveHeroCharacter* OwningHeroCharacter;
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Animation|LocomotionData")
	bool ShouldEnterRelaxState;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation|LocomotionData")
	float EnterRelaxStateThreshold = 5.0f;
	float IdleElpasedTime = 0.f;
};
