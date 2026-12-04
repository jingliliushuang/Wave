#include "Character/WaveHeroCharacter.h"

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"

#include "DataAsset/DataAsset_InputConfig.h"
#include "Input/WaveInputComponent.h"
#include "WaveGameplayTags.h"

#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

#include "AbilitySystem/WaveAbilitySystemComponent.h"
#include "DataAsset/DataAsset_HeroStartUpData.h"

AWaveHeroCharacter::AWaveHeroCharacter()
{
    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;
    bUseControllerRotationYaw = false;

    CameraBoon = CreateDefaultSubobject<USpringArmComponent>(
        TEXT("CameraBoon"));

    CameraBoon->SetupAttachment(GetRootComponent());
    CameraBoon->TargetArmLength = 200.f;
    CameraBoon->SocketOffset = FVector(0.f, 55.f, 65.f);
    CameraBoon->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(
        TEXT("FollowCamera"));

    FollowCamera->SetupAttachment(CameraBoon);
    FollowCamera->bUsePawnControlRotation = false;
}


void AWaveHeroCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    check(PlayerInputComponent);
    check(InputConfig);

    // 获取 PlayerController
    APlayerController* PC = GetController<APlayerController>();
    check(PC);

    //获取 LocalPlayer
    ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
    check(LocalPlayer);

    // 获取 EnhancedInput Subsystem
    UEnhancedInputLocalPlayerSubsystem* Subsystem =
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
            LocalPlayer);

    check(Subsystem);

    // 添加输入映射
    check(InputConfig->DefaultInputMappingContext);

    Subsystem->AddMappingContext(
        InputConfig->DefaultInputMappingContext, 0);

    // 获取自定义输入组件
    UWaveInputComponent* WaveInputComponent =
        Cast<UWaveInputComponent>(PlayerInputComponent);

    check(WaveInputComponent);

    // 绑定输入
    WaveInputComponent->BindNativeInputAction(
        InputConfig,
        WaveGameplayTags::InputTag_Move,
        ETriggerEvent::Triggered,
        this,
        &ThisClass::Input_Move);

    WaveInputComponent->BindNativeInputAction(
        InputConfig,
        WaveGameplayTags::InputTag_Look,
        ETriggerEvent::Triggered,
        this,
        &ThisClass::Input_Look);

    // 绑定技能输入
    WaveInputComponent->BindAbilityInputAction(
        InputConfig,
        this,
        &ThisClass::Input_AbilityPressed,
        &ThisClass::Input_AbilityReleased);
}

void AWaveHeroCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);

    UWaveAbilitySystemComponent* ASC =
        Cast<UWaveAbilitySystemComponent>(GetAbilitySystemComponent());

    check(ASC);

    if (!CharacterStartupData.IsNull())
    {
        if (UDataAsset_StartUpData* BaseData =
            CharacterStartupData.LoadSynchronous())
        {
            if (UDataAsset_HeroStartUpData* HeroData =
                Cast<UDataAsset_HeroStartUpData>(BaseData))
            {
                HeroData->GrantedGameplayAbilities(ASC);
            }
        }
    }
}


void AWaveHeroCharacter::Input_Move(
    const FInputActionValue& InputActionValue)
{
    AController* MyController = GetController();

    if (!MyController)
    {
        return;
    }

    const FVector2D MovementVector =
        InputActionValue.Get<FVector2D>();

    const FRotator MovementRotation(
        0.f,
        MyController->GetControlRotation().Yaw,
        0.f
    );

    const FVector ForwardDirection =
        MovementRotation.RotateVector(FVector::ForwardVector);

    const FVector RightDirection =
        MovementRotation.RotateVector(FVector::RightVector);

    if (MovementVector.Y != 0.f)
    {
        AddMovementInput(ForwardDirection, MovementVector.Y);
    }

    if (MovementVector.X != 0.f)
    {
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void AWaveHeroCharacter::Input_Look(
    const FInputActionValue& InputActionValue)
{
    const FVector2D Value = InputActionValue.Get<FVector2D>();

    if (Value.X != 0.f)
    {
        AddControllerYawInput(Value.X);
    }

    if (Value.Y != 0.f)
    {
        AddControllerPitchInput(Value.Y);
    }
}


void AWaveHeroCharacter::Input_AbilityPressed(FGameplayTag InputTag)
{
    if (WaveAbilitySystemComponent)
    {
        WaveAbilitySystemComponent->OnAbilityPressed(InputTag);
    }
}


void AWaveHeroCharacter::Input_AbilityReleased(FGameplayTag InputTag)
{
    if (WaveAbilitySystemComponent)
    {
        WaveAbilitySystemComponent->OnAbilityReleased(InputTag);
    }
}