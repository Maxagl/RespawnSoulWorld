// Zhaobang Liu All Rights Reserved


#include "GameMode/RswGameState.h"

#include "RswPlayerState.h"

void ARswGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

void ARswGameState::AddScore(APlayerController* PlayerController,  const int32 Score) const
{
	if (!HasAuthority() || !IsValid(PlayerController))
	{
		return;
	}

	if (ARswPlayerState* RswPS =PlayerController->GetPlayerState<ARswPlayerState>())
	{
		RswPS->AddPlayerScore(Score);
	}
}

TArray<ARswPlayerState*> ARswGameState::GetSortedPlayerStates() const
{
	TArray<ARswPlayerState*> Result;
	for (APlayerState* PS : PlayerArray)
	{
		if (ARswPlayerState* RswPS = Cast<ARswPlayerState>(PS))
		{
			Result.Add(RswPS);
		}
	}

	Result.Sort([](const ARswPlayerState& A, const ARswPlayerState& B)
	{
		return A.GetPlayerScore() > B.GetPlayerScore();
	});

	return Result;
}
