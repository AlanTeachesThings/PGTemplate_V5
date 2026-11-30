// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthSystem.h"

// Sets default values for this component's properties
UHealthSystem::UHealthSystem()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthSystem::BeginPlay()
{
	Super::BeginPlay();
	ResetHealth();
	// ...
	
}


// Called every frame
void UHealthSystem::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthSystem::ResetHealth()
{
	CurrentHealth = MaxHealth;
	UpdateHealth();
	OnUpdateHealth.Broadcast();
}

void UHealthSystem::TakeDamage(float Damage)
{
	if (CurrentHealth > 0)
	{
		CurrentHealth -= Damage;
		if (CurrentHealth <= 0)
		{
			CurrentHealth = 0;
			HandleDeath();
			OnDeath.Broadcast();
		}
	}
	UpdateHealth();
	OnUpdateHealth.Broadcast();
}

void UHealthSystem::Heal(float HealAmount)
{
	CurrentHealth = FMath::Clamp(CurrentHealth+HealAmount, 0, MaxHealth);
	UpdateHealth();
	OnUpdateHealth.Broadcast();
}



