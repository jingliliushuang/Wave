// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "WaveAbilitySystemComponent.generated.h"

/**
 * 
 */

UCLASS()
class WAVE_API UWaveAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:
	void OnAbilityPressed(const FGameplayTag& InputTag);
	void OnAbilityReleased(const FGameplayTag& InputTag);
};
