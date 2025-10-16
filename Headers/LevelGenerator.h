#pragma once
#include <vector>

enum class State;
class imguiManager;
class EnemyGhost;
class BulletPhysics;
class Graphics;
class ObjectModel;
class MyFiles;

constexpr int MAZE_W = 25;
constexpr int MAZE_H = 25;

constexpr int CELL_R = 2;

constexpr int MAGIC = 666;

constexpr int MAX_C_W = (MAZE_W / CELL_R - 1);
constexpr int MAX_C_H = (MAZE_H / CELL_R - 1);

class LevelGenerator
{
	int dirList[4][2] = { {0, -1}, {1, 0}, {0, 1}, {-1, 0} };

	int map[MAZE_W][MAZE_H];
	int cell[MAZE_W][MAZE_H];
	//int cell[MAX_C_W][MAX_C_H];

	std::vector<ObjectModel*> spawners;
	std::vector<EnemyGhost*> enemyGhosts;
	float timeElapsed = 0;

public:
	LevelGenerator();

	void InitGrid();
	int InRange(int x, int y);
	void LinkCells(int x0, int y0, int x1, int y1);
	void FillCells();

	void Generate(MyFiles* Handler, Graphics &Graphics, std::vector<ObjectModel*> &MyObjects, BulletPhysics &bulletPhysics);

	void Update(float deltaTime, MyFiles* Handler, Graphics& Graphics, std::vector<ObjectModel*>& MyObjects, BulletPhysics& bulletPhysics);
};

