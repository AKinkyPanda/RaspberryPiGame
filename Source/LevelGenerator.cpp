#include "LevelGenerator.h"

#include "CubeModel.h"
#include "ObjectModel.h"
#include "Graphics.h"
#include "BulletPhysics.h"
#include "EnemyGhost.h"
#include "EnemySpawner.h"
#include "imguiManager.h"
#include "ShipModel.h"

// The code used was taken from here: http://roguebasin.com/index.php/Maze_Generation
// It has been slightly modified.

LevelGenerator::LevelGenerator()
{
	srand(time(0));

    int rx = 0, ry = 0;
    int dx, dy;
    int dir = 0;
    int count = 0;

    const int totalCells = MAX_C_W * MAX_C_H;

    InitGrid();

    // Replace with desired startX/startY;
    rx = MAX_C_W / 2;
    ry = MAX_C_H / 2;

    cell[rx][ry] = 1;

    int visitedCells = 1; // The Cell we just assigned to 1!

    while (visitedCells < totalCells * 5) {

        count++;
        if (count < MAGIC) {
            FillCells();
        }

        // Use Direction Lookup table for more Generic dig function.
        dir = rand() % 4;

        dx = dirList[dir][0];
        dy = dirList[dir][1];

        if (InRange(rx * CELL_R + dx, ry * CELL_R + dy) == 1 && cell[rx + dx][ry + dy] == 0) {
            LinkCells(rx * CELL_R, ry * CELL_R, (rx + dx) * CELL_R, (ry + dy) * CELL_R);
            rx += dx;
            ry += dy;
        }
        else {
            do {
                rx = rand() % MAX_C_W;
                ry = rand() % MAX_C_H;
            } while (cell[rx][ry] != 1);
        }

        /* NOTE: Above code checks whether to-be-dug cell is free.
         *        If it isn't, and rand()%7 == 6, it links it anyways.
         *        This is done to create loops and give a more cavelike appearance.
         */

        cell[rx][ry] = 1;

        map[rx * CELL_R][ry * CELL_R] = 0;

        visitedCells++;
    }

    FillCells();
}

void LevelGenerator::InitGrid()
{
    int i, j;
    for (i = 0; i < MAZE_W; i++) {
        for (j = 0; j < MAZE_H; j++) {
            map[i][j] = 1;
        }
    }
    // Since we're setting to 0, let's just memset and save ourselves the nested FOR loop.
    memset(cell, 0, sizeof(cell));
}

int LevelGenerator::InRange(int x, int y)
{
    if (x > 2 && y > 2 && x < MAZE_W - 2 && y < MAZE_H - 2)
        return 1;
    return 0;
}

void LevelGenerator::LinkCells(int x0, int y0, int x1, int y1)
{
    int cx = x0; int cy = y0;
    while (cx != x1) {
        if (x0 > x1)
            cx--;
        else
            cx++;
        if (InRange(cx, cy) == 1)
            map[cx][cy] = 0;
    }
    while (cy != y1) {
        if (y0 > y1)
            cy--;
        else
            cy++;
        if (InRange(cx, cy) == 1)
            map[cx][cy] = 0;
    }
}

void LevelGenerator::FillCells()
{
    int i, j;
    for (i = 0; i < MAX_C_W; i++) {
        for (j = 0; j < MAX_C_H; j++) {
            if (cell[i][j] == 1)
                map[i * CELL_R][j * CELL_R] = 0;
        }
    }
}

void LevelGenerator::Generate(MyFiles* Handler, Graphics& Graphics, std::vector<ObjectModel*>& MyObjects, BulletPhysics &bulletPhysics)
{
    srand(time(0));

	ObjectModel* T2;

    // Player
    T2 = new ShipModel((char*)"../../../Resources/Models/FinalBaseMesh.obj", Handler); // make a new cube
    glm::vec3 Pos = glm::vec3(MAZE_H / 2, 2.0f, MAZE_W / 2); // set a position
    T2->SetPosition(Pos);
    T2->SetObjectType(ObjectType::PLAYER);
    T2->AddPhysics(bulletPhysics, btVector3(btScalar(0.25f), btScalar(0.25f), btScalar(0.25f)));
    MyObjects.push_back(T2); // store in the vector ready for the game loop to process
    MyObjects[MyObjects.size() - 1]->m_pBody->setUserPointer(MyObjects[MyObjects.size() - 1]);
    T2->StoreGraphicClass(&Graphics); // make sure it knows the where the graphics class is, (for now it contains our attribute/uniform info)
    Graphics.Init(T2); // set it up

    // Ground
    T2 = new CubeModel(Handler, 1); // make a new cube
    Pos = glm::vec3(MAZE_H / 2, -12, MAZE_W / 2); // set a position
    T2->SetPosition(Pos);
    T2->Scales = glm::vec3(25, 25, 25);
    T2->SetObjectType(ObjectType::GROUND);
    T2->AddPhysics(bulletPhysics, btVector3(btScalar(13), btScalar(13), btScalar(13)));
    MyObjects.push_back(T2); // store in the vector ready for the game loop to process
    T2->m_pBody->setUserPointer(MyObjects[MyObjects.size() - 1]);
    T2->StoreGraphicClass(&Graphics); // make sure it knows the where the graphics class is, (for now it contains our attribute/uniform info)
    Graphics.Init(T2); // set it up

    uint i, j;
    for (j = 0; j < MAZE_H; j++) {
        for (i = 0; i < MAZE_W; i++) {
            if (map[i][j] == 1)
            {
                T2 = new CubeModel(Handler, 0); // make a new cube
                Pos = glm::vec3(i, 1.0f, j); // set a position
                T2->Scales = glm::vec3(1, 1, 1);
                T2->SetPosition(Pos);
                T2->SetObjectType(ObjectType::WALL);
                T2->AddPhysics(bulletPhysics, btVector3(btScalar(0.5f), btScalar(0.5f), btScalar(0.5f)));
                MyObjects.push_back(T2); // store in the vector ready for the game loop to process
                MyObjects[MyObjects.size() - 1]->m_pBody->setUserPointer(MyObjects[MyObjects.size() - 1]);
                T2->StoreGraphicClass(&Graphics); // make sure it knows the where the graphics class is, (for now it contains our attribute/uniform info)
                Graphics.Init(T2); // set it up
            }
            else if (map[i][j] == 0)
            {
                if (rand() % 9 == 1)
                {
                    T2 = new EnemySpawner(Handler); // make a new cube
                    Pos = glm::vec3(i, 1, j); // set a position
                    T2->Scales = glm::vec3(0.3f, 0.3f, 0.3f);		 // a cube is actually quite large (screen size) so shrink it down
                    T2->SetPosition(Pos);
                    T2->SetObjectType(ObjectType::SPAWNER);
                    T2->AddPhysics(bulletPhysics, btVector3(btScalar(0.1f), btScalar(0.1f), btScalar(0.1f)));
                    MyObjects.push_back(T2); // store in the vector ready for the game loop to process
                    spawners.push_back(T2);
                    T2->m_pBody->setUserPointer(MyObjects[MyObjects.size() - 1]);
                    T2->StoreGraphicClass(&Graphics); // make sure it knows the where the graphics class is, (for now it contains our attribute/uniform info)
                    Graphics.Init(T2); // set it up
                }
            }
        }
    }
}

void LevelGenerator::Update(float deltaTime, MyFiles* Handler, Graphics& Graphics, std::vector<ObjectModel*>& MyObjects, BulletPhysics& bulletPhysics)
{
    ObjectModel* T2;

    timeElapsed += deltaTime;

    if (timeElapsed > 50)
    {
        for (size_t i = 0; i < spawners.size(); i++)
        {
            T2 = new EnemyGhost((char*)"../../../Resources/Models/FinalBaseMesh.obj", Handler); // make a new cube
            glm::vec3 Pos = glm::vec3(
                spawners[i]->m_pBody->getWorldTransform().getOrigin().getX(),
                spawners[i]->m_pBody->getWorldTransform().getOrigin().getY(),
                spawners[i]->m_pBody->getWorldTransform().getOrigin().getZ()); // set a position
            T2->SetPosition(Pos);
            T2->SetObjectType(ObjectType::ENEMY);
            T2->AddPhysics(bulletPhysics, btVector3(btScalar(0.3f), btScalar(0.3f), btScalar(0.3f)));
            MyObjects.push_back(T2); // store in the vector ready for the game loop to process
            T2->m_pBody->setUserPointer(MyObjects[MyObjects.size() - 1]);
            T2->StoreGraphicClass(&Graphics); // make sure it knows the where the graphics class is, (for now it contains our attribute/uniform info)
            Graphics.Init(T2); // set it up
        }

        timeElapsed -= timeElapsed;
    }
}