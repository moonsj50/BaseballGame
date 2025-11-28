// BaseballChatWindowWidget.cpp


#include "UI/BaseballChatWindowWidget.h"

void UBaseballChatWindowWidget::AddChatMessage(const FText& Message)
{
    if (IsValid(ChatHistoryScrollBox) == true)
    {
        UBaseballChatLineWidget* NewChatLine = CreateWidget<UBaseballChatLineWidget>(this, ChatLineWidgetClass);
        if (NewChatLine)
        {
            NewChatLine->SetMessageText(Message); // 메시지 설정
            ChatHistoryScrollBox->AddChild(NewChatLine); // 스크롤 박스에 추가
            ChatHistoryScrollBox->ScrollToEnd(); // 스크롤을 항상 최신 메시지로 이동
        }
    }
}
