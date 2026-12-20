// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/RswBaseCharacter.h"
#include "RswPlayerState.h"
#include "AbilitySystem/RswAbilitySystemComponent.h"
#include "AbilitySystem/RswAttributeSet.h"
#include "MotionWarpingComponent.h"
#include "Net/UnrealNetwork.h"
// Sets default values
ARswBaseCharacter::ARswBaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
    PrimaryActorTick.bStartWithTickEnabled = false;

    GetMesh()->bReceivesDecals = false;
    MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComponent"));
	MotionWarpingComponent->SetIsReplicated(true);
}

UAbilitySystemComponent* ARswBaseCharacter::GetAbilitySystemComponent() const
{
    return nullptr;
}

UPawnCombatComponent* ARswBaseCharacter::GetPawnCombatComponent() const
{
    return nullptr;
}

UPawnUIComponent* ARswBaseCharacter::GetPawnUIComponent() const
{
    return nullptr;
}

FGenericTeamId ARswBaseCharacter::GetGenericTeamId() const
{
    return FGenericTeamId(TeamId);
}

void ARswBaseCharacter::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
    TeamId = NewTeamID.GetId();
}

void ARswBaseCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ARswBaseCharacter, TeamId);
}

void ARswBaseCharacter::FakeDie()
{
}

void ARswBaseCharacter::Respawn()
{
}

void ARswBaseCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
}

URswAbilitySystemComponent* ARswBaseCharacter::GetRswAbilitySystemComponent() const
{
    return nullptr;
}

URswAttributeSet* ARswBaseCharacter::GetRswAttributeSet() const
{
    return nullptr;
}

