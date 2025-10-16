#pragma once
#include <vector>

enum class State { MENU, LOADING, GAMEPLAY, DEATH, QUIT};
class Graphics;

class imguiManager
{
	std::vector<const char*> fName;
	std::vector<const char*> lName;
	const char* FirstName;
	const char* LastName;
	bool first = true;
	bool loaded = false;

	float progress = 0.0f;

public:
	imguiManager();

	void Initialise();

	void Update(float deltatime, Graphics Graphics, State &gameState);
	void Render();

	void InitialiseRandomNames();
	void SetRandomName();

	void IsLoaded();
	float GetProgress() const;

	void Shutdown();
};
