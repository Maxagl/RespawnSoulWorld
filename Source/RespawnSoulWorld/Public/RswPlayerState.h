// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "RswPlayerState.generated.h"

class URswAbilitySystemComponent;
class UAbilitySystemComponent;
class URswAttributeSet;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerScoreChangedDelegate, int32, NewScore);

UCLASS()
class RESPAWNSOULWORLD_API ARswPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ARswPlayerState();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	URswAbilitySystemComponent* RswAbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	URswAttributeSet* RswAttributeSet;

	UPROPERTY(BlueprintAssignable, Category = "Score")
	FOnPlayerScoreChangedDelegate OnPlayerScoreChanged;

	virtual void BeginPlay() override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "Score")
	void AddPlayerScore(int32 DeltaScore);

	UFUNCTION(BlueprintPure, Category = "Score")
	int32 GetPlayerScore() const;

private:
	UPROPERTY(ReplicatedUsing=OnRep_PlayerScore)
	int32 PlayerScore = 0;

	UFUNCTION()
	void OnRep_PlayerScore();
};
