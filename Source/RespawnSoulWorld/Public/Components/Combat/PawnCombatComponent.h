// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnExtensionComponentBase.h"
#include "GameplayTagContainer.h"
#include "PawnCombatComponent.generated.h"


class ARswWeaponBase;


UENUM(BlueprintType)
enum class EToggleDamageType : uint8
{
	CurrentEquippedWeapon,
	LeftHand,
	RightHand,
	LeftLeg,
	RightLeg
};

USTRUCT()
struct FRswCarriedWeaponEntry
{
	GENERATED_BODY()

	UPROPERTY()
	FGameplayTag WeaponTag;

	UPROPERTY()
	TObjectPtr<ARswWeaponBase> Weapon = nullptr;
};

/**
 *
 */
UCLASS()
class RESPAWNSOULWORLD_API UPawnCombatComponent : public UPawnExtensionComponentBase
{
	GENERATED_BODY()

public:
	// Weapon
	UFUNCTION(BlueprintCallable, Category = "Rsw|Combat")
	void RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, ARswWeaponBase* InWeaponToRegister, bool bRegisterAsEquippedWeapon = false, bool IsShield = false);

	UFUNCTION(BlueprintCallable, Category = "Rsw|Combat")
	ARswWeaponBase* GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentEquippedWeaponTag, BlueprintReadWrite, Category = "Rsw|Combat")
	FGameplayTag CurrentEquippedWeaponTag;

	UFUNCTION(BlueprintCallable, Category = "Rsw|Combat")
	ARswWeaponBase* GetCharacterCurrentEquippedWeapon() const;

	// Shield
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Rsw|Combat")
	FGameplayTag CurrentEquippedShieldTag;

	UFUNCTION(BlueprintCallable, Category = "Rsw|Combat")
	void ToggleWeaponCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType = EToggleDamageType::CurrentEquippedWeapon);

	virtual void OnHitTargetActor(AActor* HitActor);
	virtual void OnWeaponPulledFromTargetActor(AActor* InteractedActor);

protected:
	virtual void               ToggleCurrentEquippedWeaponCollision(bool bShouldEnable);
	virtual void               ToggleBodyCollsionBoxCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType);
	virtual void               GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void               OnEquippedWeaponReplicated();
	TArray<TObjectPtr<AActor>> OverlappedActors;

private:
	UPROPERTY(ReplicatedUsing=OnRep_CarriedWeapons)
	TArray<FRswCarriedWeaponEntry> ReplicatedCarriedWeapons;

	TMap<FGameplayTag, TObjectPtr<ARswWeaponBase>> CharacterCarriedWeaponMap;
	TMap<FGameplayTag, TObjectPtr<ARswWeaponBase>> CharacterCarriedShieldMap;

	UFUNCTION()
	void OnRep_CurrentEquippedWeaponTag();

	UFUNCTION()
	void OnRep_CarriedWeapons();
};
