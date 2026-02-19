// Fill out your copyright notice in the Description page of Project Settings.
#include "DemoActor.h"
#include "Engine/Engine.h"

// Sets default values
ADemoActor::ADemoActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Health = 100.0f;

	BulletAmount = 30;
}

// Called when the game starts or when spawned
void ADemoActor::SetHealth(float NewHealth)
{
	Health = NewHealth;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Health set to %f"), Health));
	}
	
}

int32 ADemoActor::GetCurrentBulletAmount() const
{
	return BulletAmount;
}

