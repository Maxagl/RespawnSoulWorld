// Zhaobang Liu All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "RswGameState.generated.h"

class ARswPlayerState;
/**
 *
 */
UCLASS()
class RESPAWNSOULWORLD_API ARswGameState : public AGameState
{
	GENERATED_BODY()
public:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	void AddScore(APlayerController* PlayerController, int32 Score) const;
	TArray<ARswPlayerState*> GetSortedPlayerStates() const;
};
