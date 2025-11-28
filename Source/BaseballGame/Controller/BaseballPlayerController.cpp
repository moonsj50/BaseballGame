// BaseballPlayerController.cpp


#include "BaseballPlayerController.h"
#include "Engine/World.h"
#include "BaseballGame/UI/BaseballChatWindowWidget.h"
#include "GameFramework/PlayerState.h"
#include "Components/EditableTextBox.h"
#include "Kismet/KismetSystemLibrary.h"
#include "EngineUtils.h"
#include <Game/BaseballGameModeBase.h>

ABaseballPlayerController::ABaseballPlayerController()
{

}

void ABaseballPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	// 게임 시작 시 채팅 위젯 생성 및 화면에 추가
	if (IsLocalController() && ChatWindowWidgetClass) // 로컬 컨트롤러일 때만 위젯 생성
	{
		ChatWindowInstance = CreateWidget<UBaseballChatWindowWidget>(this, ChatWindowWidgetClass);
		if (ChatWindowInstance)
		{
			ChatWindowInstance->AddToViewport(); // 화면에 위젯 추가

			// EditableTextBox의 OnTextCommitted 이벤트에 함수 바인딩
			if (ChatWindowInstance->InputTextBox)
			{
				ChatWindowInstance->InputTextBox->OnTextCommitted.AddDynamic(this, &ABaseballPlayerController::OnInputTextCommitted);
			}
		}
	}

	if (IsLocalPlayerController()) // 로컬 플레이어 (자신)의 컨트롤러에서만 UI 생성
	{
		if (TurnTimerWidgetClass)
		{
			TurnTimerWidgetInstance = CreateWidget<UUserWidget>(this, TurnTimerWidgetClass);
			if (TurnTimerWidgetInstance)
			{
				TurnTimerWidgetInstance->AddToViewport(); // 화면에 추가
			}
		}
	}
}

void ABaseballPlayerController::OnInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		if (!Text.IsEmpty())
		{
			FString GuessString = Text.ToString(); // FText를 FString으로 변환


			bool bIsGuess = true;
			if (GuessString.Len() != 3) 
			{
				bIsGuess = false;
			}
			else
			{
				for (TCHAR Char : GuessString)
				{
					if (!FChar::IsDigit(Char)) 
					{
						bIsGuess = false;
						break;
					}
				}
			}

			if (bIsGuess)
			{
				// 숫자 추리일 경우 ServerSubmitGuess 호출
				ServerSubmitGuess(GuessString); // RPC 호출
			}
			else
			{
				// 채팅 메시지일 경우 기존 채팅 RPC 호출
				ServerRPCPrintChatMessageString(Text);
			}
			ChatWindowInstance->InputTextBox->SetText(FText::GetEmpty());
			ChatWindowInstance->InputTextBox->SetKeyboardFocus();
		}
	}
}

void ABaseballPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	if (IsLocalController())
	{
		ServerRPCPrintChatMessageString(FText::FromString(InChatMessageString));
	}
}

void ABaseballPlayerController::PrintChatMessageString(const FText& InChatMessageText)
{
	if (ChatWindowInstance)
	{
		ChatWindowInstance->AddChatMessage(InChatMessageText); 
	}
}

// 클라이언트에서 메시지를 받아 화면에 출력
void ABaseballPlayerController::ClientRPCPrintChatMessageString_Implementation(const FText& InChatMessageText)
{
	PrintChatMessageString(InChatMessageText);
}

// 서버에서 메시지를 모든 클라이언트에게 전파
void ABaseballPlayerController::ServerRPCPrintChatMessageString_Implementation(const FText& InChatMessageText)
{
	if (ABaseballGameModeBase* GameMode = GetWorld()->GetAuthGameMode<ABaseballGameModeBase>())
	{
		GameMode->ServerReceiveChatMessage(this, InChatMessageText);
	}
}

void ABaseballPlayerController::ServerSubmitGuess_Implementation(const FString& Guess)
{
	UE_LOG(LogTemp, Warning, TEXT("ServerSubmitGuess_Implementation: RPC received on server. Guess: %s"), *Guess);


	UWorld* CurrentWorld = GetWorld();
	if (!CurrentWorld)
	{
		UE_LOG(LogTemp, Error, TEXT("ServerSubmitGuess_Implementation: GetWorld() returned nullptr!"));
		return; 
	}

	AGameModeBase* BaseGameMode = CurrentWorld->GetAuthGameMode();
	if (!BaseGameMode)
	{
		UE_LOG(LogTemp, Error, TEXT("ServerSubmitGuess_Implementation: GetAuthGameMode() returned nullptr! Are you running as a client and trying to call this from server code? Or is GameMode not set?"));
		return; 
	}

	ABaseballGameModeBase* GM = Cast<ABaseballGameModeBase>(BaseGameMode);
	if (!GM)
	{
		UE_LOG(LogTemp, Error, TEXT("ServerSubmitGuess_Implementation: Failed to cast GameMode (type: %s) to ABaseballGameModeBase. Check Project Settings and your GameMode class!"), *BaseGameMode->GetClass()->GetName());
		return; 
	}


	UE_LOG(LogTemp, Warning, TEXT("ServerSubmitGuess_Implementation: Successfully casted GameMode to ABaseballGameModeBase. Calling HandlePlayerGuess()."));
	GM->HandlePlayerGuess(this, Guess); 
}

