// Fill out your copyright notice in the Description page of Project Settings.


#include "HitBox.h"
#include "HealthSystem.h"

// In CustomBoxComponent.cpp
void UHitBox::BeginPlay()
{
    Super::BeginPlay();

    OnComponentBeginOverlap.AddDynamic(this, &UHitBox::HandleBeginOverlap);
    OnComponentHit.AddDynamic(this, &UHitBox::HandleComponentHit);
}

void UHitBox::HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!OtherActor || OtherActor == GetOwner())
    {
        return;
    }

    // HealthComp is declared and scoped right here
    if (UHealthSystem* HealthComp = OtherActor->GetComponentByClass<UHealthSystem>())
    {
        if (!HitActors.Contains(OtherActor))
        {
            HealthComp->TakeDamage(Damage);
            HitActors.Add(OtherActor);
            StartHitCooldown(OtherActor, 1);
        }
    }

}

void UHitBox::HandleComponentHit(
    UPrimitiveComponent* HitComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    FVector NormalImpulse,
    const FHitResult& Hit)
{
    if (OtherActor && OtherActor != GetOwner())
    {
        // Blocking hit action
    }
}

// Start Hit Cooldown: Create a timer and a weak pointer to the Actor, then delay for CoolDownSeconds before removing that Weak Pointer from the Array
void UHitBox::StartHitCooldown(AActor* Actor, float CooldownSeconds)
{
    if (!Actor)
    {
        return;
    }

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    TWeakObjectPtr<AActor> WeakActor(Actor);
    FTimerHandle& Handle = ActorCooldownTimers.FindOrAdd(WeakActor);

    FTimerDelegate TimerDelegate;
    TimerDelegate.BindUObject(this, &UHitBox::ClearActorFromHitList, Actor);

    World->GetTimerManager().SetTimer(Handle, TimerDelegate, CooldownSeconds, false);
}

// Clear Actor From HitList
void UHitBox::ClearActorFromHitList(AActor* Actor)
{
    if (Actor)
    {
        HitActors.Remove(Actor);
        ActorCooldownTimers.Remove(Actor);
    }
}

