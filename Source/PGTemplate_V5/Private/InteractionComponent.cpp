// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractionComponent.h"

// Sets default values for this component's properties
UInteractionComponent::UInteractionComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UInteractionComponent::BeginPlay()
{
	Super::BeginPlay();

}

void UInteractionComponent::StartInteraction(AActor* InteractingActor)
{
	if (!currentInteractingActor)
	{
		currentInteractingActor = InteractingActor;
		OnInteractStart.Broadcast(InteractingActor);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("Attempted to start an interaction but already in use!"));
	}
}

void UInteractionComponent::EndInteraction()
{
	currentInteractingActor = NULL;
	OnInteractEnd.Broadcast();
}

void UInteractionComponent::Lock()
{
	isUnlocked = false;
	OnLock.Broadcast();
}

void UInteractionComponent::Unlock()
{
	isUnlocked = true;
	OnUnlock.Broadcast();
}

void UInteractionComponent::Highlight()
{
	OnHighlight.Broadcast();
}

void UInteractionComponent::DeHighlight()
{
	OnDeHighlight.Broadcast();
}

void UInteractionComponent::ReceiveMoveInput(AActor* InteractingActor, FVector2D MoveInput)
{
	OnReceiveMoveInput.Broadcast(InteractingActor, MoveInput);
}

void UInteractionComponent::ReceiveInteract(AActor* InteractingActor)
{
	OnReceiveInteract.Broadcast(InteractingActor);
}

void UInteractionComponent::ReceiveJump(AActor* InteractingActor)
{
	OnReceiveJump.Broadcast(InteractingActor);
}