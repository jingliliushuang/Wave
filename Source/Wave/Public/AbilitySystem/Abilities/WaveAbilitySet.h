// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "WaveAbilitySet.generated.h"

/**
 * 
 */
class UWaveAbilityBase;
USTRUCT(BlueprintType)
struct FWaveAbilitySet_GameplayAbility
{
    GENERATED_BODY()

    // 技能类
    UPROPERTY(EditDefaultsOnly)
    TSubclassOf<UWaveAbilityBase> Ability;

    // 技能等级
    UPROPERTY(EditDefaultsOnly)
    int32 AbilityLevel = 1;

    // 输入标签
    UPROPERTY(EditDefaultsOnly, Meta = (Categories = "InputTag"))
    FGameplayTag InputTag;

    bool IsValid()const;
};
UCLASS()
class WAVE_API UWaveAbilitySet : public UDataAsset
{
	GENERATED_BODY()
public:
    UPROPERTY(EditDefaultsOnly)
    TArray< FWaveAbilitySet_GameplayAbility> HeroAbilities;
};
