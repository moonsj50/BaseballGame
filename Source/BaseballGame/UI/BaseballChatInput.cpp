// BaseballChatInput.cpp


#include "BaseballChatInput.h"
#include "Components/EditableTextBox.h"
#include "BaseballGame/Controller/BaseballPlayerController.h"

void UBaseballChatInput::NativeConstruct()
{
	Super::NativeConstruct();
	if (ChatInputBox->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == false)
	{
		ChatInputBox->OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UBaseballChatInput::NativeDestruct()
{
	Super::NativeDestruct();
	if (ChatInputBox->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == true)
	{
		ChatInputBox->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}


}

void UBaseballChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			ABaseballPlayerController* OwningBaseballPlayerController = Cast<ABaseballPlayerController>(OwningPlayerController);
			if (IsValid(OwningBaseballPlayerController) == true)
			{
				OwningBaseballPlayerController->SetChatMessageString(Text.ToString());

				ChatInputBox->SetText(FText());
			}
		}
	}
}
