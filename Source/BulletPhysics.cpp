#include "BulletPhysics.h"

#include <iostream>

#include "DebugDrawer.h"
#include "ObjectModel.h"
#include "glm/gtc/matrix_transform.hpp"

BulletPhysics::BulletPhysics()
{
	
}

void BulletPhysics::InitializePhysics()
{
	// create the collision configuration
	m_pCollisionConfiguration = new btDefaultCollisionConfiguration();
	// create the dispatcher
	m_pDispatcher = new btCollisionDispatcher(m_pCollisionConfiguration);
	// create the broadphase
	m_pBroadphase = new btDbvtBroadphase();
	// create the constraint solver
	m_pSolver = new btSequentialImpulseConstraintSolver();
	// create the world
	m_pWorld = new btDiscreteDynamicsWorld(m_pDispatcher, m_pBroadphase, m_pSolver, m_pCollisionConfiguration);

	m_pWorld->setGravity(btVector3(0, -10, 0));

	m_pDebugDrawer = new DebugDrawer();
	// set the initial debug level to 0
	m_pDebugDrawer->setDebugMode(0);
	// add the debug drawer to the world
	m_pWorld->setDebugDrawer(m_pDebugDrawer);

	//gContactAddedCallback = (ContactAddedCallback)CallbackFunction;
}

bool BulletPhysics::DetectCollision() const
{
	int numManifolds = m_pWorld->getDispatcher()->getNumManifolds();
	for (int i = 0; i < numManifolds; i++)
	{
		btPersistentManifold* contactManifold = m_pWorld->getDispatcher()->getManifoldByIndexInternal(i);
		const btCollisionObject* obA = contactManifold->getBody0();
		const btCollisionObject* obB = contactManifold->getBody1();
	}

	return false;
}

bool CallbackFunction(btManifoldPoint& cp, const btCollisionObject* obj0, int index0, int id0, const btCollisionObject* obj1, int index1, int id1)
{
	return false;
}

void BulletPhysics::ShutdownPhysics() const
{
	delete m_pWorld;
	delete m_pSolver;
	delete m_pBroadphase;
	delete m_pDispatcher;
	delete m_pCollisionConfiguration;
}

void BulletPhysics::AddRigidBody(btRigidBody* body) const
{
	if(m_pWorld)
		m_pWorld->addRigidBody(body);
}

void BulletPhysics::AddDebugDraw(DebugDrawer& debugDrawer) const
{
	// add the debug drawer to the world
	m_pWorld->setDebugDrawer(&debugDrawer);
}

void BulletPhysics::Simulate(float deltaTime) const
{
	m_pWorld->stepSimulation(deltaTime);
}

void BulletPhysics::DebugDraw() const
{
	m_pWorld->debugDrawWorld();
}

void BulletPhysics::SetDebugMatrices(glm::mat4 pViewMatrix, glm::mat4 pProjectionMatrix)
{
	glUseProgram(m_pDebugDrawer->lineShader.ID);
	GLint MatrixID = glGetUniformLocation(m_pDebugDrawer->lineShader.ID, "MVP"); // use the MVP in the simple shader
	// make the View and  Projection matrix
	glm::mat4 VP = pProjectionMatrix * pViewMatrix;  // Remember order seems backwards
	glUniformMatrix4fv(MatrixID, 1, GL_FALSE, &VP[0][0]);
}

unsigned BulletPhysics::GetProgram()
{
	return m_pDebugDrawer->lineShader.ID;
}

void BulletPhysics::ToggleDebugWireframe()
{
	m_pDebugDrawer->ToggleDebugFlag(btIDebugDraw::DBG_DrawWireframe);// toggle wireframe debug drawing
}

void BulletPhysics::ToggleDebugAABB()
{
	m_pDebugDrawer->ToggleDebugFlag(btIDebugDraw::DBG_DrawAabb);// toggle AABB debug drawing
}