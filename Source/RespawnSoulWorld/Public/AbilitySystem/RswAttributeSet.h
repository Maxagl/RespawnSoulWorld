// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystem/RswAbilitySystemComponent.h"
#include "RswAttributeSet.generated.h"



class IPawnUIInterface;

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
 GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
 GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
 GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
 GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 *
 */
UCLASS()
class RESPAWNSOULWORLD_API URswAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
    URswAttributeSet();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

    virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
    void UpdateDelayedHealth(class UPawnUIComponent* PawnUIComponent);

    UPROPERTY(ReplicatedUsing = OnRep_CurrentHealth, BlueprintReadOnly, Category = "Health")
    FGameplayAttributeData CurrentHealth;
    ATTRIBUTE_ACCESSORS(URswAttributeSet, CurrentHealth)

    UPROPERTY(ReplicatedUsing = OnRep_GreyHealth, BlueprintReadOnly, Category = "Health")
    FGameplayAttributeData GreyHealth;
    ATTRIBUTE_ACCESSORS(URswAttributeSet, GreyHealth)

    UPROPERTY(ReplicatedUsing = OnRep_MaxHealth, BlueprintReadOnly, Category = "Health")
    FGameplayAttributeData MaxHealth;
    ATTRIBUTE_ACCESSORS(URswAttributeSet, MaxHealth)

    UPROPERTY(ReplicatedUsing = OnRep_CurrentRage, BlueprintReadOnly, Category = "Rage")
    FGameplayAttributeData CurrentRage;
    ATTRIBUTE_ACCESSORS(URswAttributeSet, CurrentRage)

    UPROPERTY(ReplicatedUsing = OnRep_MaxRage, BlueprintReadOnly, Category = "Rage")
    FGameplayAttributeData MaxRage;
    ATTRIBUTE_ACCESSORS(URswAttributeSet, MaxRage)

    UPROPERTY(ReplicatedUsing = OnRep_AttackPower, BlueprintReadOnly, Category = "Damage")
    FGameplayAttributeData AttackPower;
    ATTRIBUTE_ACCESSORS(URswAttributeSet, AttackPower)

    UPROPERTY(ReplicatedUsing = OnRep_DefensePower, BlueprintReadOnly, Category = "Damage")
    FGameplayAttributeData DefensePower;
    ATTRIBUTE_ACCESSORS(URswAttributeSet, DefensePower)

    // Meta attribute: computed and consumed on the server only, not replicated.
    UPROPERTY(BlueprintReadOnly, Category = "Damage")
    FGameplayAttributeData DamageTaken;
    ATTRIBUTE_ACCESSORS(URswAttributeSet, DamageTaken)

    float PassedTime = 0.f;

protected:
    UFUNCTION()
    void OnRep_CurrentHealth(const FGameplayAttributeData& OldCurrentHealth);

    UFUNCTION()
    void OnRep_GreyHealth(const FGameplayAttributeData& OldGreyHealth);

    UFUNCTION()
    void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth);

    UFUNCTION()
    void OnRep_CurrentRage(const FGameplayAttributeData& OldCurrentRage);

    UFUNCTION()
    void OnRep_MaxRage(const FGameplayAttributeData& OldMaxRage);

    UFUNCTION()
    void OnRep_AttackPower(const FGameplayAttributeData& OldAttackPower);

    UFUNCTION()
    void OnRep_DefensePower(const FGameplayAttributeData& OldDefensePower);

private:
    IPawnUIInterface* GetPawnUIInterface(AActor* InAvatarActor = nullptr);
    void BroadcastHealthChanged(AActor* InAvatarActor = nullptr);
    void BroadcastGreyHealthChanged(AActor* InAvatarActor = nullptr);
    void BroadcastRageChanged(AActor* InAvatarActor = nullptr);

    TWeakInterfacePtr<IPawnUIInterface> CachedPawnUIInterface;
    FTimerHandle DelayTimerHandle;
};
