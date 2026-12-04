// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WaveAbilityBase.h"
#include "AbilitySystem/WaveAbilitySystemComponent.h"

void UWaveAbilityBase::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility( ActorInfo,Spec);
	if (AbilityActivationPolicy == EWaveAbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo && !Spec.IsActive())
		{
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
		}
	}
}

void UWaveAbilityBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo,ActivationInfo, bReplicateEndAbility, bWasCancelled);
	if (AbilityActivationPolicy == EWaveAbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo)
		{
			ActorInfo->AbilitySystemComponent->ClearAbility(Handle);
		}
	}
}

UWaveAbilitySystemComponent* UWaveAbilityBase::GetOwnerASCFromActerInfo()
{
	return Cast< UWaveAbilitySystemComponent>(CurrentActorInfo->AbilitySystemComponent);
}
