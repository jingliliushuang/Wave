// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "DataAsset/DataAsset_InputConfig.h"
#include "WaveInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class WAVE_API UWaveInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
	
public:
	template<class UserObject,typename CallBackFunc>
	void BindNativeInputAction(const UDataAsset_InputConfig* InputConfig,
		const FGameplayTag& InputTag,
		ETriggerEvent TriggerEvent,
		UserObject* ContextObject,
		CallBackFunc Func
	);

	template<class UserObject, typename PressedFuncType, typename ReleasedFuncType>
	void BindAbilityInputAction(
		const UDataAsset_InputConfig* InputConfig,
		UserObject* ContextObject,
		PressedFuncType InputPressedFunc,
		ReleasedFuncType InputReleasedFunc
	);
};

template<class UserObject, typename CallBackFunc>
inline void UWaveInputComponent::BindNativeInputAction(const UDataAsset_InputConfig* InputConfig, const FGameplayTag& InputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallBackFunc Func)
{
	check(InputConfig);
	UInputAction* InputAction = InputConfig->FindNativeInputActionByTag(InputTag);
	if (InputAction)
	{
		BindAction(InputAction, TriggerEvent, ContextObject, Func);
	}
}

template<class UserObject, typename PressedFuncType, typename ReleasedFuncType>
inline void UWaveInputComponent::BindAbilityInputAction(
    const UDataAsset_InputConfig* InputConfig,
    UserObject* ContextObject,
    PressedFuncType InputPressedFunc,
    ReleasedFuncType InputReleasedFunc)
{
    check(InputConfig);

    for (const FWaveInputActionConfig& AbilityInputActionConfig
        : InputConfig->AbilityInputActions)
    {
        if (!AbilityInputActionConfig.IsValid())
        {
            continue;
        }

        BindAction(
            AbilityInputActionConfig.InputAction,
            ETriggerEvent::Started,
            ContextObject,
            InputPressedFunc,
            AbilityInputActionConfig.InputTag
        );

        BindAction(
            AbilityInputActionConfig.InputAction,
            ETriggerEvent::Completed,
            ContextObject,
            InputReleasedFunc,
            AbilityInputActionConfig.InputTag
        );
    }
}
