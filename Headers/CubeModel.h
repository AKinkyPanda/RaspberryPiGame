#pragma once

#include "ObjectModel.h"



class CubeModel : public ObjectModel
{
	bool state = 0;

public:
	CubeModel();
	CubeModel(MyFiles*, bool state);
	
	~CubeModel() override;
		
	bool Update(float deltaTime) override; // we supply an update
	bool Draw() override; // and a draw 
	void AddPhysics(BulletPhysics bulletPhysics, btVector3 size) override;
	void InputHandler(Input*& input, BulletPhysics bulletPhysics) override;
};
