#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "Engine/EngineTypes.h"
#include "Engine/HitResult.h"
#include "InteractionComp.generated.h"

class UShapeComponent;
class USphereComponent;
class UBoxComponent;
class UPrimitiveComponent;
class AActor;

UENUM(BlueprintType)
enum class ECustomCollisionShape : uint8
{
	Sphere UMETA(DisplayName = "Sphere"),
	Box    UMETA(DisplayName = "Box")
};

//Delegates for custom Overlap and Hit, fed by the custom shape's delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE_SixParams(
	FOnInteractionCompBeginOverlap,
	UInteractionComp*, InteractionComponent,
	AActor*, OtherActor,
	UPrimitiveComponent*, OtherComp,
	int32, OtherBodyIndex,
	bool, bFromSweep,
	const FHitResult&, SweepResult
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(
	FOnInteractionCompEndOverlap,
	UInteractionComp*, InteractionComponent,
	AActor*, OtherActor,
	UPrimitiveComponent*, OtherComp,
	int32, OtherBodyIndex
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(
	FOnInteractionCompHit,
	UInteractionComp*, InteractionComponent,
	AActor*, OtherActor,
	UPrimitiveComponent*, OtherComp,
	FVector, NormalImpulse,
	const FHitResult&, Hit
);

//Delegates for interactivity calls
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractStart, AActor*, InteractingActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInteractEnd);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHighlight);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeHighlight);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnUnlock);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLock);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReceiveInteract, AActor*, InteractingActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReceiveJump, AActor*, InteractingActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnReceiveMoveInput, AActor*, InteractingActor, FVector2D, MoveInput);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PGTEMPLATE_V5_API UInteractionComp : public USceneComponent
{
	GENERATED_BODY()

public:

	//Editor properties allowing us to define the shape
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	ECustomCollisionShape CollisionShape = ECustomCollisionShape::Sphere;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision", meta = (ClampMin = "0.1", EditCondition = "CollisionShape == ECustomCollisionShape::Sphere", EditConditionHides))
	float SphereRadius = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision", meta = (EditCondition = "CollisionShape == ECustomCollisionShape::Box", EditConditionHides))
	FVector BoxExtent = FVector(50.0f, 50.0f, 50.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	FName CollisionProfileName = UCollisionProfile::BlockAllDynamic_ProfileName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	bool bGenerateOverlapEvents = true;

	//Rebuild & Get Active for accessing shape component in BPs
	UFUNCTION(BlueprintCallable, Category = "Collision")
	void RebuildCollisionShape();

	UFUNCTION(BlueprintPure, Category = "Collision")
	UShapeComponent* GetActiveShapeComponent() const { return ActiveShapeComponent; }

	// Custom Overlap and Hit delegates that mirror/feed the custom shape component's delegates
	UPROPERTY(BlueprintAssignable, Category = "Collision|Events")
	FOnInteractionCompBeginOverlap OnInteractBeginOverlap;
	// Custom Overlap and Hit delegates that mirror/feed the custom shape component's delegates
	UPROPERTY(BlueprintAssignable, Category = "Collision|Events")
	FOnInteractionCompEndOverlap OnInteractEndOverlap;

	UPROPERTY(BlueprintAssignable, Category = "Collision|Events")
	FOnInteractionCompHit OnInteractHit;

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

	//Override OnRegister and PostEditChangeProperty so the shape can be rebuilt in the editor
	protected:
		virtual void OnRegister() override;

	#if WITH_EDITOR
		virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
	#endif

private:
	UPROPERTY(Transient) //Mark property of shape component as Transient to keep it from being saved
	TObjectPtr<UShapeComponent> ActiveShapeComponent = nullptr; //Make sure it's saved in a pointer which begins as null

	//Functions for setting up the custom collision shape
	void ApplyShapeSettings();
	void BindShapeEvents(UShapeComponent* ShapeComp);
	void UnbindShapeEvents(UShapeComponent* ShapeComp);

	//Functions for passing the Overlap and Hit Delegates from the custom collision shape
	UFUNCTION()
	void HandleShapeBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);
	UFUNCTION()
	void HandleShapeEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

	UFUNCTION()
	void HandleShapeHit(
		UPrimitiveComponent* HitComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		FVector NormalImpulse,
		const FHitResult& Hit
	);
};
