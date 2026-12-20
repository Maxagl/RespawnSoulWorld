// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/HeroCombatComponent.h"
#include "Items/Weapons/RswHeroWeapon.h"
#include "Animinstances/Hero/RswHeroLinkedAnimLayer.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "RswGameplayTags.h"

ARswHeroWeapon* UHeroCombatComponent::GetHeroCarriedWeaponByTag(FGameplayTag InWeaponTag) const
{
    return Cast<ARswHeroWeapon>(GetCharacterCarriedWeaponByTag(InWeaponTag));
}

ARswHeroWeapon* UHeroCombatComponent::GetHeroCurrentEquippedWeapon() const
{
    return Cast<ARswHeroWeapon>(GetCharacterCurrentEquippedWeapon());
}


float UHeroCombatComponent::GetHeroCurrentEquippedWeaponDamageAtLevel(float InLevel) const
{
    return GetHeroCurrentEquippedWeapon()->HeroWeaponData.WeaponBaseDamage.GetValueAtLevel(InLevel);
}

void UHeroCombatComponent::OnHitTargetActor(AActor* HitActor)
{
    if (OverlappedActors.Contains(HitActor))
    {
        return;
    }

    OverlappedActors.AddUnique(HitActor);

    FGameplayEventData Data;
    Data.Instigator = GetOwningPawn();
    Data.Target = HitActor;

    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
        GetOwningPawn(),
        RswGameplayTags::Shared_Event_MeleeHit,
        Data
    );

    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
        GetOwningPawn(),
        RswGameplayTags::Player_Event_HitPause,
        FGameplayEventData()
    );
}

void UHeroCombatComponent::OnWeaponPulledFromTargetActor(AActor* InteractedActor)
{
    //UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
    //    GetOwningPawn(),
    //    RswGameplayTags::Player_Event_HitPause,
    //    FGameplayEventData()
    //);
}

void UHeroCombatComponent::OnEquippedWeaponReplicated()
{
    ACharacter* OwningCharacter = Cast<ACharacter>(GetOwner());
    if (!OwningCharacter)
    {
        return;
    }

    USkeletalMeshComponent* MeshComp = OwningCharacter->GetMesh();
    if (!MeshComp)
    {
        return;
    }

    TSubclassOf<URswHeroLinkedAnimLayer> DesiredAnimLayer = nullptr;
    if (CurrentEquippedWeaponTag.IsValid())
    {
        ARswHeroWeapon* EquippedWeapon = GetHeroCurrentEquippedWeapon();
        if (!EquippedWeapon)
        {
            // Weapon actor or ReplicatedCarriedWeapons may arrive in a later replication update.
            return;
        }

        DesiredAnimLayer = EquippedWeapon->HeroWeaponData.WeaponAnimLayerToLink;
    }

    if (CurrentLinkedWeaponAnimLayer == DesiredAnimLayer)
    {
        return;
    }

    if (CurrentLinkedWeaponAnimLayer)
    {
        MeshComp->UnlinkAnimClassLayers(CurrentLinkedWeaponAnimLayer);
        CurrentLinkedWeaponAnimLayer = nullptr;
    }

    if (DesiredAnimLayer)
    {
        MeshComp->LinkAnimClassLayers(DesiredAnimLayer);
        CurrentLinkedWeaponAnimLayer = DesiredAnimLayer;
    }
}
