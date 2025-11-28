// BaseballGameModeBase.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BaseballGameModeBase.generated.h"

UCLASS()
class BASEBALLGAME_API ABaseballGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
    ABaseballGameModeBase();

    virtual void PostLogin(APlayerController* NewPlayer) override;
    virtual void BeginPlay() override;

protected:
    UPROPERTY()
    TArray<int32> SecretNumber;

    void GenerateSecretNumber();

    UPROPERTY()
    int32 ConnectedPlayerCount;

    void InitializePlayerNumbers();

    void StartGameTimer();

    FTimerHandle GameStartTimerHandle;

    void StartGame(); 
    void StartPlayerTurn(int32 PlayerNumber);
    void EndPlayerTurn();


    void EndGame(bool bPlayerWon = false, APlayerState* WinningPlayer = nullptr);

public:
    void HandleTurnTimeOut();
    void HandlePlayerGuess(APlayerController* PlayerController, const FString& Guess);

    void ServerReceiveChatMessage(APlayerController* Sender, const FText& Message);
};
