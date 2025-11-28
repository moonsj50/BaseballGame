// BaseballChatWindowWidget.h

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableTextBox.h"
#include "Components/ScrollBox.h"  
#include "UI/BaseballChatLineWidget.h"
#include "BaseballChatWindowWidget.generated.h"

/**
 * 
 */
UCLASS()
class BASEBALLGAME_API UBaseballChatWindowWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* InputTextBox;

	UPROPERTY(meta = (BindWidget))
	UScrollBox* ChatHistoryScrollBox;

	UPROPERTY(EditDefaultsOnly, Category = "Chat")
	TSubclassOf<UBaseballChatLineWidget> ChatLineWidgetClass;

	UFUNCTION(BlueprintCallable, Category = "Chat")
	void AddChatMessage(const FText& Message);

};
