// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "WaveAbilityBase.generated.h"

/**
 * 
 */
class UWaveAbilitySystemComponent;
UENUM(BlueprintType)
enum class EWaveAbilityActivationPolicy : uint8
{
	OnInputTriggered,
	WhileInputActive,
	OnGiven

};
UCLASS()
class WAVE_API UWaveAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()
	
protected:

	//~ Begin UGameplayAbility Interface.
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~ End UGameplayAbility Interface


	UPROPERTY(EditDefaultsOnly)
	EWaveAbilityActivationPolicy AbilityActivationPolicy = EWaveAbilityActivationPolicy::OnInputTriggered;
	
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	UWaveAbilitySystemComponent* GetOwnerASCFromActerInfo();

};
