// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "WaveBaseCharacter.generated.h"

class UWaveAttributeSet;
class UWaveAbilitySystemComponent;
class UDataAsset_StartUpData;
UCLASS()
class WAVE_API AWaveBaseCharacter : public ACharacter ,public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWaveBaseCharacter();

	//interface  IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//interface  IAbilitySystemInterface
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UWaveAbilitySystemComponent* WaveAbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UWaveAttributeSet* WaveAttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,
		Category = "CharacterData")
	TSoftObjectPtr<UDataAsset_StartUpData> CharacterStartupData;

public:

	FORCEINLINE UWaveAbilitySystemComponent* GetWaveAbilitySystemComponent() const{ return WaveAbilitySystemComponent; }
	
	FORCEINLINE UWaveAttributeSet* GetWaveAttributeSet() const {
		return WaveAttributeSet;
	}
};
