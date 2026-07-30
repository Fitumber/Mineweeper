/**
* @brief	扫雷的主程序
* @date		2026-07-25
*/

#include <stdio.h>
#include "game.h"

int main() {

	while (1) {
		Game();
		if (MessageBoxW(hwnd, L"再玩一局", L"退出", MB_RETRYCANCEL) == IDCANCEL)
			break;
	}

	return 0;
}