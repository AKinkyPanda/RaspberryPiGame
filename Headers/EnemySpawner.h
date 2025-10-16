#pragma once

#include "ObjectModel.h"

class EnemySpawner
	: public ObjectModel
{
	int numEnemies = 0;

public:
	EnemySpawner();
	EnemySpawner(MyFiles*);

	~EnemySpawner() override;

	bool Update(float deltaTime) override; // we supply an update
	bool Draw() override; // and a draw 
	void AddPhysics(BulletPhysics bulletPhysics, btVector3 size) override;
	void InputHandler(Input*& input, BulletPhysics bulletPhysics) override;
};
