// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WaveBaseCharacter.h"
#include "AbilitySystem/WaveAbilitySystemComponent.h"
#include "AbilitySystem/WaveAttributeSet.h"
// Sets default values
AWaveBaseCharacter::AWaveBaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	WaveAbilitySystemComponent = CreateDefaultSubobject<UWaveAbilitySystemComponent>(TEXT("WaveAbilitySystemComponent"));
	WaveAttributeSet = CreateDefaultSubobject<UWaveAttributeSet>(TEXT("WaveAttributeSet"));

}

UAbilitySystemComponent* AWaveBaseCharacter::GetAbilitySystemComponent() const
{
	return WaveAbilitySystemComponent;
}

// Called when the game starts or when spawned
void AWaveBaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWaveBaseCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (WaveAbilitySystemComponent)
	{
		WaveAbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
}

