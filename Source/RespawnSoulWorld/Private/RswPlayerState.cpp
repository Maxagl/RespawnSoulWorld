// Fill out your copyright notice in the Description page of Project Settings.


#include "RswPlayerState.h"
#include "AbilitySystem/RswAbilitySystemComponent.h"
#include "AbilitySystem/RswAttributeSet.h"
#include "Net/UnrealNetwork.h"

ARswPlayerState::ARswPlayerState()
{
	RswAbilitySystemComponent = CreateDefaultSubobject<URswAbilitySystemComponent>(TEXT("RswAbilitySystemComponent"));
	RswAbilitySystemComponent->SetIsReplicated(true);
	RswAbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	SetNetUpdateFrequency(100.f);

	RswAttributeSet = CreateDefaultSubobject<URswAttributeSet>(TEXT("AttributeSet"));
}

void ARswPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARswPlayerState, PlayerScore);
}

void ARswPlayerState::AddPlayerScore(int32 DeltaScore)
{
	if (!HasAuthority())
	{
		return;
	}

	PlayerScore += DeltaScore;

	if (GetNetMode() != NM_DedicatedServer)
	{
		OnRep_PlayerScore();
	}
}

int32 ARswPlayerState::GetPlayerScore() const
{
	return PlayerScore;
}

void ARswPlayerState::OnRep_PlayerScore()
{
	OnPlayerScoreChanged.Broadcast(PlayerScore);
}

void ARswPlayerState::BeginPlay()
{
	Super::BeginPlay();
}

UAbilitySystemComponent* ARswPlayerState::GetAbilitySystemComponent() const
{
	return Cast<UAbilitySystemComponent>(RswAbilitySystemComponent);
}
