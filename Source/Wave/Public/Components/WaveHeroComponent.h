// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnComponent.h"
#include "GameplayTagContainer.h"
#include "WaveHeroComponent.generated.h"

class AWaveHeroCharacter;
class UDataAsset_InputConfig;
struct FInputActionValue;
class UWaveAbilitySystemComponent;
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent, AllowPrivateAccess = "true") )
class WAVE_API UWaveHeroComponent : public UPawnComponent
{
	GENERATED_BODY()
private:
	UPROPERTY(Transient)
	AWaveHeroCharacter* OwningCharacter;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,
		Category = "Input",
		meta = (AllowPrivateAccess = "true", DisplayName = "Input Config"))
	UDataAsset_InputConfig* InputConfig;

	UPROPERTY(Transient)
	TObjectPtr<UWaveAbilitySystemComponent> AbilitySystemComponent;
public:	
	// Sets default values for this component's properties
	UWaveHeroComponent(const FObjectInitializer& ObjectInitializer);

	virtual void InitializePlayerInput(UInputComponent* PlayerInputComponent);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	

	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);

	void Input_AbilityPressed( FGameplayTag InputTag);
	void Input_AbilityReleased(FGameplayTag InputTag);
};
