// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WaveAbilitySystemComponent.h"

void UWaveAbilitySystemComponent::OnAbilityPressed(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid())return;
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag)) continue;

		TryActivateAbility(AbilitySpec.Handle);
	}
}

void UWaveAbilitySystemComponent::OnAbilityReleased(const FGameplayTag& InputTag)
{
}
