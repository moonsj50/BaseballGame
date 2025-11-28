// BaseballGameModeBase.cpp


#include "BaseballGameModeBase.h"
#include "BaseballGameStateBase.h"
#include "BaseballPlayerState.h" 
#include "BaseballGame/Controller/BaseballPlayerController.h"
#include "Kismet/GameplayStatics.h"

#define LOCTEXT_NAMESPACE "BaseballGameMode"

ABaseballGameModeBase::ABaseballGameModeBase()
{
    ConnectedPlayerCount = 0;
}

void ABaseballGameModeBase::BeginPlay()
{
    Super::BeginPlay();

    if (HasAuthority())
    {
        GenerateSecretNumber();

        // 일정 시간 후 게임 시작 (예: 플레이어 접속 기다리는 시간)
        GetWorldTimerManager().SetTimer(GameStartTimerHandle, this, &ABaseballGameModeBase::StartGameTimer, 5.0f, false);
    }
}

void ABaseballGameModeBase::GenerateSecretNumber()
{
    SecretNumber.Empty();
    TArray<int32> AvailableDigits;
    for (int32 i = 1; i <= 9; ++i) // 1부터 9까지의 숫자
    {
        AvailableDigits.Add(i);
    }

    FRandomStream RandomStream;
    RandomStream.Initialize(FMath::Rand());

    for (int32 i = 0; i < 3; ++i)
    {
        int32 RandomIndex = RandomStream.RandRange(0, AvailableDigits.Num() - 1);
        SecretNumber.Add(AvailableDigits[RandomIndex]);
        AvailableDigits.RemoveAt(RandomIndex);
    }
}

void ABaseballGameModeBase::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    if (HasAuthority())
    {
        ConnectedPlayerCount++;
        if (ABaseballPlayerState* PS = NewPlayer->GetPlayerState<ABaseballPlayerState>())
        {
            PS->PlayerNumber = ConnectedPlayerCount;
            PS->RemainingAttempts = 5;
            UE_LOG(LogTemp, Warning, TEXT("Player %d Joined"), PS->PlayerNumber);

            FText PlayerJoinMessage = FText::Format(
                LOCTEXT( "PlayerJoin", "Player {0} has joined the game."),
                FText::AsNumber(PS->PlayerNumber)
            );
            ServerReceiveChatMessage(nullptr, PlayerJoinMessage);
        }

        if (ABaseballGameStateBase* GS = GetGameState<ABaseballGameStateBase>())
        {
        }


        if (ConnectedPlayerCount >= 2 && !GameStartTimerHandle.IsValid())
        {
            GetWorldTimerManager().SetTimer(GameStartTimerHandle, this, &ABaseballGameModeBase::StartGameTimer, 5.0f, false);
        }
    }
}

void ABaseballGameModeBase::StartGameTimer()
{
    if (ABaseballGameStateBase* GS = GetGameState<ABaseballGameStateBase>())
    {

        GS->CurrentTurnPlayerIndex = 1;
        GS->RemainingTurnTime = 10.0f;

        GetWorldTimerManager().SetTimer(GS->TurnTimerHandle, GS, &ABaseballGameStateBase::DecreaseRemainingTime, 1.0f, true);
    }
}

    void ABaseballGameModeBase::HandlePlayerGuess(APlayerController * PlayerController, const FString & Guess)
    {
        if (!HasAuthority() || !PlayerController) return;

        ABaseballPlayerState* PS = PlayerController->GetPlayerState<ABaseballPlayerState>();
        if (!PS || PS->RemainingAttempts <= 0) return;

        TArray<int32> GuessDigits;
        for (int i = 0; i < 3; i++)
        {
            GuessDigits.Add(Guess[i] - '0');
        }

        int StrikeCount = 0;
        int BallCount = 0;

        // 중복 숫자 허용 안한다고 가정
        for (int i = 0; i < 3; i++)
        {
            if (SecretNumber.Contains(GuessDigits[i]))
            {
                if (SecretNumber[i] == GuessDigits[i]) StrikeCount++;
                else BallCount++;
            }
        }

        // 남은 기회 차감
        PS->RemainingAttempts--;

        // 결과 메시지 생성
        FString ResultStr = FString::Printf(TEXT("Player %d guessed %s : %d Strike, %d Ball, %d attempts left"),
            PS->PlayerNumber, *Guess, StrikeCount, BallCount, PS->RemainingAttempts);

        FText ResultMsg = FText::FromString(ResultStr);

        // 채팅으로 전송해서 모두에게 알리기
        ServerReceiveChatMessage(PlayerController, ResultMsg);

        // 정답 맞추면 게임 종료 처리
        if (StrikeCount == 3)
        {
            EndGame(true, PS); // 승리 처리
        }
        else
        {
            // 아직 남았으면 턴 종료 & 다음 플레이어로
            if (PS->RemainingAttempts <= 0)
            {
                ServerReceiveChatMessage(nullptr, FText::Format(
                    LOCTEXT( "PlayerOut", "Player {0} has no attempts left."),
                    FText::AsNumber(PS->PlayerNumber)
                ));
            }

            // 턴 종료 후 다음 턴 진행
            HandleTurnTimeOut();
        }
    }

void ABaseballGameModeBase::ServerReceiveChatMessage(APlayerController* Sender, const FText& Message)
{
    if (!HasAuthority()) return;

    if (ABaseballGameStateBase* GS = GetGameState<ABaseballGameStateBase>())
    {
        FText PlayerInfoMessage;

        if (Sender && Sender->IsValidLowLevel())
        {
            if (ABaseballPlayerState* PS = Sender->GetPlayerState<ABaseballPlayerState>())
            {
                FFormatOrderedArguments Arguments;
                Arguments.Add(FText::AsNumber(PS->PlayerNumber));
                Arguments.Add(Message);
                PlayerInfoMessage = FText::Format(LOCTEXT("PlayerChatFormat", "Player {0}: {1}"), Arguments);
            }
            else
            {
 
                PlayerInfoMessage = Message;
                UE_LOG(LogTemp, Warning, TEXT("ServerReceiveChatMessage: Valid Sender but PlayerState not found."));
            }
        }
        else 
        {
            PlayerInfoMessage = Message;
        }


        for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
        {
            APlayerController* TargetPC = It->Get();
            if (TargetPC)
            {
                ABaseballPlayerController* BaseballPC = Cast<ABaseballPlayerController>(TargetPC);
                if (BaseballPC)
                {
                    BaseballPC->ClientRPCPrintChatMessageString(PlayerInfoMessage);
                }
            }
        }
    }
}

void ABaseballGameModeBase::StartGame()
{
    if (!HasAuthority()) return;

    if (ABaseballGameStateBase* GS = GetGameState<ABaseballGameStateBase>())
    {
        GS->CurrentGamePhase = EGamePhase::Playing;

        // 게임 시작 메시지 전달
        FText GameStartMessage = LOCTEXT( "GameStart", "Game Start! Player 1, it's your turn. Guess the 3-digit number (1-9, unique)!");
        ServerReceiveChatMessage(nullptr, GameStartMessage);

        // 첫 번째 플레이어의 턴 시작
        StartPlayerTurn(1);
    }
}

void ABaseballGameModeBase::StartPlayerTurn(int32 PlayerNumber)
{
    if (!HasAuthority()) return;

    if (ABaseballGameStateBase* GS = GetGameState<ABaseballGameStateBase>())
    {
        // 현재 턴 플레이어 인덱스 설정
        GS->CurrentTurnPlayerIndex = PlayerNumber;

        // 해당 플레이어의 PlayerState를 찾아서 남은 시도 횟수 확인
        for (APlayerState* PS_It : GS->PlayerArray)
        {
            if (ABaseballPlayerState* CurrentPS = Cast<ABaseballPlayerState>(PS_It))
            {
                if (CurrentPS->PlayerNumber == PlayerNumber)
                {
                    if (CurrentPS->RemainingAttempts <= 0)
                    {
                        UE_LOG(LogTemp, Warning, TEXT("Player %d has no attempts left. Skipping turn."), PlayerNumber);
                        HandleTurnTimeOut(); // 바로 다음 턴으로 넘김
                        return;
                    }

                    // 턴 시작 메시지
                    FText TurnStartMessage = FText::Format(
                        LOCTEXT( "PlayerTurn", "Player {0}, it's your turn! You have {1} attempts left."),
                        FText::AsNumber(PlayerNumber),
                        FText::AsNumber(CurrentPS->RemainingAttempts),
                        FText::AsNumber(10) // 고정된 턴 시간 5초
                    );
                    ServerReceiveChatMessage(nullptr, TurnStartMessage);
                    break;
                }
            }
        }

        // 턴 시간 초기화 및 타이머 시작 (ABaseballGameState에 정의된 함수 사용)
        GS->RemainingTurnTime = 10.0f; // 5초 제한시간
        // 이전 타이머가 있다면 클리어
        GetWorldTimerManager().ClearTimer(GS->TurnTimerHandle);
        GetWorldTimerManager().SetTimer(GS->TurnTimerHandle, GS, &ABaseballGameStateBase::DecreaseRemainingTime, 1.0f, true); // 1초마다 DecreaseRemainingTime 호출
    }
}

void ABaseballGameModeBase::EndPlayerTurn()
{
    if (!HasAuthority()) return;

    if (ABaseballGameStateBase* GS = GetGameState<ABaseballGameStateBase>())
    {
        GetWorldTimerManager().ClearTimer(GS->TurnTimerHandle); // 타이머 중지
        UE_LOG(LogTemp, Warning, TEXT("Turn ended for Player %d."), GS->CurrentTurnPlayerIndex);
    }
}

void ABaseballGameModeBase::HandleTurnTimeOut()
{
    if (!HasAuthority()) return;

    UE_LOG(LogTemp, Warning, TEXT("Handling turn timeout."));
    EndPlayerTurn(); // 현재 턴 종료

    if (ABaseballGameStateBase* GS = GetGameState<ABaseballGameStateBase>())
    {
        // 다음 플레이어 찾기
        int32 NextPlayerNumber = GS->CurrentTurnPlayerIndex + 1;
        if (NextPlayerNumber > ConnectedPlayerCount) // 마지막 플레이어였으면 다시 첫 번째 플레이어로
        {
            NextPlayerNumber = 1;
        }

        // 모든 플레이어가 기회를 다 썼는지 확인
        bool bAllPlayersOutOfAttempts = true;
        for (APlayerState* PS_It : GS->PlayerArray)
        {
            if (ABaseballPlayerState* CurrentPS = Cast<ABaseballPlayerState>(PS_It))
            {
                if (CurrentPS->RemainingAttempts > 0)
                {
                    bAllPlayersOutOfAttempts = false;
                    break;
                }
            }
        }

        if (bAllPlayersOutOfAttempts)
        {
            EndGame(false); // 모두 기회 소진, 아무도 못 맞춤
            return;
        }

        // 다음 턴 플레이어가 기회가 없을 경우, 계속 다음 플레이어를 찾음 (자기 차례를 스킵)
        int32 InitialNextPlayer = NextPlayerNumber;
        while (true)
        {
            bool bFoundPlayerWithAttempts = false;
            for (APlayerState* PS_It : GS->PlayerArray)
            {
                if (ABaseballPlayerState* CurrentPS = Cast<ABaseballPlayerState>(PS_It))
                {
                    if (CurrentPS->PlayerNumber == NextPlayerNumber && CurrentPS->RemainingAttempts > 0)
                    {
                        bFoundPlayerWithAttempts = true;
                        break;
                    }
                }
            }

            if (bFoundPlayerWithAttempts)
            {
                StartPlayerTurn(NextPlayerNumber);
                break;
            }

            // 못 찾았으면 다음 다음 플레이어로
            NextPlayerNumber++;
            if (NextPlayerNumber > ConnectedPlayerCount)
            {
                NextPlayerNumber = 1;
            }

            if (NextPlayerNumber == InitialNextPlayer) // 한 바퀴 돌았는데도 못 찾음 (오류 상황, 사실상 모두 기회 소진과 같음)
            {
                EndGame(false);
                break;
            }
        }
    }
}

void ABaseballGameModeBase::EndGame(bool bPlayerWon, APlayerState* WinningPlayer)
{
    if (!HasAuthority()) return;

    UE_LOG(LogTemp, Warning, TEXT("Game Over!"));

    if (ABaseballGameStateBase* GS = GetGameState<ABaseballGameStateBase>())
    {
        GS->CurrentGamePhase = EGamePhase::GameOver; // 게임 종료 상태로 변경
        GetWorldTimerManager().ClearTimer(GS->TurnTimerHandle); // 혹시 남아있을 타이머 정지

        FText EndGameMessage;
        if (bPlayerWon && WinningPlayer)
        {
            ABaseballPlayerState* WinPS = Cast<ABaseballPlayerState>(WinningPlayer);
            if (WinPS)
            {
                EndGameMessage = FText::Format(
                    LOCTEXT("PlayerWonGame", "Game Over! Player {0} won the game!"),
                    FText::AsNumber(WinPS->PlayerNumber)
                );
            }
        }
        else
        {
            EndGameMessage = LOCTEXT("NoWinner", "Game Over! No one guessed the number. Better luck next time!");
        }
        ServerReceiveChatMessage(nullptr, EndGameMessage); // 게임 종료 메시지 전파

        // 필요하면 맵 이동 또는 게임 리셋 로직 추가
    }
}

#undef LOCTEXT_NAMESPACE