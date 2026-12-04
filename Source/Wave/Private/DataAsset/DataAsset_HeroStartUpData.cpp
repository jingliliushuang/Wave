// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAsset/DataAsset_HeroStartUpData.h"
#include "AbilitySystem/Abilities/WaveAbilitySet.h"
#include "AbilitySystem/Abilities/WaveAbilityBase.h"
#include "AbilitySystem/WaveAbilitySystemComponent.h"
void UDataAsset_HeroStartUpData::GrantedGameplayAbilities(UWaveAbilitySystemComponent* ASC)
{
	Super::GrantedGameplayAbilities(ASC);
	for (const FWaveAbilitySet_GameplayAbility& AbilitySet : WaveAbility->HeroAbilities)
	{
		if (!AbilitySet.IsValid()) continue;

		FGameplayAbilitySpec AbilitySpec(AbilitySet.Ability);
		AbilitySpec.SourceObject = ASC->GetAvatarActor();
		AbilitySpec.Level = AbilitySet.AbilityLevel;
		AbilitySpec.DynamicAbilityTags.AddTag(AbilitySet.InputTag);
		ASC->GiveAbility(AbilitySpec);
	}
}
