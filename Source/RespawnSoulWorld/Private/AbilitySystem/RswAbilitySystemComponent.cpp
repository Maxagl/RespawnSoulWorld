// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/RswAbilitySystemComponent.h"

#include "AbilitySystem/Abilities/HeroGameplayAbility_RingOfGust.h"
#include "AbilitySystem/Abilities/RswHeroGameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "RswGameplayTags.h"

void URswAbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{
    if (!InInputTag.IsValid())
    {
        return;
    }

    for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
    {
        if (!AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag))
            continue;

        if (InInputTag.MatchesTag(RswGameplayTags::InputTag_Toggleable))
        {
            if (AbilitySpec.IsActive())
            {
                CancelAbilityHandle(AbilitySpec.Handle);
            }
            else
            {
                TryActivateAbility(AbilitySpec.Handle);
            }
        }
        else
        {
            TryActivateAbility(AbilitySpec.Handle);
        }
    }
}

void URswAbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
    if (!InInputTag.IsValid() || !InInputTag.MatchesTag(RswGameplayTags::InputTag_MustBeHeld) && !InInputTag.MatchesTag(RswGameplayTags::InputTag_SpecialCharacterAbility_Charge))
    {
        return;
    }
    for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
    {
        if (InInputTag.MatchesTag(RswGameplayTags::InputTag_SpecialCharacterAbility_Charge) && AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag) && AbilitySpec.IsActive())
        {
            SendGameplayEventToSelfAndServer(RswGameplayTags::Player_Event_Released_ChargeKey);
        }
        else if (AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag) && AbilitySpec.IsActive())
        {
            CancelAbilityHandle(AbilitySpec.Handle);
        }
    }
}

void URswAbilitySystemComponent::GrantHeroWeaponAbilities(const TArray<FRswHeroAbilitySet>& InDefaultWeaponAbilities, const TArray<FRswHeroSpecialAbilitySet>& InSpecialWeaponAbilities, int32 ApplyLevel, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilitySpecHandles)
{
    if (InDefaultWeaponAbilities.IsEmpty())
    {
        return;
    }

    for (const FRswHeroAbilitySet& AbilitySet : InDefaultWeaponAbilities)
    {
        if (!AbilitySet.IsValid())
            continue;

        FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
        AbilitySpec.SourceObject = GetAvatarActor();
        AbilitySpec.Level = ApplyLevel;
        AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);

        OutGrantedAbilitySpecHandles.AddUnique(GiveAbility(AbilitySpec));
    }

    for (const FRswHeroSpecialAbilitySet& AbilitySet : InSpecialWeaponAbilities)
    {
        if (!AbilitySet.IsValid())
            continue;

        FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
        AbilitySpec.SourceObject = GetAvatarActor();
        AbilitySpec.Level = ApplyLevel;
        AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);

        OutGrantedAbilitySpecHandles.AddUnique(GiveAbility(AbilitySpec));
    }
}

void URswAbilitySystemComponent::RemovedGrantedHeroWeaponAbilities(UPARAM(ref) TArray<FGameplayAbilitySpecHandle>& InSpecHandlesToRemove)
{
    if (InSpecHandlesToRemove.IsEmpty())
    {
        return;
    }

    for (const FGameplayAbilitySpecHandle& SpecHandle : InSpecHandlesToRemove)
    {
        if (SpecHandle.IsValid())
        {
            ClearAbility(SpecHandle);
        }
    }

    InSpecHandlesToRemove.Empty();
}

bool URswAbilitySystemComponent::TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate)
{
    check(AbilityTagToActivate.IsValid());

    TArray<FGameplayAbilitySpec*> FoundAbilitySpecs;
    GetActivatableGameplayAbilitySpecsByAllMatchingTags(AbilityTagToActivate.GetSingleTagContainer(), FoundAbilitySpecs);

    if (!FoundAbilitySpecs.IsEmpty())
    {
        const int32 RandomAbilityIndex = FMath::RandRange(0, FoundAbilitySpecs.Num() - 1);
        FGameplayAbilitySpec* SpecToActivate = FoundAbilitySpecs[RandomAbilityIndex];

        check(SpecToActivate);

        if (!SpecToActivate->IsActive())
        {
            return TryActivateAbility(SpecToActivate->Handle);
        }
    }
    return false;
}

void URswAbilitySystemComponent::SendGameplayEventToSelfAndServer(FGameplayTag EventTag)
{
    if (!EventTag.IsValid())
    {
        return;
    }

    FGameplayEventData Payload;
    Payload.EventTag = EventTag;
    Payload.Instigator = GetAvatarActor();
    Payload.Target = GetAvatarActor();

    // Trigger locally first (Listen Server authority or Owning Client prediction)
    HandleGameplayEvent(EventTag, &Payload);

    // Forward client input events to the server
    if (!IsOwnerActorAuthoritative())
    {
        ServerSendGameplayEvent(EventTag);
    }
}

void URswAbilitySystemComponent::ServerSendGameplayEvent_Implementation(FGameplayTag EventTag)
{
    if (!EventTag.IsValid())
    {
        return;
    }

    FGameplayEventData Payload;
    Payload.EventTag = EventTag;
    Payload.Instigator = GetAvatarActor();
    Payload.Target = GetAvatarActor();

    HandleGameplayEvent(EventTag, &Payload);
}
