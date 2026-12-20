// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/PawnCombatComponent.h"
#include "Items/Weapons/RswWeaponBase.h"
#include "Components/BoxComponent.h"

#include "RswDebugHelper.h"
#include "Net/UnrealNetwork.h"

void UPawnCombatComponent::RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, ARswWeaponBase* InWeaponToRegister, bool bRegisterAsEquippedWeapon, bool IsShield)
{
	AActor* Owner = GetOwner();

	if (!Owner->HasAuthority())
	{
		return ;
	}

    checkf(!CharacterCarriedWeaponMap.Contains(InWeaponTagToRegister), TEXT("A named named %s has already been added as carried weapon"), *InWeaponTagToRegister.ToString());
    check(InWeaponToRegister);

	CharacterCarriedWeaponMap.Emplace(InWeaponTagToRegister, InWeaponToRegister);
	ReplicatedCarriedWeapons.Add({ InWeaponTagToRegister, InWeaponToRegister });
    if (bRegisterAsEquippedWeapon)
    {
        CurrentEquippedWeaponTag = InWeaponTagToRegister;
    }

    InWeaponToRegister->OnWeaponHitTarget.BindUObject(this, &ThisClass::OnHitTargetActor);
    InWeaponToRegister->OnWeaponPulledFromTarget.BindUObject(this, &ThisClass::OnWeaponPulledFromTargetActor);
}

ARswWeaponBase* UPawnCombatComponent::GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const
{
    if (CharacterCarriedWeaponMap.Contains(InWeaponTagToGet))
    {
        if (const TObjectPtr<ARswWeaponBase>* FoundWeapon = CharacterCarriedWeaponMap.Find(InWeaponTagToGet))
        {
            return *FoundWeapon;
        }
    }

    return nullptr;
}

ARswWeaponBase* UPawnCombatComponent::GetCharacterCurrentEquippedWeapon() const
{
    if (!CurrentEquippedWeaponTag.IsValid())
    {
        return nullptr;
    }

    return GetCharacterCarriedWeaponByTag(CurrentEquippedWeaponTag);
}



void UPawnCombatComponent::ToggleWeaponCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
    if (ToggleDamageType == EToggleDamageType::CurrentEquippedWeapon)
    {
        ToggleCurrentEquippedWeaponCollision(bShouldEnable);
    }
    else
    {
        //TODO:Handle body collision boxes
        ToggleBodyCollsionBoxCollision(bShouldEnable, ToggleDamageType);
    }

}

void UPawnCombatComponent::OnHitTargetActor(AActor* HitActor)
{

}

void UPawnCombatComponent::OnWeaponPulledFromTargetActor(AActor* InteractedActor)
{

}

void UPawnCombatComponent::ToggleCurrentEquippedWeaponCollision(bool bShouldEnable)
{
    // Debug::Print(GetOwningPawn()->GetName());
    ARswWeaponBase* WeaponToToggle = GetCharacterCurrentEquippedWeapon();

    check(WeaponToToggle);

    if (bShouldEnable)
    {
        WeaponToToggle->GetWeaponCollisionBox()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    }
    else
    {
        WeaponToToggle->GetWeaponCollisionBox()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        OverlappedActors.Empty();
    }
}

void UPawnCombatComponent::ToggleBodyCollsionBoxCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
}

void UPawnCombatComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, CurrentEquippedWeaponTag);
	DOREPLIFETIME(ThisClass, CurrentEquippedShieldTag);
	DOREPLIFETIME(ThisClass, ReplicatedCarriedWeapons);
}

void UPawnCombatComponent::OnEquippedWeaponReplicated()
{
}

void UPawnCombatComponent::OnRep_CurrentEquippedWeaponTag()
{
	OnEquippedWeaponReplicated();
}

void UPawnCombatComponent::OnRep_CarriedWeapons()
{
	CharacterCarriedWeaponMap.Empty();
	for (const FRswCarriedWeaponEntry& Entry : ReplicatedCarriedWeapons)
	{
		if (Entry.WeaponTag.IsValid() && Entry.Weapon)
		{
			CharacterCarriedWeaponMap.Emplace(Entry.WeaponTag, Entry.Weapon);
		}
	}

	OnEquippedWeaponReplicated();
}
