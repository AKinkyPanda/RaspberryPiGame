#include "ShipModel.h"

#include <cstdio>
#include <bullet/LinearMath/btVector3.h>

#include "BulletPhysics.h"
#include "LevelGenerator.h"
#include "Input.h"

#include <EGL/egl.h>
#include <GLES2/gl2.h>

ShipModel::ShipModel()
{
// a default system
	mTranslationMatrix	= glm::mat4(1.0f);
	mRotationMatrix		= glm::mat4(1.0f);
	mScaleMatrix		= glm::mat4(1.0f);
	Model	= glm::mat4(1.0f);  // give the model I as an initialisation
	glm::vec3 Pos = glm::vec3(12, 5.0f, 12); //glm::vec3(MAZE_W / 2, 2.0f, MAZE_H / 2); //glm::vec3(0, 1.0f, 0);
	this->SetPosition(Pos); 
	
	Scales = glm::vec3(0.05f, 0.05f, 0.05f);
	SetModelMatrix();
	DegreeRotations = glm::vec3(0, 0, 0);
	Colour = glm::vec4(Rand(1.0f), Rand(1.0f), Rand(1.0f), 1.0f);
}

// this is a handler to cope with OBJ files
ShipModel::ShipModel(char* FileName, MyFiles* FH) :ShipModel()
{ // because we decided to have an OBJ LoadandConvert method in the base ObjectModel class, we can use that base class method to do our work for us
 // keeping this derived class simple
	bool ret = ObjectModel::LoadandConvert(&gdrawObjects, materials, textures, FileName, FH);
	 
	if (ret == false) 
	{  
		printf("This load for %s failed, check file name and try again!\n", FileName); 
		 
	}  
	
}

float roll2 = 1.0f;

bool ShipModel::Update(float deltaTime)
{
	//set up model view
	
	glUseProgram(this->programObject);

	WorldPosition.x = m_pBody->getWorldTransform().getOrigin().getX();
	WorldPosition.y = m_pBody->getWorldTransform().getOrigin().getY() - 0.75f;
	WorldPosition.z = m_pBody->getWorldTransform().getOrigin().getZ();

	mScaleMatrix = glm::mat4(1.0f);
	
	mScaleMatrix = glm::scale(mScaleMatrix, Scales);
	MakeRotationMatrix();
	MakeTranslationMatrix();
	MakeModelMatrix(); 
	
	glUseProgram(this->programObject);
	
	glEnable(GL_DEPTH_TEST);

	// make the MVP 
	glm::mat4 MVP        = Projection * View * Model;  // Remember order seems backwards
	
	GLuint MatrixID =	glGetUniformLocation(programObject, "MVP");  //LOOK!!!!
	GLuint AmbID = glGetUniformLocation(programObject, "Ambient"); 
	
	float Amb[4] = { 1.0f, 1.0f, 1.0f, 1.0f };  // you can change these colour values to give your model a tint 
	glUniform4fv(AmbID, 1, &Amb[0]);
	
	// Send our transformation to the currently bound shader, 
	// in the "MVP" uniform
	glUniformMatrix4fv(MatrixID, 1, GL_FALSE, &MVP[0][0]);

	return true;
}

bool ShipModel::Draw()
{

	for (int frames = 0; frames < gdrawObjects.size(); frames++)
	
	{
		DrawObject o = gdrawObjects[frames];  // get the DrawObject which has the vb
		glBindBuffer(GL_ARRAY_BUFFER, o.vb);  // this is now the buffer we work with

		GLsizei stride = (3 + 3 + 3 + 2)*sizeof(GLfloat);  // we have 3x vert, 3x normal,3xcolour,2x texcoord.
			//load the vertex data info
		glVertexAttribPointer(this->positionLoc, 
			3,		// there are 3 values xyz
			GL_FLOAT, // they a float
			GL_FALSE,	 // don't need to be normalised
			stride,	  // how may floats to the next one
			(const void*)0  //this->Vertices // where do they start as an index); // use 3 values, but add 5 each time to get to the next
			);
	
		// Load the texture coordinate
		glVertexAttribPointer(this->texCoordLoc,
			2,	 // there are 2 values
			GL_FLOAT,	 //they are floats 
			GL_FALSE,	 // we don't need them normalise
			stride,		  // wats the stride to the next ones
			(const void*)(sizeof(float) * 9)  //(GLfloat*)this->Vertices + 9 // where is the 1st one);
			);
		
		glEnableVertexAttribArray(this->positionLoc);
		glEnableVertexAttribArray(this->texCoordLoc);

		// bind the correct texture for this shape	
		if((o.material_id < materials.size())) {
			std::string diffuse_texname = materials[o.material_id].diffuse_texname;
			if (textures.find(diffuse_texname) != textures.end()) {
				glBindTexture(GL_TEXTURE_2D, textures[diffuse_texname]);
			}
		}
		glUniform1i(this->samplerLoc, 0);
		glDrawArrays(GL_TRIANGLES, 0, o.numTriangles);
		if (glGetError() != GL_NO_ERROR) 
		{
			printf("Oh bugger Ship Model Draw error\n");
			return false;
		}
	
		// take these off the bind		
		glDisableVertexAttribArray(positionLoc);
		glDisableVertexAttribArray(texCoordLoc);

		glBindBuffer(GL_ARRAY_BUFFER, 0);
	
		if (glGetError() != GL_NO_ERROR) 
		{
			printf("Oh bugger Ship Model Draw error\n");
			return false;
		}
		
	}	
	// always good to unbind	
		glBindTexture(GL_TEXTURE_2D, 0);
	return true;	
}

void ShipModel::InputHandler(Input* &input, BulletPhysics bulletPhysics)
{
	m_pBody->setActivationState(true);

	if (input->key_is_pressed(XK_Down))
	{
		m_pBody->setLinearVelocity(btVector3(0, 0, speed));
	}
	else if (input->key_is_pressed(XK_Up))
	{
		m_pBody->setLinearVelocity(btVector3(0, 0, -speed));
	}
	else if (input->key_is_pressed(XK_Right))
	{
		m_pBody->setLinearVelocity(btVector3(speed, 0, 0));
	}
	else if (input->key_is_pressed(XK_Left))
	{
		m_pBody->setLinearVelocity(btVector3(-speed, 0, 0));
	}

	m_pBody->applyForce(btVector3(0, -250, 0), btVector3(0, 0, 0));
}

void ShipModel::AddPhysics(BulletPhysics bulletPhysics, btVector3 size)
{
	// The player collision box
	m_pShape = new btBoxShape(btVector3(btScalar(0.25f), btScalar(0.25f), btScalar(0.25f)));

	m_pTransform.setIdentity();
	m_pTransform.setOrigin(btVector3(GetPositon().x, GetPositon().y, GetPositon().z));

	const btScalar mass(1.0f);

	//rigidbody is dynamic if and only if mass is non zero, otherwise static
	const bool isDynamic = (mass != 0.f);

	btVector3 localInertia(0, 0, 0);
	if (isDynamic)
		m_pShape->calculateLocalInertia(mass, localInertia);

	//using motionstate is optional, it provides interpolation capabilities, and only synchronizes 'active' objects
	m_pMotionState = new btDefaultMotionState(m_pTransform);
	btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, m_pMotionState, m_pShape, localInertia);
	m_pBody = new btRigidBody(rbInfo);

	//add the body to the dynamics world
	// Currently it does not get added
	bulletPhysics.AddRigidBody(m_pBody);
}