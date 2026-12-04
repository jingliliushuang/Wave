// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAsset/DataAsset_StartUpData.h"
#include "DataAsset_HeroStartUpData.generated.h"

/**
 * 
 */
class UWaveAbilitySet;
UCLASS()
class WAVE_API UDataAsset_HeroStartUpData : public UDataAsset_StartUpData
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditDefaultsOnly, Category = "StartUpAbilityData")
	UWaveAbilitySet* WaveAbility;

public:
	virtual void GrantedGameplayAbilities(UWaveAbilitySystemComponent* ASC)override;
};
