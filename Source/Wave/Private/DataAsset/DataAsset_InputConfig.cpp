// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAsset/DataAsset_InputConfig.h"

UInputAction* UDataAsset_InputConfig::FindNativeInputActionByTag(const FGameplayTag& InputTag)const
{
	for (const FWaveInputActionConfig&NativeInputAction : NativeInputActions)
	{
		if (NativeInputAction.InputTag == InputTag && NativeInputAction.InputAction)
		{
			return NativeInputAction.InputAction;
		}
	}
	return nullptr;
}
