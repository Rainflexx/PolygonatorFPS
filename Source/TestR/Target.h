#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Target.generated.h"

UCLASS()
class TESTR_API ATarget : public AActor
{
    GENERATED_BODY()

public:
    ATarget();

protected:
    // Компонент статического меша
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Target")
    class UStaticMeshComponent* MeshComponent;

    // Материал по умолчанию (можно назначить в блюпринте)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Target")
    class UMaterialInterface* DefaultMaterial;

    // Красный материал при попадании
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Target")
    class UMaterialInterface* HitMaterial;

    // Таймер для уничтожения
    FTimerHandle DestroyTimerHandle;

    // Функция, вызываемая по таймеру для уничтожения
    void DestroyTarget();

public:
    // Функция, вызываемая при попадании в мишень
    UFUNCTION(BlueprintCallable, Category = "Target")
    void HitTarget();
};