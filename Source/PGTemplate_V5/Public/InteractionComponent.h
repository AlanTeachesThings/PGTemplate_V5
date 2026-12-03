// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "InteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOldInteractStart, AActor*, InteractingActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOldInteractEnd);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOldHighlight);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOldDeHighlight);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOldUnlock);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOldLock);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOldReceiveInteract, AActor*, InteractingActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOldReceiveJump, AActor*, InteractingActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnOldReceiveMoveInput, AActor*, InteractingActor, FVector2D, MoveInput);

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
	FOnOldInteractStart OnInteractStart;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnOldInteractEnd OnInteractEnd;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnOldHighlight OnHighlight;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnOldDeHighlight OnDeHighlight;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnOldUnlock OnUnlock;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnOldLock OnLock;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnOldReceiveInteract OnReceiveInteract;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnOldReceiveJump OnReceiveJump;
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnOldReceiveMoveInput OnReceiveMoveInput;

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
