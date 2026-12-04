// Fill out your copyright notice in the Description page of Project Settings.
#include "AbilitySystem/Abilities/WaveAbilitySet.h"

#include "DataAsset/DataAsset_StartUpData.h"
#include "AbilitySystem/WaveAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/WaveAbilityBase.h"
void UDataAsset_StartUpData::GrantAbilities(const TArray<TSubclassOf<UWaveAbilityBase>>& InAbilitiesToGive, UWaveAbilitySystemComponent* InWarriorASCToGive, int32 ApplyLevel)
{
	if (InAbilitiesToGive.IsEmpty()) return;
	for (const TSubclassOf<UWaveAbilityBase>& Ability : InAbilitiesToGive)
	{
		if (!Ability)continue;
		FGameplayAbilitySpec AbilitySpec(Ability);
		AbilitySpec.SourceObject = InWarriorASCToGive->GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		InWarriorASCToGive->GiveAbility(AbilitySpec);
	}
}

void UDataAsset_StartUpData::GrantedGameplayAbilities(UWaveAbilitySystemComponent* ASC)
{
	check(ASC);
	GrantAbilities(ActivateOnGivenAbilities, ASC, 1);
	GrantAbilities(ReactiveAbilities, ASC, 1);
}
