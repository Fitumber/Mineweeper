/**
* @brief	扫雷程序的核心代码的实现
* @date		2026-07-25
 ____                                             |
/    \           ___            ___    __    __   | ___    ___     __
|       |    |  /   \  |    |  /   \  /  \  /  \  |/   \  /   \  |/
|       |    |  |      |    |  |      |   \/   |  |    |  |---/  |
\____/  \____/  \___/  \____/  \___/  |        |  \____/  \____  |
						-Cucumber-
*/

#include "game.h"

// 全局变量声明
int unfold_num = 0;																		// 记录翻开的个数
int Map[MAP_SIZE + 2][MAP_SIZE + 2] = { 0 }; 											// 周围围一圈防止数组越界
/*
关于Map的值:
	-1~8代表未被翻开的格子
	9~18代表被翻开了的格子
	>20 代表被翻开了
*/
HWND hwnd = NULL;

void Game() {
	initgraph(WIN_SIZE, WIN_SIZE);

	srand((unsigned)time(NULL));														// 把时间设置为随机数的种子

	// 埋地雷
	for (int i = 0; i < MINE_NUM;) {
		int x = rand() % MAP_SIZE + 1, y = rand() % MAP_SIZE + 1;						// 生成1~MAP_SIZE之间的随机数
		if (Map[x][y] == 0) {															// 判断是否为空地
			Map[x][y] = -1;																// 埋雷
			i++;
		}
	}

	// 埋数字
	for (int i = 1; i <= MAP_SIZE; i++) {
		for (int j = 1; j <= MAP_SIZE; j++) {
			if (Map[i][j] != -1)
				for (int m = i - 1; m <= i + 1; m++)
					for (int n = j - 1; n <= j + 1; n++)
						if (Map[m][n] == -1)
							Map[i][j]++;
		}
	}

	// 加载图片
	IMAGE img[12];

	loadimage(&img[0], L"pic/0.jpg");
	loadimage(&img[1], L"pic/1.jpg");
	loadimage(&img[2], L"pic/2.jpg");
	loadimage(&img[3], L"pic/3.jpg");
	loadimage(&img[4], L"pic/4.png");
	loadimage(&img[5], L"pic/5.png");
	loadimage(&img[6], L"pic/6.jpg");
	loadimage(&img[7], L"pic/7.png");
	loadimage(&img[8], L"pic/8.png");
	loadimage(&img[9], L"pic/base.png");												// 正常区块
	loadimage(&img[10], L"pic/boom.jpg");												// 地雷
	loadimage(&img[11], L"pic/flag.png");												// 标记区块

	//drawMap(Map, img);

	hwnd = GetHWnd();																	// 获取窗口句柄
	while (1) {
		
		drawMap(Map, img);
		if (play(Map) == 9) {
			drawMap(Map, img);
			MessageBoxW(hwnd, L"让你飞起来!", L"炸弹", MB_OK);
		}

		if (unfold_num == MAP_SIZE * MAP_SIZE - MINE_NUM) {								// 判定是否获胜
			drawMap(Map, img);
			MessageBoxW(hwnd, L"恭喜你获胜", L"WELL PLAYED", MB_OK);
			break;
		}

	}
}

void drawMap(int Map[MAP_SIZE+2][MAP_SIZE+2], IMAGE *img) {								// 地图绘制函数

	for (int i = 1; i <= MAP_SIZE; i++) {
		for (int j = 1; j <= MAP_SIZE; j++) {
			//printf("%d\t", Map[i][j]);
			
			if (Map[i][j] >= 29) {														// 绘制标记
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[11]);
				continue;
			}

			switch (Map[i][j]) {														// 绘制数字
			case 9:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[10]);
				break;
			case 10:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[0]);
				break;
			case 11:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[1]);
				break;
			case 12:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[2]);
				break;
			case 13:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[3]);
				break;
			case 14:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[4]);
				break;
			case 15:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[5]);
				break;
			case 16:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[6]);
				break;
			case 17:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[7]);
				break;
			case 18:
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[8]);
				break;
			default:																	// 地图的格子
				putimage(PX_0 * (j - 1), PX_0 * (i - 1), &img[9]);
				break;
			}
		}
		//printf("\n");
	}
	//printf("已翻开格子数为: %d\n\n", unfold_num);
}

int play(int Map[][MAP_SIZE + 2]) {

	MOUSEMSG msg;																		// 获取鼠标的消息

	while (1) {
		msg = GetMouseMsg();
		switch (msg.uMsg) {																// 判断鼠标消息
		case WM_LBUTTONDOWN:															// 当左键按下时
			if (Map[msg.y / PX_0 + 1][msg.x / PX_0 + 1] > 9)							// 如果已经被翻开, 则什么都不执行
				continue;
			if (Map[msg.y / PX_0 + 1][msg.x / PX_0 + 1] == 0)							// 如果翻开的时候空格, 则执行gridUnfold()函数
				gridUnfold(Map, msg.y / PX_0 + 1, msg.x / PX_0 + 1);
			else {
				Map[msg.y / PX_0 + 1][msg.x / PX_0 + 1] += 10;
				unfold_num++;
			}
			return Map[msg.y / PX_0 + 1][msg.x / PX_0 + 1];
			break;

		case WM_RBUTTONDOWN:															// 当右键按下时
			if (Map[msg.y / PX_0 + 1][msg.x / PX_0 + 1] < 9)
				Map[msg.y / PX_0 + 1][msg.x / PX_0 + 1] += 30;
			else if (Map[msg.y / PX_0 + 1][msg.x / PX_0 + 1] >= 20)
				Map[msg.y / PX_0 + 1][msg.x / PX_0 + 1] -= 30;
			else { continue; }
			return 0;
			break;
		}
	}
}

/**
* @brief	用于翻格子连坐
*/
void gridUnfold(int Map[][MAP_SIZE + 2], int x, int y) {
	Map[x][y] = 10;																		// 点到0, 先翻开点开的位置
	unfold_num++;
	for (int i = x - 1; i <= x + 1; i++) {
		for (int j = y - 1; j <= y + 1; j++) {
			if (i >= 1 && i <= MAP_SIZE && j >= 1 && j <= MAP_SIZE) {					// 判断是否溢出
				if (Map[i][j] == 0)
					gridUnfold(Map, i, j);
				else if (Map[i][j] < 10) {
					Map[i][j] += 10; 
					unfold_num++;
				}
			}
		}
	}
}