// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/WaveHeroComponent.h"
#include "Character/WaveHeroCharacter.h"
#include "DataAsset/DataAsset_InputConfig.h"
#include "Input/WaveInputComponent.h"
#include "WaveGameplayTags.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "AbilitySystem/WaveAbilitySystemComponent.h"
// Sets default values for this component's properties
UWaveHeroComponent::UWaveHeroComponent(
	const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = false;
}


void UWaveHeroComponent::BeginPlay()
{
	Super::BeginPlay();
	OwningCharacter = Cast<AWaveHeroCharacter>(GetOwner());

	if (OwningCharacter)
	{
		AbilitySystemComponent =
			Cast<UWaveAbilitySystemComponent>(
				OwningCharacter->GetAbilitySystemComponent()
			);
	}

	check(AbilitySystemComponent);
}

void UWaveHeroComponent::InitializePlayerInput(UInputComponent* PlayerInputComponent)
{
	check(PlayerInputComponent);
	const APlayerController* PC = GetController<APlayerController>();
	check(PC);

	ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
	check(LocalPlayer);

	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	check(Subsystem);
	Subsystem->AddMappingContext(InputConfig->DefaultInputMappingContext, 0);

	UWaveInputComponent* WaveInputComponent = Cast<UWaveInputComponent>(PlayerInputComponent);
	if (WaveInputComponent)
	{
		WaveInputComponent->BindNativeInputAction(InputConfig, WaveGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
		WaveInputComponent->BindNativeInputAction(InputConfig, WaveGameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);
		WaveInputComponent->BindAbilityInputAction(InputConfig, this, &ThisClass::Input_AbilityPressed, &ThisClass::Input_AbilityReleased);
	}
}

void UWaveHeroComponent::Input_Move(const FInputActionValue& InputActionValue)
{

	AController* Controller = OwningCharacter ? OwningCharacter->GetController() : nullptr;

	if(Controller)
	{
		const FVector2D MovementVector = InputActionValue.Get<FVector2D>();

		const FRotator MovementRotation(
			0.f,
			Controller->GetControlRotation().Yaw,
			0.f
		);

		const FVector ForwardDirection =
			MovementRotation.RotateVector(FVector::ForwardVector);

		const FVector RightDirection =
			MovementRotation.RotateVector(FVector::RightVector);
		if (MovementVector.Y != 0.f)
		{
			OwningCharacter->AddMovementInput(ForwardDirection, MovementVector.Y);
		}

		if (MovementVector.X != 0.f)
		{
			OwningCharacter->AddMovementInput(RightDirection, MovementVector.X);
		}
	}
}

void UWaveHeroComponent::Input_Look(const FInputActionValue& InputActionValue)
{
	

	if (!OwningCharacter)
	{
		return;
	}

	const FVector2D Value = InputActionValue.Get<FVector2D>();

	if (Value.X != 0.0f)
	{
		OwningCharacter->AddControllerYawInput(Value.X);
	}

	if (Value.Y != 0.0f)
	{
		OwningCharacter->AddControllerPitchInput(Value.Y);
	}
}

void UWaveHeroComponent::Input_AbilityPressed(FGameplayTag InputTag)
{
	AbilitySystemComponent->OnAbilityPressed(InputTag);
}

void UWaveHeroComponent::Input_AbilityReleased(FGameplayTag InputTag)
{
	AbilitySystemComponent->OnAbilityReleased(InputTag);
}


