// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "RswTypes/RswEnumTypes.h"
#include "RswBaseGameMode.generated.h"

/**
 *
 */
UCLASS()
class RESPAWNSOULWORLD_API ARswBaseGameMode : public AGameMode
{
	GENERATED_BODY()
public:
	ARswBaseGameMode();

	virtual void GetSeamlessTravelActorList(bool bToTransition, TArray<AActor*>& ActorList) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;

	FORCEINLINE ERswGameDifficulty GetCurrentGameDifficulty() const { return CurrentGameDifficulty; }

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Game Settings")
	ERswGameDifficulty CurrentGameDifficulty;

	virtual bool ReadyToStartMatch_Implementation() override;

private:
	UPROPERTY()
	TArray<TObjectPtr<APlayerController>> PlayerControllers;

	UPROPERTY(EditDefaultsOnly, Category = "Game Settings")
	int32 MaxNumPlayers = 0;

};
