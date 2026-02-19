#include "MyCharacter.h"
#include "Engine/Engine.h"
#include "DrawDebugHelpers.h"
#include "Target.h"
#include "Kismet/GameplayStatics.h"
#include "InputActionValue.h"      
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Controller.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/LocalPlayer.h"

AMyCharacter::AMyCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    GetCharacterMovement()->MaxWalkSpeed = 600.0f;
    GetCharacterMovement()->JumpZVelocity = 600.0f;
    GetCharacterMovement()->AirControl = 0.35f;
}

void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    APlayerController* PlayerController = Cast<APlayerController>(GetController());
    if (!PlayerController) return;

    UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
    if (!Subsystem) return;

    Subsystem->ClearAllMappings();
    if (DefaultMappingContext)
    {
        Subsystem->AddMappingContext(DefaultMappingContext, 0);
    }

    UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!EnhancedInputComponent) return;

    // Привязка одномерных действий
    if (MoveForwardAction)
    {
        EnhancedInputComponent->BindAction(MoveForwardAction, ETriggerEvent::Triggered, this, &AMyCharacter::MoveForward);
    }
    if (MoveRightAction)
    {
        EnhancedInputComponent->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &AMyCharacter::MoveRight);
    }
    if (LookAction)
    {
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyCharacter::Look);
    }
    if (JumpAction)
    {
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
    }
    if (FireAction)
    {
        EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AMyCharacter::Fire);
    }
}

void AMyCharacter::MoveForward(const FInputActionValue& Value)
{
    float ForwardValue = Value.Get<float>();  // для одномерного действия

    if (Controller != nullptr)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        AddMovementInput(ForwardDirection, ForwardValue);
    }
}

void AMyCharacter::MoveRight(const FInputActionValue& Value)
{
    float RightValue = Value.Get<float>();  // для одномерного действия

    if (Controller != nullptr)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
        AddMovementInput(RightDirection, RightValue);
    }
}

void AMyCharacter::Look(const FInputActionValue& Value)
{
    FVector2D LookAxisVector = Value.Get<FVector2D>();  // для двумерного действия (мышь)
    if (Controller != nullptr)
    {
        AddControllerYawInput(LookAxisVector.X);
        AddControllerPitchInput(LookAxisVector.Y);
    }
}
void AMyCharacter::Fire(const FInputActionValue& Value)
{
    if (!Controller) return;

    // Получаем точку обзора камеры
    FVector CameraLocation;
    FRotator CameraRotation;
    Controller->GetPlayerViewPoint(CameraLocation, CameraRotation);

    FVector Start = CameraLocation;
    FVector End = Start + CameraRotation.Vector() * 10000.0f; // дальность 10000

    // Настройки трассировки
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this); // не попасть в себя
    QueryParams.bTraceComplex = true;

    FHitResult Hit;
    bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QueryParams);

    // Отладочная линия (будет видна в редакторе)
    DrawDebugLine(GetWorld(), Start, End, bHit ? FColor::Red : FColor::Green, false, 2.0f, 0, 1.0f);

    if (bHit)
    {
        if (ATarget* Target = Cast<ATarget>(Hit.GetActor()))
        {
            Target->HitTarget();
        }
        else
        {
            // Логика для физических объектов
            if (UPrimitiveComponent* HitComp = Hit.GetComponent())
            {
                if (HitComp->IsSimulatingPhysics())
                {
                    FVector Impulse = CameraRotation.Vector() * 50000.0f;
                    HitComp->AddImpulseAtLocation(Impulse, Hit.Location);
                }
            }
        }
    }
}