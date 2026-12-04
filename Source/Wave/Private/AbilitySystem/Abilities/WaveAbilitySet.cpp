// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WaveAbilitySet.h"
#include "AbilitySystem/Abilities/WaveAbilityBase.h"

bool FWaveAbilitySet_GameplayAbility::IsValid()const
{
	return InputTag.IsValid() && Ability;
}
