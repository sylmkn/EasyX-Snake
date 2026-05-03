#include "head.h"
#include "fun.h"

int main() {
	//设置随机数种子
	srand((unsigned)time(NULL));

	//绘制窗口
	initgraph(WIDTH,HEIGHT);
	//创建蛇
	std::deque<Snake> snake;
	//初始化蛇身
	initSnake(snake);
	//绘制蛇身
	drawSnake(snake);

	//创建食物
	Food food;
	//生成食物
	generateFood(food, snake);
	//绘制食物颜色
	setfillcolor(RED);
	fillrectangle(food.x * SIZE, food.y * SIZE, (food.x + 1) * SIZE, (food.y + 1) * SIZE);




	//设置分数为0
	int score = 0;
	while (true)
	{
		//蛇的初始状态是向右移动的
		moveSnake(snake);
		//改变蛇的移动方向
		changeDirection(snake);

		//检测是否吃到食物
		if (checkCollision(food,snake)) {
			score++;//分数加1
			generateFood(food, snake);//生成新的食物
			moveSnake(snake, true);//蛇移动并且变长
			
		}
		//绘制食物颜色
		setfillcolor(RED);
		fillrectangle(food.x * SIZE, food.y * SIZE, (food.x + 1) * SIZE, (food.y + 1) * SIZE);

		//检测游戏是否结束
		isOver(snake);


		//设置当前文字颜色为黄色
		settextcolor(YELLOW);
		//设置当前文字样式，高度20，宽度0表示自适应，_T支持Unicode编码 Consolas表示字体
		settextstyle(20, 0, _T("Consolas"));
		TCHAR scoreStr[16];
		//格式化字符串 输出当前分数
		_stprintf_s(scoreStr, _T("分数: %d"), score);
		//在指定位置输出字符串
		outtextxy(10, 10, scoreStr);
	}


	system("pause");

	return 0;
}