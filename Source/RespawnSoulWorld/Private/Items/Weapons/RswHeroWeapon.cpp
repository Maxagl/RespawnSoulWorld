// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Weapons/RswHeroWeapon.h"

ARswHeroWeapon::ARswHeroWeapon()
{
	bReplicates = true;
}

void ARswHeroWeapon::AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle>& InSpecHandles)
{
    GrantedAbilitySpecHandles = InSpecHandles;
}

TArray<FGameplayAbilitySpecHandle> ARswHeroWeapon::GetGrantedAbilitySpecHandles() const
{
    return GrantedAbilitySpecHandles;
}
