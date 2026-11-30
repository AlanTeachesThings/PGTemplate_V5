// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthSystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnUpdateHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);

UCLASS(Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PGTEMPLATE_V5_API UHealthSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UHealthSystem();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:

	//Max and Current Health values
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MaxHealth;
	UPROPERTY(BlueprintReadOnly)
	float CurrentHealth;

	//Dispatchers for health and death
	UPROPERTY(BlueprintAssignable, Category="Health System")
	FOnUpdateHealth OnUpdateHealth;
	UPROPERTY(BlueprintAssignable, Category = "Health System")
	FOnDeath OnDeath;


	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Take damage - remove damage from health, call overrideable function, check for death, call overridable death function
	UFUNCTION(BlueprintCallable, Category="Damage")
	virtual void TakeDamage(float Damage);

	// Heal
	UFUNCTION(BlueprintCallable, Category = "Damage")
	virtual void Heal(float HealAmount);

	UFUNCTION(BlueprintCallable, Category = "Health System")
	virtual void ResetHealth();


	// Update Health: to be overridden in BPs
	UFUNCTION(BlueprintImplementableEvent, Category = "Damage")
	void UpdateHealth();

	// Handle death: to be overridden in BPs
	UFUNCTION(BlueprintImplementableEvent, Category = "Damage")
	void HandleDeath();


};
