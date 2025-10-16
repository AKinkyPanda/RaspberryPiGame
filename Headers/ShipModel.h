#pragma once

#include "ObjectModel.h"

class Input;
class BulletPhysics;

class ShipModel : public ObjectModel
{
	float speed = 5.0f;

public:
	ShipModel();
	ShipModel(char* FileName, MyFiles*);

	~ShipModel() override = default;
		
	bool Update(float deltaTime) override;  // we supply an update
	bool Draw() override;  // and a draw

	void InputHandler(Input* &input, BulletPhysics bulletPhysics) override;

	void AddPhysics(BulletPhysics bulletPhysics, btVector3 size) override;
};
