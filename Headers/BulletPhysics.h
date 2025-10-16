#pragma once
#include <btBulletDynamicsCommon.h>
#include <glm/fwd.hpp>

class DebugDrawer;

class BulletPhysics
{
	// core Bullet components
	btBroadphaseInterface* m_pBroadphase;
	btCollisionConfiguration* m_pCollisionConfiguration;
	btCollisionDispatcher* m_pDispatcher;
	btConstraintSolver* m_pSolver;
	btDynamicsWorld* m_pWorld;
	DebugDrawer* m_pDebugDrawer;

public:
	BulletPhysics();

	void InitializePhysics();
	void ShutdownPhysics() const;

	bool DetectCollision() const;

	void AddRigidBody(btRigidBody* body) const;
	void AddDebugDraw(DebugDrawer& debugDrawer) const;

	void Simulate(float deltaTime) const;
	void DebugDraw() const;

	void SetDebugMatrices(glm::mat4 pViewMatrix, glm::mat4 pProjectionMatrix);
	unsigned int GetProgram();

	void ToggleDebugWireframe();
	void ToggleDebugAABB();
};

bool CallbackFunction(btManifoldPoint& cp, const btCollisionObject* obj0, int index0, int id0, const btCollisionObject* obj1, int index1, int id1);