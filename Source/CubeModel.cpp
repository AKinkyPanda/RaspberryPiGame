
#include "../Headers/CubeModel.h"
#include "BulletPhysics.h"


GLfloat TheCubeVertices[] = {
	-0.5f,
	-0.5f,
	-0.5f,
	0.0f,
	0.0f,
	0.5f,
	-0.5f,
	-0.5f,
	1.0f,
	0.0f,
	0.5f,
	0.5f,
	-0.5f,
	1.0f,
	1.0f,
	0.5f,
	0.5f,
	-0.5f,
	1.0f,
	1.0f,
	-0.5f,
	0.5f,
	-0.5f,
	0.0f,
	1.0f,
	-0.5f,
	-0.5f,
	-0.5f,
	0.0f,
	0.0f,
	-0.5f,
	-0.5f,
	0.5f,
	0.0f,
	0.0f,
	0.5f,
	-0.5f,
	0.5f,
	1.0f,
	0.0f,
	0.5f,
	0.5f,
	0.5f,
	1.0f,
	1.0f,
	0.5f,
	0.5f,
	0.5f,
	1.0f,
	1.0f,
	-0.5f,
	0.5f,
	0.5f,
	0.0f,
	1.0f,
	-0.5f,
	-0.5f,
	0.5f,
	0.0f,
	0.0f,
	-0.5f,
	0.5f,
	0.5f,
	1.0f,
	0.0f,
	-0.5f,
	0.5f,
	-0.5f,
	1.0f,
	1.0f,
	-0.5f,
	-0.5f,
	-0.5f,
	0.0f,
	1.0f,
	-0.5f,
	-0.5f,
	-0.5f,
	0.0f,
	1.0f,
	-0.5f,
	-0.5f,
	0.5f,
	0.0f,
	0.0f,
	-0.5f,
	0.5f,
	0.5f,
	1.0f,
	0.0f,
	0.5f,
	0.5f,
	0.5f,
	1.0f,
	0.0f,
	0.5f,
	0.5f,
	-0.5f,
	1.0f,
	1.0f,
	0.5f,
	-0.5f,
	-0.5f,
	0.0f,
	1.0f,
	0.5f,
	-0.5f,
	-0.5f,
	0.0f,
	1.0f,
	0.5f,
	-0.5f,
	0.5f,
	0.0f,
	0.0f,
	0.5f,
	0.5f,
	0.5f,
	1.0f,
	0.0f,
	-0.5f,
	-0.5f,
	-0.5f,
	0.0f,
	1.0f,
	0.5f,
	-0.5f,
	-0.5f,
	1.0f,
	1.0f,
	0.5f,
	-0.5f,
	0.5f,
	1.0f,
	0.0f,
	0.5f,
	-0.5f,
	0.5f,
	1.0f,
	0.0f,
	-0.5f,
	-0.5f,
	0.5f,
	0.0f,
	0.0f,
	-0.5f,
	-0.5f,
	-0.5f,
	0.0f,
	1.0f,

	-0.5f,
	0.5f,
	-0.5f,
	0.0f,
	1.0f,
	0.5f,
	0.5f,
	-0.5f,
	1.0f,
	1.0f,
	0.5f,
	0.5f,
	0.5f,
	1.0f,
	0.0f,
	0.5f,
	0.5f,
	0.5f,
	1.0f,
	0.0f,
	-0.5f,
	0.5f,
	0.5f,
	0.0f,
	0.0f,
	-0.5f,
	0.5f,
	-0.5f,
	0.0f,
	1.0f
};


// a simple cube init, but it send the vertices to the VBO
// unfortunatly it does this for every instance of a cube, which might be wasteful

CubeModel::CubeModel()
{

	mTranslationMatrix	= glm::mat4(1.0f);
	mRotationMatrix		= glm::mat4(1.0f);
	mScaleMatrix		= glm::mat4(1.0f);
	Model	= glm::mat4(1.0f);  // give the model I as an initialisation
	glm::vec3 Pos = glm::vec3(2.0f, 0.0f, 0.4f);
	this->SetPosition(Pos);
	
	Scales = glm::vec3(1.0f, 1.0f, 1.0f);
	SetModelMatrix();
	this->Vertices = TheCubeVertices;
	Colour = glm::vec4(Rand(1.0f), Rand(1.0f), Rand(1.0f), 1.0f);
	
	
	glGenBuffers(1, &vbo);
	//printf("vbo: %i\n", vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);	
	glBufferData(GL_ARRAY_BUFFER,
		sizeof(TheCubeVertices),
		TheCubeVertices,
		GL_STATIC_DRAW);
	
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}


// this is a rather pointless system, hard coding the file here?
CubeModel::CubeModel(MyFiles* FH, bool state)
	: CubeModel()
{
	 
	// Load, create texture and generate mipmaps
int width, height;
char* image;

	if (state == 0)
	{
		image = FH->Load((char*)"../../../Resources/Textures/container2.png", &width, &height);
	}
	else
	{
		image = FH->Load((char*)"../../../Resources/Textures/Harvey2.jpg", &width, &height);
	}
	
	glGenTextures(1, &texture1);  // create our 1st texture and store the handle in texture
	glBindTexture(GL_TEXTURE_2D, texture1);  // bind it, so it now is what we are looking at
	if(glGetError() != GL_NO_ERROR) printf("Oh bugger, Model graphic init failed\n");
	// set up some paramaters
	    // Set our texture parameters
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); 	// Set texture wrapping to GL_REPEAT
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	// Set texture filtering
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	
	// now put the image in there...might be tricky
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
	glBindTexture(GL_TEXTURE_2D, 0);  // Unbind texture when done, so we won't accidentily mess up our texture.
}


CubeModel::~CubeModel()
{ 
		
}




bool CubeModel::Update(float deltaTime)
{
	//set up model view
	mScaleMatrix = glm::mat4(1.0f);

	mScaleMatrix = glm::scale(mScaleMatrix, Scales);
	MakeRotationMatrix();
	MakeTranslationMatrix();
	MakeModelMatrix();

	glUseProgram(this->programObject);

	glEnable(GL_DEPTH_TEST);
	// make the MVP 
	glm::mat4 MVP = Projection * View * Model;  // Remember order seems backwards
	GLuint MatrixID = glGetUniformLocation(programObject, "MVP");  //LOOK!!!!
	GLuint AmbID = glGetUniformLocation(programObject, "Ambient");

	float Amb[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glUniform4fv(AmbID, 1, &Amb[0]);

	// Send our transformation to the currently bound shader, 
	// in the "MVP" uniform
	glUniformMatrix4fv(MatrixID, 1, GL_FALSE, &MVP[0][0]);


	return true;
}

bool CubeModel::Draw()
{
	// Use the program object
	glBindBuffer(GL_ARRAY_BUFFER, vbo);


	glUseProgram(this->programObject);
	

	
	//load the vertex data
	glVertexAttribPointer(this->positionLoc,
		3,
		 // write 3 values
		GL_FLOAT,
		 // they are floats
		GL_FALSE,
		 // not normals
		5 * sizeof(GLfloat),
		//now many bytes till the next
		0 // where does it start
		);  // use 3 values, but add 5 each time to get to the next
	
	
		// Load the texture coordinate
		glVertexAttribPointer(this->texCoordLoc,
		2,
		GL_FLOAT,
		GL_FALSE,
		5 * sizeof(GLfloat),
		(GLfloat*)(3 * sizeof(GLfloat))
		);

	glEnableVertexAttribArray(this->positionLoc);
	glEnableVertexAttribArray(this->texCoordLoc);

	glBindTexture(GL_TEXTURE_2D, this->texture1);	
	glUniform1i(this->samplerLoc, 0);
	
	glDrawArrays(GL_TRIANGLES, 0, 36);
	if (glGetError() != GL_NO_ERROR) 
	{
		printf("Oh bugger CubeModel Draw error\n");
		return false;
	}
	return true;	
}

void CubeModel::AddPhysics(BulletPhysics bulletPhysics, btVector3 size)
{
	// The player collision box
	m_pShape = new btBoxShape(size);

	m_pTransform.setIdentity();
	m_pTransform.setOrigin(btVector3(GetPositon().x, GetPositon().y, GetPositon().z));

	btScalar mass(0.0f);

	//rigidbody is dynamic if and only if mass is non zero, otherwise static
	bool isDynamic = (mass != 0.f);

	btVector3 localInertia(0, 0, 0);
	if (isDynamic)
		m_pShape->calculateLocalInertia(mass, localInertia);

	//using motionstate is optional, it provides interpolation capabilities, and only synchronizes 'active' objects
	m_pMotionState = new btDefaultMotionState(m_pTransform);
	btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, m_pMotionState, m_pShape, localInertia);
	m_pBody = new btRigidBody(rbInfo);
	m_pBody->setCollisionFlags(m_pBody->getCollisionFlags() | btCollisionObject::CF_CUSTOM_MATERIAL_CALLBACK);

	//add the body to the dynamics world
	// Currently it does not get added
	bulletPhysics.AddRigidBody(m_pBody);
}

void CubeModel::InputHandler(Input*& input, BulletPhysics bulletPhysics)
{
}
