// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataAsset_StartUpData.generated.h"

/**
 * 
 */
class UWaveAbilitySet;
class UWaveAbilitySystemComponent;
class UWaveAbilityBase;
UCLASS()
class WAVE_API UDataAsset_StartUpData : public UDataAsset
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf< UWaveAbilityBase>> ActivateOnGivenAbilities;
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf< UWaveAbilityBase>> ReactiveAbilities;

	void GrantAbilities(const TArray<TSubclassOf< UWaveAbilityBase>>& InAbilitiesToGive, UWaveAbilitySystemComponent* InWarriorASCToGive, int32 ApplyLevel = 1);
public:
	virtual void GrantedGameplayAbilities(UWaveAbilitySystemComponent* ASC);
};
