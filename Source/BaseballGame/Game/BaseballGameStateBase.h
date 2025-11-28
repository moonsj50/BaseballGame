// BaseballGameStateBase.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Net/UnrealNetwork.h"
#include "BaseballGameStateBase.generated.h"

UENUM(BlueprintType)
enum class EGamePhase : uint8
{
    WaitingToStart UMETA(DisplayName = "Waiting To Start"),
    Playing UMETA(DisplayName = "Playing"),
    GameOver UMETA(DisplayName = "Game Over"),
};


UCLASS()
class BASEBALLGAME_API ABaseballGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
public:
    ABaseballGameStateBase();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UPROPERTY(Replicated)
        int32 CurrentTurnPlayerIndex;

        UPROPERTY(ReplicatedUsing = OnRep_RemainingTurnTime)
        float RemainingTurnTime;

    UPROPERTY(ReplicatedUsing = OnRep_GamePhase)
        EGamePhase CurrentGamePhase;

        FTimerHandle TurnTimerHandle;
protected:
    UFUNCTION()
    void OnRep_GamePhase();

    UFUNCTION()
        void OnRep_RemainingTurnTime();

        void HandleTurnTimeOut();

public:
    UFUNCTION()
    void DecreaseRemainingTime();

};

