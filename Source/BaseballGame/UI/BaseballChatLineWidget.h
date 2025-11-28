// BaseballChatLineWidget.cpp

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "BaseballChatLineWidget.generated.h"

/**
 * 
 */
UCLASS()
class BASEBALLGAME_API UBaseballChatLineWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta =(BindWidget))
	TObjectPtr<UTextBlock> MessageTextBlock;
	
	UFUNCTION(BlueprintCallable, Category = "Chat")
	void SetMessageText(const FText& InText);
};
