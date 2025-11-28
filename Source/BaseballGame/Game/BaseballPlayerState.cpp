// BaseballPlayerState.cpp

#include "BaseballPlayerState.h"
#include "Net/UnrealNetwork.h"

ABaseballPlayerState::ABaseballPlayerState()
{
    PlayerNumber = 0;
    RemainingAttempts = 5;
}

void ABaseballPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ABaseballPlayerState, PlayerNumber);
    DOREPLIFETIME(ABaseballPlayerState, RemainingAttempts);
}