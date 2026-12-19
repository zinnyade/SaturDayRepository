#include "UI.h"
#include "DxLib.h"

void UI::Draw(int lives, int remainingBlocks) const
{
    DrawFormatString(20, 20, GetColor(255, 255, 255),
        "LIFE : %d", lives);
    DrawFormatString(20, 45, GetColor(255, 255, 255),
        "BLOCK : %d", remainingBlocks);
    DrawString(20, 680, "操作：← → / A D    Enter：リスタート", GetColor(220, 220, 220));
}

void UI::DrawMessage(const char* message) const
{
    DrawString(520, 350, message, GetColor(255, 255, 255));
}