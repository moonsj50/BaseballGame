// BaseballChatLineWidget.cpp


#include "UI/BaseballChatLineWidget.h"

void UBaseballChatLineWidget::SetMessageText(const FText& InText)
{
	if (IsValid(MessageTextBlock) == true)
	{
		MessageTextBlock->SetText(InText);
	}
}
