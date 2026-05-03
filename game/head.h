#pragma once
#include <iostream>
#include <easyx.h>//引入图形化
#include <queue>//双端队列deque  用于制作蛇

#define WIDTH 640		//界面宽度
#define HEIGHT 480		//界面高度

#define SIZE 20			//蛇身大小

#define DELAY 200		//蛇的速度0.2秒一次

//蛇移动方向
enum Direction{			
	UP,
	DOWN,
	LEFT,
	RIGHT
};

//蛇身
typedef struct Snake {	
	int x;			//x坐标
	int y;			//y坐标
	Direction dir;//移动方向
};

//食物
typedef struct Food {
	int x;
	int y;
};




















