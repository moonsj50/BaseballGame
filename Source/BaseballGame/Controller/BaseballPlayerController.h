// BaseballPlayerController.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BaseballGame/UI/BaseballChatWindowWidget.h"
#include "Blueprint/UserWidget.h"
#include "BaseballPlayerController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReceiveChatMessage, const FText&, ChatMessage);

class UBaseballChatInput;
/**
 * 
 */
UCLASS()
class BASEBALLGAME_API ABaseballPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay();
	ABaseballPlayerController();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> TurnTimerWidgetClass;

	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateTurnTimerUI(float NewTime);
protected:

	UPROPERTY(BlueprintReadWrite)
	UUserWidget* TurnTimerWidgetInstance;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UBaseballChatInput> ChatInputWidgetClass;

	UPROPERTY()
	TObjectPtr<UBaseballChatInput> ChatInputWidgetInstance;

public:
	UPROPERTY(EditDefaultsOnly, Category = "UI|Chat")
	TSubclassOf<UBaseballChatWindowWidget> ChatWindowWidgetClass;

	UPROPERTY()
	UBaseballChatWindowWidget* ChatWindowInstance;

	UFUNCTION()
	void OnInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod);

	void SetChatMessageString(const FString& InChatMessageString);

	void PrintChatMessageString(const FText& InChatMessageText);

	UFUNCTION(Client, Reliable)
	void ClientRPCPrintChatMessageString(const FText& InChatMessageText);

	UFUNCTION(Server, Reliable)
	void ServerRPCPrintChatMessageString(const FText& InChatMessageText);

	UFUNCTION(Server, Reliable)
	void ServerSubmitGuess(const FString& Guess);
	void ServerSubmitGuess_Implementation(const FString& Guess);
};
