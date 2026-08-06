#pragma once
#include <SDL\SDL.h>
#include <GL/glew.h>
#include "Display.h" 
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "transform.h"
#include "Camera.h"
#include "obj_loader.h"
#include <windows.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>

enum class GameState{PLAY, EXIT};

class MainGame
{
public:
	MainGame();
	~MainGame();
	void linkADS();

	void run();

	Camera myCamera2;

private:

	void initSystems();
	void processInput();
	void gameLoop();
	void drawGame();
	void drawGame2();
	void drawGame3();

	Display _gameDisplay;
	GameState _gameState;
	Mesh mesh;
	Mesh mesh1;
	Mesh mesh2;
	Mesh mesh3;
	Mesh mesh4;

	Camera myCamera;
	Texture texture; 
	Texture texture2; 
	Texture texture3; 

	Shader shader;
	Shader ADS;
	Transform transform;
	Transform transform2;
	Transform transform3;

	float counter;
	float counter1;
	float counter2;
	float counter3;
	float counter4;
	float counter5;
	float counter6;

	float counter7;
	float counter8;
	float counter9;
	bool canGrow;
	bool canMove;
};

