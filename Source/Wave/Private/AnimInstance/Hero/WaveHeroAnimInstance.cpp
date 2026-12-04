// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/Hero/WaveHeroAnimInstance.h"
#include "Character/WaveHeroCharacter.h"
void UWaveHeroAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	if (OwningCharacter)
	{
		OwningHeroCharacter = Cast<AWaveHeroCharacter>(OwningCharacter);
		
	}

}

void UWaveHeroAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
	if (bHasAcceleration)
	{
		IdleElpasedTime = 0.f;
		ShouldEnterRelaxState = false;
	}
	else
	{
		IdleElpasedTime += DeltaSeconds;
		ShouldEnterRelaxState = (IdleElpasedTime >= EnterRelaxStateThreshold);
	}
	
}
