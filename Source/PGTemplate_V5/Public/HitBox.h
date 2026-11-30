// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "HitBox.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PGTEMPLATE_V5_API UHitBox : public UBoxComponent
{
	GENERATED_BODY()
	
    public:
        virtual void BeginPlay() override;

        UPROPERTY(BlueprintReadWrite, EditAnywhere)
        float Damage;

    protected:
        TSet<TWeakObjectPtr<AActor>> HitActors;

        UFUNCTION()
        void HandleBeginOverlap(
            UPrimitiveComponent* OverlappedComponent,
            AActor* OtherActor,
            UPrimitiveComponent* OtherComp,
            int32 OtherBodyIndex,
            bool bFromSweep,
            const FHitResult& SweepResult);

        UFUNCTION()
        void HandleComponentHit(
            UPrimitiveComponent* HitComponent,
            AActor* OtherActor,
            UPrimitiveComponent* OtherComp,
            FVector NormalImpulse,
            const FHitResult& Hit);

        TMap<TWeakObjectPtr<AActor>, FTimerHandle> ActorCooldownTimers;

        void StartHitCooldown(AActor* Actor, float CooldownSeconds);

        UFUNCTION()
        void ClearActorFromHitList(AActor* Actor);

};
