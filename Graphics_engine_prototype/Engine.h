#pragma once

#include "SceneManager.h"
#include "Renderer.h"
#include "Camera.h"
class Engine {
private:
	int RenderCounter = 0;

public:
	Camera camera;
	SceneManager sceneManager;
	Renderer renderer;

	//InputManager inputManager;
	//ResourceManager resourceManager;
	

public:
	Engine();
	void Initialize();
	void Render(HWND hwnd);

	void Run(HWND hwnd);
	/*
	void Update(); // Input, update physics
	
	void Close();
	*/


};


