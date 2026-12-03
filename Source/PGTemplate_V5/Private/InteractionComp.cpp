#include "InteractionComp.h"
#include "Components/PrimitiveComponent.h"
#include "Components/ShapeComponent.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"

//Building a custom shape component on this component to allow switching of shape
void UInteractionComp::RebuildCollisionShape()
{
	if (ActiveShapeComponent)
	{
		UnbindShapeEvents(ActiveShapeComponent);
		ActiveShapeComponent->DestroyComponent();
		ActiveShapeComponent = nullptr;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	UShapeComponent* NewShape = nullptr;

	if (CollisionShape == ECustomCollisionShape::Sphere)
	{
		NewShape = NewObject<USphereComponent>(this, TEXT("GeneratedSphereCollision"));
	}
	else
	{
		NewShape = NewObject<UBoxComponent>(this, TEXT("GeneratedBoxCollision"));
	}

	if (!NewShape)
	{
		return;
	}

	NewShape->SetNetAddressable();
	NewShape->SetupAttachment(this);
	NewShape->RegisterComponent();

	ActiveShapeComponent = NewShape;
	BindShapeEvents(ActiveShapeComponent);
	ApplyShapeSettings();
}

void UInteractionComp::ApplyShapeSettings()
{
	if (!ActiveShapeComponent)
	{
		return;
	}

	if (USphereComponent* SphereComp = Cast<USphereComponent>(ActiveShapeComponent))
	{
		SphereComp->SetSphereRadius(SphereRadius, /*bUpdateOverlaps=*/ false);
	}
	else if (UBoxComponent* BoxComp = Cast<UBoxComponent>(ActiveShapeComponent))
	{
		BoxComp->SetBoxExtent(BoxExtent, /*bUpdateOverlaps=*/ false);
	}

	ActiveShapeComponent->SetCollisionProfileName(CollisionProfileName);
	ActiveShapeComponent->SetGenerateOverlapEvents(bGenerateOverlapEvents);
	ActiveShapeComponent->UpdateOverlaps();
	ActiveShapeComponent->SetHiddenInGame(this->bHiddenInGame);
}

//In-editor functions to apply the rebuilt shape in the editor
void UInteractionComp::OnRegister()
{
	Super::OnRegister();
	RebuildCollisionShape();
}

#if WITH_EDITOR
void UInteractionComp::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	const FName PropertyName = PropertyChangedEvent.GetPropertyName();

	if (PropertyName == GET_MEMBER_NAME_CHECKED(UInteractionComp, CollisionShape))
	{
		RebuildCollisionShape();
	}
	else if (
		PropertyName == GET_MEMBER_NAME_CHECKED(UInteractionComp, SphereRadius) ||
		PropertyName == GET_MEMBER_NAME_CHECKED(UInteractionComp, BoxExtent) ||
		PropertyName == GET_MEMBER_NAME_CHECKED(UInteractionComp, CollisionProfileName) ||
		PropertyName == GET_MEMBER_NAME_CHECKED(UInteractionComp, bGenerateOverlapEvents))
	{
		ApplyShapeSettings();
	}
}
#endif

//Binding events from the custom shape we registered so we can use them at the actor level
void UInteractionComp::BindShapeEvents(UShapeComponent* ShapeComp)
{
	if (!ShapeComp || !IsValid(this) || IsTemplate()) //Added checks on validity to try and prevent errors thrown in editor when switching shape
	{
		return;
	}

	ShapeComp->OnComponentBeginOverlap.AddDynamic(this, &UInteractionComp::HandleShapeBeginOverlap);
	ShapeComp->OnComponentEndOverlap.AddDynamic(this, &UInteractionComp::HandleShapeEndOverlap);
	ShapeComp->OnComponentHit.AddDynamic(this, &UInteractionComp::HandleShapeHit);
}

void UInteractionComp::UnbindShapeEvents(UShapeComponent* ShapeComp)
{
	if (!ShapeComp)
	{
		return;
	}

	ShapeComp->OnComponentBeginOverlap.RemoveDynamic(this, &UInteractionComp::HandleShapeBeginOverlap);
	ShapeComp->OnComponentEndOverlap.RemoveDynamic(this, &UInteractionComp::HandleShapeEndOverlap);
	ShapeComp->OnComponentHit.RemoveDynamic(this, &UInteractionComp::HandleShapeHit);
}

//Handlers for aforementioned custom events
void UInteractionComp::HandleShapeBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	OnInteractBeginOverlap.Broadcast(this, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
}

void UInteractionComp::HandleShapeEndOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	OnInteractEndOverlap.Broadcast(this, OtherActor, OtherComp, OtherBodyIndex);
}

void UInteractionComp::HandleShapeHit(
	UPrimitiveComponent* HitComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	FVector NormalImpulse,
	const FHitResult& Hit)
{
	OnInteractHit.Broadcast(this, OtherActor, OtherComp, NormalImpulse, Hit);
}

//Starting and ending interaction - track the current Interacting Actor in case we need to override/hijack something
void UInteractionComp::StartInteraction(AActor* InteractingActor)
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

void UInteractionComp::EndInteraction()
{
	currentInteractingActor = NULL;
	OnInteractEnd.Broadcast();
}

//Lock & Unlock functions - update bool and broadcast delegates
void UInteractionComp::Lock()
{
	isUnlocked = false;
	OnLock.Broadcast();
}

void UInteractionComp::Unlock()
{
	isUnlocked = true;
	OnUnlock.Broadcast();
}

//Highlighting and Dehighlighting ... in BP so it makes visual control of the marker easier (but could be handled here ... if I had the time/patience)
void UInteractionComp::Highlight()
{
	OnHighlight.Broadcast();
}

void UInteractionComp::DeHighlight()
{
	OnDeHighlight.Broadcast();
}

//Receiving inputs: passed to delegates so you can use the editor interface to make custom functionality on the Actor event graph!
void UInteractionComp::ReceiveMoveInput(AActor* InteractingActor, FVector2D MoveInput)
{
	OnReceiveMoveInput.Broadcast(InteractingActor, MoveInput);
}

void UInteractionComp::ReceiveInteract(AActor* InteractingActor)
{
	OnReceiveInteract.Broadcast(InteractingActor);
}

void UInteractionComp::ReceiveJump(AActor* InteractingActor)
{
	OnReceiveJump.Broadcast(InteractingActor);
}