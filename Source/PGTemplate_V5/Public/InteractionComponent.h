// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "InteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractStart, AActor*, InteractingActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInteractEnd);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHighlight);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeHighlight);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnUnlock);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLock);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReceiveInteract, AActor*, InteractingActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReceiveJump, AActor*, InteractingActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnReceiveMoveInput, AActor*, InteractingActor, FVector2D, MoveInput);

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType, ClassGroup = (Interaction), meta = (BlueprintSpawnableComponent))
class PGTEMPLATE_V5_API UInteractionComponent : public USphereComponent
{
	GENERATED_BODY()
	
public:
	// Sets default values for this component's properties
	UInteractionComponent();

	//Bool property to determine whether this interaction is locked or not
	//Interactable will ALWAYS be available but this can be used to branch response in BPs
	UPROPERTY(BlueprintReadOnly)
	bool isUnlocked = true;

	//Current interacting actor
	UPROPERTY(BlueprintReadOnly)
	AActor* currentInteractingActor;

	//Dispatchers for Interaction and Lock events
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractStart OnInteractStart;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractEnd OnInteractEnd;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnHighlight OnHighlight;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnDeHighlight OnDeHighlight;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnUnlock OnUnlock;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnLock OnLock;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnReceiveInteract OnReceiveInteract;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnReceiveJump OnReceiveJump;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnReceiveMoveInput OnReceiveMoveInput;

	//Blueprint callable functions that call delegates
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	virtual void StartInteraction(AActor* InteractingActor);
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	virtual void EndInteraction();
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	virtual void Lock();
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	virtual void Unlock();
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	virtual void Highlight();
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	virtual void DeHighlight();
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	virtual void ReceiveMoveInput(AActor* InteractingActor, FVector2D MoveInput);
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	virtual void ReceiveInteract(AActor* InteractingActor);
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	virtual void ReceiveJump(AActor* InteractingActor);


protected:
	virtual void BeginPlay() override;
};
