#pragma once
void initSnake(std::deque<Snake>& s);//初始化蛇身
void drawSnake(std::deque<Snake>& s);//绘制蛇身
void isOver(std::deque<Snake>& s);//判断游戏是否结束
void moveSnake(std::deque<Snake>& s, bool grow = false);//蛇移动 grow表示是否吃到食物
void changeDirection(std::deque<Snake>& s);//改变蛇的移动方向
void generateFood(Food& f, std::deque<Snake>& s);//生成食物
bool checkCollision(const Food& f, const std::deque<Snake>& s);//判断食物是否在蛇身上