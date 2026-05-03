#include "head.h"

void initSnake(std::deque<Snake>& s) {
	//蛇的初始状态
	s.push_front({ WIDTH / SIZE / 2,HEIGHT / SIZE / 2,RIGHT });
}

void drawSnake(std::deque<Snake>& s) {
	//填充蛇身为绿色
	setfillcolor(GREEN);

	for (const auto& body : s) {
		//制作一个矩形的方块为蛇身
		//四个参数代表蛇身的左上角坐标到右下角坐标  用20*20的矩形表示
		fillrectangle(body.x * SIZE, body.y * SIZE, (body.x + 1) * SIZE, (body.y + 1) * SIZE);
	}

	//控制蛇的速度
	Sleep(DELAY);//暂停0.2秒
}

void isOver(std::deque<Snake>& s) {
	//检测碰撞
	//遍历蛇身
	for (auto iter = s.begin() + 1; iter != s.end(); ++iter)
	{
		//如果蛇头撞到身体或超出边界则游戏结束
		if ((s.front().x == iter->x && s.front().y == iter->y)
			|| (s.front().x < 0) || (s.front().x >= WIDTH / SIZE)
			|| (s.front().y < 0) || (s.front().y >= HEIGHT / SIZE))
		{
			//设置提示词为红色
			settextcolor(RED);
			//设置当前文字样式，高度100，宽度0表示自适应，_T支持Unicode编码 Consolas表示字体
			settextstyle(100, 0, _T("Consolas"));
			TCHAR endStr[16];
			_stprintf_s(endStr, _T("GAME OVER!!!"));
			//在指定位置输出字符串
			outtextxy(WIDTH / SIZE, HEIGHT / SIZE, endStr);
			//停留三秒
			Sleep(3000);

			closegraph();//关闭窗口
			exit(0);
		}
	}
}

void moveSnake(std::deque<Snake>& s, bool grow = false) {
	//获取新蛇头 用蛇将要移动的下一个位置为蛇头
	Snake newHead = s.front();
	
	//判断蛇移动方向
	switch (newHead.dir) {
	case UP:
		newHead.y--;
		break;
	case DOWN:
		newHead.y++;
		break;
	case LEFT:
		newHead.x--;
		break;
	case RIGHT:
		newHead.x++;
		break;
	}

	//接上新蛇头
	s.push_front(newHead);
	//判断游戏是否结束
	isOver(s);

	//没吃到食物
	if (!grow) {
		//清除尾部色块
		clearrectangle(s.back().x * SIZE, s.back().y * SIZE, (s.back().x + 1) * SIZE, (s.back().y + 1) * SIZE);
		s.pop_back();
	}
	//绘制蛇身
	drawSnake(s);
}

void changeDirection(std::deque<Snake>& s) {
	//获取消息
	ExMessage msg = { 0 };
	//捕获键盘输入
	peekmessage(&msg, EX_KEY);
	//如果输入的是键盘消息
	if (msg.message == WM_KEYDOWN) {
		//根据输入的键改变蛇的移动方向 
		switch (msg.vkcode) {
		case 'w':
		case 'W':
		case VK_UP: {
			if (s.front().dir != DOWN)
				s.front().dir = UP;
			break;
		}
		case 's':
		case 'S':
		case VK_DOWN: {
			if (s.front().dir != UP)
				s.front().dir = DOWN;
			break;
		}
		case 'a':
		case 'A':
		case VK_LEFT: {
			if (s.front().dir != RIGHT)
				s.front().dir = LEFT;
			break;
		}
		case 'd':
		case 'D':
		case VK_RIGHT: {
			if (s.front().dir != LEFT)
				s.front().dir = RIGHT;
			break;
		}
		};
	};
}

//生成食物 不能生成在蛇身上
void generateFood(Food& f, std::deque<Snake>& s) {
	//一直生成 直到不生成到蛇身上为止
	while (true)
	{
		//随机生成
		f.x = rand() % (WIDTH / SIZE);
		f.y = rand() % (HEIGHT / SIZE);

		//默认不在蛇身上
		bool overlap = false;
		//查询是否在蛇身上
		for (const auto& body : s) {
			//食物位置与蛇身重合
			if (f.x==body.x&&f.y==body.y)
			{
				overlap = true;
				break;
			}
		}

		//如果不重合 结束while循环
		if (!overlap)
		{
			break;
		}
	}
}

bool checkCollision(const Food& f, const std::deque<Snake>& s) {
	if (f.x==s.front().x&&f.y==s.front().y)
	{
		return true;
	}
	else
	{
		return false;
	}
}