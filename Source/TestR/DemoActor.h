// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DemoActor.generated.h"

UCLASS()
class TESTR_API ADemoActor : public AActor
{
	GENERATED_BODY()
	
public:	
	ADemoActor();

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Demo")
	float Health;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Demo")
	int32 BulletAmount;

	UFUNCTION(BlueprintCallable, Category = "Demo")
	void SetHealth(float NewHealth);

	UFUNCTION(BlueprintPure, Category = "Demo")
	int32 GetCurrentBulletAmount() const;

};
