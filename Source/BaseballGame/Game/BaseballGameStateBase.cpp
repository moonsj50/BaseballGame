// BaseballGameStateBase.cpp

#include "BaseballGameStateBase.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h" 
#include "BaseballGameModeBase.h"
#include "BaseballGame/Controller/BaseballPlayerController.h"

ABaseballGameStateBase::ABaseballGameStateBase()
{
    CurrentTurnPlayerIndex = 0;
    RemainingTurnTime = 0.0f;
    PrimaryActorTick.bCanEverTick = true;
    CurrentGamePhase = EGamePhase::WaitingToStart;
}

void ABaseballGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ABaseballGameStateBase, CurrentTurnPlayerIndex);
    DOREPLIFETIME(ABaseballGameStateBase, RemainingTurnTime);
    DOREPLIFETIME(ABaseballGameStateBase, CurrentGamePhase);
}

void ABaseballGameStateBase::OnRep_GamePhase()
{

}

void ABaseballGameStateBase::OnRep_RemainingTurnTime()
{
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        ABaseballPlayerController* PlayerController = Cast<ABaseballPlayerController>(It->Get());
        if (PlayerController && PlayerController->IsLocalPlayerController())
        {
            PlayerController->UpdateTurnTimerUI(RemainingTurnTime);
        }
    }
}

void ABaseballGameStateBase::DecreaseRemainingTime()
{
    if (RemainingTurnTime > 0.0f)
    {
        RemainingTurnTime--;

    }
    else
    {
        // 턴 종료 처리 (타이머 중지, 다음 플레이어로 턴 넘기기 등)
        GetWorldTimerManager().ClearTimer(TurnTimerHandle); // 일단 타이머 중지

        if (ABaseballGameModeBase* GameMode = Cast<ABaseballGameModeBase>(GetWorld()->GetAuthGameMode()))
        {
            GameMode->HandleTurnTimeOut();
        }
    }
}