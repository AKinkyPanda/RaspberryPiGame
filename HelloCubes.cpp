/* Hello Cubes
code adapted from from OpenGL® ES 2.0 Programming Guide
and code snippets from RPI Forum to set up Dispmanx

Presented here for Block C as a basic Framework, Rendering method is sub optimal, please take note of that, You should impliment
your own render systems and shader managment systems when you understand the methods available, workshops will be run to discuss this

Initialises a Raspberry format EGL window for rendering and provides an example a simple shader system

Provides a skeletal framework for a processing loop
Provides input systems for mouse and keyboard (requires init to work)
(note...Linux key reads are unpredictable, if you find keys are not working use event0 or event 1 or event2.. etc
This is a known issue, we could fix with a listener on all events but other methods are being investigated)

Provides a simple Gui demonstrated on start up which allows resolution changes and info display
Provides Graphic file loading capability via MyFiles.h a wrapper class for stb_image
Provides access to a Physics Library (Bullet) but no examples of usage yet, workshops will be run
GLM is used as a standard maths library, you may use your own if you wish but why???

Recommended course..
Review ObjectModel base class, provide the functions stated
Review CubeModel as a standard object type.
Provide init update and draw routines

Review the Draw function here in HelloCubes which is the main processing loop...make it work


Project builds as Visual GDB (Raspberry), or Visual GDB (X11)
Also C++ for Linux Builds for Raspberry  or X11
Rpi4 is considered an X11 system, see the info on CMGT regarding setup of systems/

*/

#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <sys/time.h>

#include <EGL/egl.h>
#include <EGL/eglext.h>
//#include <GLES2/gl2.h>
#include "GLES3/gl3.h"

#include <vector>

#include "Headers/CubeModel.h"
#include "Headers/ShipModel.h"

#ifdef RASPBERRY
#include "bcm_host.h"
#endif

// Include GLM
//#include "glm/glm.hpp"
//#include "glm/gtc/matrix_transform.hpp"
#include <glm/gtc/type_ptr.hpp>

#include "Headers/Graphics.h"
#include "Headers/ObjectModel.h"
#include "Headers/MyShaders.h"


#include "Headers/Input.h"
#include "Headers/Camera.h"

#include <bullet/btBulletDynamicsCommon.h>

#include "Headers/BulletPhysics.h"

#include "Headers/imguiManager.h"
#include "Headers/LevelGenerator.h"

#include "Headers/stb_image.h"

using namespace glm;

// keeping some things in global space...because....Brian does it this way :D you should consider better ways....AKA, you should consider better ways...do I have to spell it out?
std::vector<ObjectModel*> MyObjects; // on the basis that every object is derived from ObjectModel, we keep a list of things to draw.
Graphics Graphics;  // create a 1 time instance of a graphics class in Global space

Target_State state;
Target_State* p_state = &state;

Input* TheInput; // nice pointer to a hardware key and mouse thread system... but..it can be flakey with some wireless keyboards

 // Camera
Camera myCamera(glm::vec3(MAZE_H / 2, 10.0f, MAZE_W / 2));
float lastX = p_state->width / 2.0f;
float lastY = p_state->height / 2.0f;
bool firstMouse = true;

void ProcessInputKeyboard(float deltatime);
void ProcessInputMouse();
unsigned int loadTexture(const char* path);

glm::vec3 lightPos(1.2f, 1.0f, 2.0f); // lighting

// Bullet
BulletPhysics bulletPhysics;
btAlignedObjectArray<btCollisionShape*> collisionShapes;

// ImGui
imguiManager ImGuiManager;

// Level Generator
LevelGenerator levelGen;

//enum class State { MENU, GAMEPLAY, QUIT, DEFAULT};

/*****************************************
Up date all objects shape stored in the MyObjects list

This is however not an optimal way to process objects
updating them, then doing their draw is inefficient
Consider ways to improve this
******************************************/

void Update(Target_State* p_state, float deltaTime)
{
    // Setup the viewport
    glViewport(0, 0, p_state->width, p_state->height);


    // Clear the color draw buffer
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Loops thjrough all of the objects in the scene
    for (size_t i = 0; i < MyObjects.size(); i++)
    {
        //MyObjects[i]->m_pBody->setUserPointer((void*)i);

        MyObjects[i]->SetView(myCamera.GetViewMatrix());
        // Should probably be calculated only once
        MyObjects[i]->SetProjection(glm::perspective(glm::radians(ZOOM), (float)p_state->width / (float)p_state->height, 0.1f, 100.0f));

        if (MyObjects[i]->GetObjectType() == ObjectType::ENEMY)
        {
            MyObjects[i]->targetX = MyObjects[0]->m_pBody->getWorldTransform().getOrigin().getX();
            MyObjects[i]->targetZ = MyObjects[0]->m_pBody->getWorldTransform().getOrigin().getZ();
        }

        //update the object, in this demo, we just up its position and transform data but you should consider logic
        MyObjects[i]->Update(deltaTime);

        // the draw routine is the responsbility of the object itself, thats not an ideal system, consider how to improve
        MyObjects[i]->Draw();
    }
}



// Our projects main  Game loop (could be put into a class, hint hint)
void  MainLoop(Target_State* esContext)
{
    MyFiles* Handler = new MyFiles();

    TheInput = new Input();
    TheInput->Init();

    ImGuiManager.Initialise();

    State gameState = State::MENU;

    bulletPhysics.InitializePhysics();

    // Make level, move to update later.
    //levelGen.Generate(Handler, Graphics, MyObjects, bulletPhysics);

    struct timeval t1, t2;
    struct timezone tz;
    float meow = 0.f;
    float deltatime;
    float totaltime = 0.0f;
    unsigned int frames = 0;
    bool stop = false;

    gettimeofday(&t1, &tz);

    bool loop = true;
    int Counter = 0;
    while (loop) // for a timed loop check the counter otherwise find another exit condition
    {
        gettimeofday(&t2, &tz);
        deltatime = (float)(t2.tv_sec - t1.tv_sec + (t2.tv_usec - t1.tv_usec) * 0.000001f);
        t1 = t2;

        ProcessInputKeyboard(deltatime);
        ProcessInputMouse();

        switch(gameState)
        {
        case State::MENU:
            // Setup the viewport
            glViewport(0, 0, p_state->width, p_state->height);

            // Clear the color draw buffer
            glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            break;

        case State::LOADING:
            glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            if (ImGuiManager.GetProgress() >= 0.8f)
            {
                levelGen.Generate(Handler, Graphics, MyObjects, bulletPhysics);
                ImGuiManager.IsLoaded();
            }

            break;

        case State::DEATH:
            // TODO: Here you will be able to switch characters after the first one dies.
            glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            break;

        case State::QUIT:
            loop = false;
            break;

        case State::GAMEPLAY:
            Update(esContext, deltatime);  // this is where the action happens
            levelGen.Update(deltatime, Handler, Graphics, MyObjects, bulletPhysics);

            myCamera.Update(MyObjects[0]->WorldPosition);
            MyObjects[0]->InputHandler(TheInput, bulletPhysics);

            glm::mat4 projection = glm::perspective(glm::radians(ZOOM), (float)p_state->width / (float)p_state->height, 0.1f, 100.0f);
            glm::mat4 view = myCamera.GetViewMatrix();

            bulletPhysics.Simulate(deltatime);

            bulletPhysics.SetDebugMatrices(view, projection);
            bulletPhysics.DebugDraw();

            break;
        }

        ImGuiManager.Update(deltatime, Graphics, gameState);
        ImGuiManager.Render();

        glFlush();
        eglSwapBuffers(esContext->display, esContext->surface);

        // report frame rate
        totaltime += deltatime;
        frames++;
        if (totaltime > 1.0f)
        {
            //printf("%4d frames rendered in %1.4f seconds -> FPS=%3.4f\n", frames, totaltime, frames / totaltime);  // uncomment to see frames
            totaltime -= 1.0f;
            frames = 0;
        }
    }

    ImGuiManager.Shutdown();
    bulletPhysics.ShutdownPhysics();
    //glDeleteVertexArrays(1, &cubeVAO);
    //glDeleteVertexArrays(1, &lightCubeVAO);
    //glDeleteBuffers(1, &VBO);
}


//Program Entry

int main(int argc, char* argv[])
{
    MyFiles* Handler = new MyFiles(); // here have a nice file handler
    Graphics.GetDisplay();
    Graphics.esInitContext(p_state);


    Graphics.init_ogl(p_state, 1024, 768, 1024, 768); // this is the window size we set , you can set it to anything, the 3rd and 4th params are for older pis'
    Graphics.GetRes(Graphics.ResolutionX, Graphics.ResolutionY);

    ObjectData object_data;  // create a single instance of object_data to initially draw all objects with the same data.

    p_state->object_data = &object_data; // this is....inefficient... an expansion of the old hello triangle demo's consider reworking it.



    // now go do the Game loop	
    MainLoop(p_state);

    // here we should do a graceful exit	
    // I said graceful.....
}

void ProcessInputKeyboard(float deltatime)
{
    if (TheInput->key_is_pressed(XK_Q))
        myCamera.MovementKeyboard(FORWARD, deltatime);
    if (TheInput->key_is_pressed(XK_E))
        myCamera.MovementKeyboard(BACKWARD, deltatime);
    if (TheInput->key_is_pressed(XK_A))
        myCamera.MovementKeyboard(LEFT, deltatime);
    if (TheInput->key_is_pressed(XK_D))
        myCamera.MovementKeyboard(RIGHT, deltatime);
    if (TheInput->key_is_pressed(XK_W))
        myCamera.MovementKeyboard(UP, deltatime);
    if (TheInput->key_is_pressed(XK_S))
        myCamera.MovementKeyboard(DOWN, deltatime);
    if (TheInput->key_is_pressed(XK_Z))
        bulletPhysics.ToggleDebugWireframe();// toggle wireframe debug drawing
	if (TheInput->key_is_pressed(XK_X))
        bulletPhysics.ToggleDebugAABB();// toggle AABB debug drawing
}

void ProcessInputMouse()
{
    float xpos = static_cast<float>(TheInput->TheMouse.PositionX);
    float ypos = static_cast<float>(TheInput->TheMouse.PositionY);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    myCamera.MovementMouse(xoffset, yoffset);
}

// from www.learnopengl.com
unsigned int loadTexture(char const* path)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char* data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}