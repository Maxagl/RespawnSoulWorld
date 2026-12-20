// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/RswAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "RswFunctionLibrary.h"
#include "RswGameplayTags.h"
#include "Interfaces/PawnUIInterface.h"
#include "Components/UI/PawnUIComponent.h"
#include "Components/UI/HeroUIComponent.h"
#include "AttributeSet.h"
#include "RswDebugHelper.h"
#include "Net/UnrealNetwork.h"

URswAttributeSet::URswAttributeSet()
{
    InitCurrentHealth(1.f);
    InitGreyHealth(1.f);
    InitMaxHealth(1.f);
    InitCurrentRage(1.f);
    InitMaxRage(1.f);
    InitAttackPower(1.f);
    InitDefensePower(1.f);
}

void URswAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentHealth, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, GreyHealth, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxHealth, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentRage, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxRage, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, AttackPower, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, DefensePower, COND_None, REPNOTIFY_Always);
}

// PostGameplayEffectExecute(const FGameplayEffectModCallbackData & Data) only triggers after changes to the BaseValue of an Attribute from an instant GameplayEffect.
// 注意后面这几个条件，要改变basevalue， 同时钥匙instant gameplayeffect.
void URswAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    AActor* TargetAvatarActor = Data.Target.GetAvatarActor();
    IPawnUIInterface* PawnUIInterface = GetPawnUIInterface(TargetAvatarActor);
    UPawnUIComponent* PawnUIComponent = PawnUIInterface ? PawnUIInterface->GetPawnUIComponent() : nullptr;

    if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())
    {
        const float NewCurrentHealth = FMath::Clamp(GetCurrentHealth(), 0.f, GetMaxHealth());

        SetCurrentHealth(NewCurrentHealth);
        BroadcastHealthChanged(TargetAvatarActor);
    }

    if (Data.EvaluatedData.Attribute == GetGreyHealthAttribute())
    {
        const float NewGreyHealth = FMath::Clamp(GetGreyHealth(), 0.f, GetMaxHealth());

        SetGreyHealth(NewGreyHealth);
        BroadcastGreyHealthChanged(TargetAvatarActor);
    }

    if (Data.EvaluatedData.Attribute == GetMaxHealthAttribute())
    {
        BroadcastHealthChanged(TargetAvatarActor);
        BroadcastGreyHealthChanged(TargetAvatarActor);
    }

    if (Data.EvaluatedData.Attribute == GetCurrentRageAttribute())
    {
        const float NewCurrentRage = FMath::Clamp(GetCurrentRage(), 0.f, GetMaxRage());

        SetCurrentRage(NewCurrentRage);

        if (TargetAvatarActor)
        {
            if (GetCurrentRage() == GetMaxRage())
            {
                URswFunctionLibrary::AddGameplayTagToActorIfNone(TargetAvatarActor, RswGameplayTags::Player_Status_Rage_Full);
            }
            else if (GetCurrentRage() == 0.f)
            {
                URswFunctionLibrary::AddGameplayTagToActorIfNone(TargetAvatarActor, RswGameplayTags::Player_Status_Rage_None);
            }
            else
            {
                URswFunctionLibrary::RemoveGameplayTagFromActorIfFound(TargetAvatarActor, RswGameplayTags::Player_Status_Rage_Full);
                URswFunctionLibrary::RemoveGameplayTagFromActorIfFound(TargetAvatarActor, RswGameplayTags::Player_Status_Rage_None);
            }
        }

        BroadcastRageChanged(TargetAvatarActor);
    }

    if (Data.EvaluatedData.Attribute == GetMaxRageAttribute())
    {
        BroadcastRageChanged(TargetAvatarActor);
    }

    if (Data.EvaluatedData.Attribute == GetDamageTakenAttribute())
    {
        const float OldHealth = GetCurrentHealth();
        const float DamageDone = GetDamageTaken();
        SetDamageTaken(0.f);

        const float NewCurrentHealth = FMath::Clamp(OldHealth - DamageDone, 0.f, GetMaxHealth());

        SetCurrentHealth(NewCurrentHealth);

        if (UWorld* World = GetWorld())
        {
            World->GetTimerManager().ClearTimer(DelayTimerHandle);
            TWeakObjectPtr<URswAttributeSet> WeakThis(this);
            TWeakObjectPtr<UPawnUIComponent> WeakUIComponent(PawnUIComponent);
            // 设置延迟 N 秒后更新延迟血条
            World->GetTimerManager().SetTimer(DelayTimerHandle, [WeakThis, WeakUIComponent]()
                {
                    if (WeakThis.IsValid())
                    {
                        WeakThis->UpdateDelayedHealth(WeakUIComponent.Get());
                    }
                }, 1.0f, false);

            PassedTime = World->GetTimeSeconds();
        }

        BroadcastHealthChanged(TargetAvatarActor);

        if (TargetAvatarActor && GetCurrentHealth() == 0.f)
        {
            URswFunctionLibrary::AddGameplayTagToActorIfNone(TargetAvatarActor, RswGameplayTags::Shared_Status_Dead);
        }
    }
}

void URswAttributeSet::UpdateDelayedHealth(UPawnUIComponent* PawnUIComponent)
{
    SetGreyHealth(GetCurrentHealth());

    if (PawnUIComponent && GetMaxHealth() > 0.f)
    {
        PawnUIComponent->OnGreyHealthChanged.Broadcast(GetGreyHealth() / GetMaxHealth());
    }
    else
    {
        BroadcastGreyHealthChanged();
    }
}

void URswAttributeSet::OnRep_CurrentHealth(const FGameplayAttributeData& OldCurrentHealth)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URswAttributeSet, CurrentHealth, OldCurrentHealth);
    BroadcastHealthChanged();
}

void URswAttributeSet::OnRep_GreyHealth(const FGameplayAttributeData& OldGreyHealth)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URswAttributeSet, GreyHealth, OldGreyHealth);
    BroadcastGreyHealthChanged();
}

void URswAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URswAttributeSet, MaxHealth, OldMaxHealth);
    BroadcastHealthChanged();
    BroadcastGreyHealthChanged();
}

void URswAttributeSet::OnRep_CurrentRage(const FGameplayAttributeData& OldCurrentRage)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URswAttributeSet, CurrentRage, OldCurrentRage);
    BroadcastRageChanged();
}

void URswAttributeSet::OnRep_MaxRage(const FGameplayAttributeData& OldMaxRage)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URswAttributeSet, MaxRage, OldMaxRage);
    BroadcastRageChanged();
}

void URswAttributeSet::OnRep_AttackPower(const FGameplayAttributeData& OldAttackPower)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URswAttributeSet, AttackPower, OldAttackPower);
}

void URswAttributeSet::OnRep_DefensePower(const FGameplayAttributeData& OldDefensePower)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URswAttributeSet, DefensePower, OldDefensePower);
}

IPawnUIInterface* URswAttributeSet::GetPawnUIInterface(AActor* InAvatarActor)
{
    AActor* AvatarActor = InAvatarActor;
    if (!AvatarActor)
    {
        if (UAbilitySystemComponent* ASC = GetOwningAbilitySystemComponent())
        {
            AvatarActor = ASC->GetAvatarActor();
        }
    }

    if (!AvatarActor)
    {
        AvatarActor = GetOwningActor();
    }

    if (!AvatarActor)
    {
        return nullptr;
    }

    if (!CachedPawnUIInterface.IsValid() || CachedPawnUIInterface.GetObject() != AvatarActor)
    {
        CachedPawnUIInterface = TWeakInterfacePtr<IPawnUIInterface>(AvatarActor);
    }

    return CachedPawnUIInterface.Get();
}

void URswAttributeSet::BroadcastHealthChanged(AActor* InAvatarActor)
{
    if (GetMaxHealth() <= 0.f)
    {
        return;
    }

    if (IPawnUIInterface* PawnUIInterface = GetPawnUIInterface(InAvatarActor))
    {
        if (UPawnUIComponent* PawnUIComponent = PawnUIInterface->GetPawnUIComponent())
        {
            PawnUIComponent->OnCurrentHealthChanged.Broadcast(GetCurrentHealth() / GetMaxHealth());
        }
    }
}

void URswAttributeSet::BroadcastGreyHealthChanged(AActor* InAvatarActor)
{
    if (GetMaxHealth() <= 0.f)
    {
        return;
    }

    if (IPawnUIInterface* PawnUIInterface = GetPawnUIInterface(InAvatarActor))
    {
        if (UPawnUIComponent* PawnUIComponent = PawnUIInterface->GetPawnUIComponent())
        {
            PawnUIComponent->OnGreyHealthChanged.Broadcast(GetGreyHealth() / GetMaxHealth());
        }
    }
}

void URswAttributeSet::BroadcastRageChanged(AActor* InAvatarActor)
{
    if (GetMaxRage() <= 0.f)
    {
        return;
    }

    if (IPawnUIInterface* PawnUIInterface = GetPawnUIInterface(InAvatarActor))
    {
        if (UHeroUIComponent* HeroUIComponent = PawnUIInterface->GetHeroUIComponent())
        {
            HeroUIComponent->OnCurrentRageChanged.Broadcast(GetCurrentRage() / GetMaxRage());
        }
    }
}
