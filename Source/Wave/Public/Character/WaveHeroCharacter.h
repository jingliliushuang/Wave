#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Character/WaveBaseCharacter.h"
#include "WaveHeroCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UDataAsset_InputConfig;
class UWaveAbilitySystemComponent;
struct FInputActionValue;

UCLASS()
class WAVE_API AWaveHeroCharacter : public AWaveBaseCharacter
{
    GENERATED_BODY()

public:
    AWaveHeroCharacter();

    virtual void SetupPlayerInputComponent(
        UInputComponent* PlayerInputComponent) override;

protected:

    virtual void PossessedBy(AController* NewController) override;

    // Camera
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Camera",
        meta = (AllowPrivateAccess = "true"))
    TObjectPtr<USpringArmComponent> CameraBoon;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Camera",
        meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UCameraComponent> FollowCamera;

    // Input Config
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,
        Category = "Input",
        meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UDataAsset_InputConfig> InputConfig;


    // Input Functions
    void Input_Move(const FInputActionValue& InputActionValue);

    void Input_Look(const FInputActionValue& InputActionValue);

    void Input_AbilityPressed(FGameplayTag InputTag);

    void Input_AbilityReleased(FGameplayTag InputTag);
};