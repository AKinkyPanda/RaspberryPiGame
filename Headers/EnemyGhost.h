#pragma once
#include "ObjectModel.h"

class EnemyGhost :
    public ObjectModel
{
	float speed = 5.0f;

public:
	EnemyGhost();
	EnemyGhost(char* FileName, MyFiles*);

	~EnemyGhost() override;

	bool Update(float deltaTime) override;  // we supply an update
	bool Draw() override;  // and a draw

	void InputHandler(Input*& input, BulletPhysics bulletPhysics) override;

	void AddPhysics(BulletPhysics bulletPhysics, btVector3 size) override;
};