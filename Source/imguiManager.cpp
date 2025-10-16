#include "imguiManager.h"

#include <X11/Xlib.h>
#include <chrono>
#include <thread>

#include "Graphics.h"
#include "Input.h"
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_opengl3.h"

imguiManager::imguiManager()
{
}

void imguiManager::Initialise()
{
    // imgui setup
    const char* glsl_version = "#version 100";
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplOpenGL3_Init(glsl_version);

    // position the window
    ImGui::SetNextWindowPos(ImVec2(200, 200));
    ImGui::SetNextWindowSize(ImVec2(400, 200));

    InitialiseRandomNames();
    SetRandomName();
}

// The mouse and keyboard recognition code has been taken from this forum: http://www.scratchpadgames.net/forums/showthread.php?tid=407&pid=1144&highlight=ImGUI#pid1144

void imguiManager::Update(float deltatime, Graphics Graphics, State &gameState)
{
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(SCRWIDTH, SCRHEIGHT);
    io.DeltaTime = deltatime;

    if (first)
    {
        io.Fonts->AddFontFromFileTTF("../../../Resources/Fonts/Oswald-Regular.ttf", 20.0f);
        io.Fonts->Build();
        first = false;
    }

    Window window_returned; // we don't really care too much about this as we should only have 1 window

    int root_x;
    int root_y;
    int win_x;
    int win_y;
    uint mask_return;
    bool result = XQueryPointer(
        Graphics.x_display,
        Graphics.win,
        &window_returned,
        &window_returned,

        &root_x,
        &root_y,
        &win_x,
        &win_y,
        &mask_return);

    io.MousePos = ImVec2(root_x, root_y);
    io.MouseDown[0] = mask_return & (1 << 8); // left
    io.MouseDown[1] = mask_return & (1 << 10); // right

    //Make the window not editable
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize;

    switch(gameState)
    {
    case State::MENU:
        // get on with the text/windows
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame(); // do this at the start of any frame

    	// make sure you begin by naming the window
        ImGui::Begin("Menu"); // begin starts the window up and provides the name for it, you can fill in all manner of content from this point on and when done use end to close the content
        // send text or buttons or sliders or whatever
        if (ImGui::Button("START GAME"))
            gameState = State::LOADING;
        // end
        ImGui::End();
        break;
    case State::LOADING:
        // Mostly inspired by Tycho's implementation of a progress bar
        // get on with the text/windows
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame(); // do this at the start of any frame
        
        // position the window
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(1024, 768));

        ImGui::Begin("Loading", NULL, flags);

        ImGui::SameLine(140);
        ImGui::Text("Loading Game...");
        ImGui::NewLine();

        ImGui::SameLine(140);
        ImGui::ProgressBar(progress, ImVec2(0.0f, 0.0f));

        if (progress < 1.0f)
        {
            progress += (0.016f / 2);
        }

        if (progress >= 1.0f && loaded)
            gameState = State::GAMEPLAY;

        ImGui::End();
        break;
    case State::GAMEPLAY:
        // get on with the text/windows
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame(); // do this at the start of any frame

        // make sure you begin by naming the window
        ImGui::Begin("Game"); // begin starts the window up and provides the name for it, you can fill in all manner of content from this point on and when done use end to close the content
        // send text or buttons or sliders or whatver
        ImGui::Text("Character Name: ");
        ImGui::Text(FirstName);
        ImGui::SameLine();
        ImGui::Text(LastName);

        if (ImGui::Button("DIE"))
            gameState = State::DEATH;
        // end
        ImGui::End();
        break;
    case State::DEATH:
        // get on with the text/windows
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame(); // do this at the start of any frame

        // make sure you begin by naming the window
        ImGui::Begin("YOU DIED"); // begin starts the window up and provides the name for it, you can fill in all manner of content from this point on and when done use end to close the content
        // send text or buttons or sliders or whatver
        ImGui::Text("You killed: ");
        ImGui::SameLine();
        ImGui::Text("NOT IMPLEMENTED. enemies.");

        ImGui::Text("You passed: ");
        ImGui::SameLine();
        ImGui::Text("NOT IMPLEMENTED. levels.");

        // TODO: Here you will be able to switch characters after the first one dies.
        if (ImGui::Button("END GAME"))
            gameState = State::QUIT;
        // end
        ImGui::End();
        break;
    }
}

void imguiManager::Render()
{
    // now render it somewhere in your main loop, ideally after you render all your other content.
    ImGui::Render();
    // and finally render to the GPU
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void imguiManager::InitialiseRandomNames()
{
    fName.push_back("Brian");
    fName.push_back("Milton");
    fName.push_back("Joe");
    fName.push_back("Peter");
    fName.push_back("Stephen");

    lName.push_back("Mama");
    lName.push_back("Jordan");
    lName.push_back("Brady");
    lName.push_back("Swanson");
    lName.push_back("King");
}

void imguiManager::SetRandomName()
{
    srand(time(0));
    int rName = 0;

    rName = rand() % fName.size();

    switch(rName)
    {
    case 0:
        FirstName = fName[0];
        break;
    case 1:
        FirstName = fName[1];
        break;
    case 2:
        FirstName = fName[2];
        break;
    case 3:
        FirstName = fName[3];
        break;
    case 4:
        FirstName = fName[4];
        break;
    }

    rName = rand() % fName.size();

    switch (rName)
    {
    case 0:
        LastName = lName[0];
        break;
    case 1:
        LastName = lName[1];
        break;
    case 2:
        LastName = lName[2];
        break;
    case 3:
        LastName = lName[3];
        break;
    case 4:
        LastName = lName[4];
        break;
    }
}

void imguiManager::IsLoaded()
{
    loaded = true;
    progress = 1.0f;
}

float imguiManager::GetProgress() const
{
    return progress;
}

void imguiManager::Shutdown()
{
    fName.clear();
    lName.clear();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui::DestroyContext();
}