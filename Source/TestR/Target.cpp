#include "Target.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

ATarget::ATarget()
{
    PrimaryActorTick.bCanEverTick = false;

    // Создаём статический меш и делаем его корневым компонентом
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    // Настраиваем коллизию (можно уточнить под ваш канал)
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    MeshComponent->SetCollisionResponseToAllChannels(ECR_Block);
    MeshComponent->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
}

void ATarget::HitTarget()
{
    // Меняем материал на красный, если задан HitMaterial
    if (HitMaterial && MeshComponent)
    {
        MeshComponent->SetMaterial(0, HitMaterial);
    }

    // Показываем сообщение для отладки (необязательно)
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Target Hit!"));
    }

    // Запускаем таймер на уничтожение через 2 секунды
    GetWorldTimerManager().SetTimer(DestroyTimerHandle, this, &ATarget::DestroyTarget, 2.0f, false);
}

void ATarget::DestroyTarget()
{
    // Уничтожаем актора
    Destroy();
}