#include "MainGame.h"
#include "Camera.h"
#include <iostream>
#include <string>
#include <windows.h>
#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>


MainGame::MainGame()
{
	_gameState = GameState::PLAY;
	Display* _gameDisplay = new Display(); //new display
}

MainGame::~MainGame()
{
}

void MainGame::run()
{
	initSystems(); 
	gameLoop();
}

void MainGame::linkADS()
{
	// Define the light position
	glm::vec3 lightPos(20.0f, 20.0f, 20.0f);

	// Define the light color (white light)
	glm::vec3 lightColor(1.0f, 1.0f, 1.0f);

	// Define the object color (red object in this case)
	glm::vec3 objectColor(1.0f, 0.0f, 0.0f);

	// Set the light position uniform in your shader
	ADS.setVec3("lightPos", lightPos);

	// Set the light color uniform in your shader
	ADS.setVec3("lightColor", lightColor);

	// Set the object color uniform in your shader
	ADS.setVec3("objectColor", objectColor);

	glm::mat4 modelMatrix = transform.GetModel();

	// Set the model matrix uniform in your shader
	ADS.setMat4("model", modelMatrix);

}

void MainGame::initSystems()
{

	_gameDisplay.initDisplay(); 
	//mesh1.init(vertices, sizeof(vertices) / sizeof(vertices[0]), indices, sizeof(indices) / sizeof(indices[0])); //size calcuated by number of bytes of an array / no bytes of one element
	mesh2.loadModel("..\\res\\Project Name.obj");
	mesh3.loadModel("..\\res\\Untitled 2.obj");
	mesh4.loadModel("..\\res\\Model.obj");
	
	texture3.init("..\\res\\images_19.jpg"); //stand in texture
	texture.init("..\\res\\images_18.jpg");
	texture2.init("..\\res\\Untitled_2_default_BaseColor.png");
	/*texture3.init("..\\res\\internal_ground_ao_texture.jpg");*/

	shader.init("..\\res\\shader.vert", "..\\res\\shader.frag"); //new shader
	ADS.init("..\\res\\ADS.vert", "..\\res\\ADS.frag"); //new shader

	//myCamera.initCamera(glm::vec3(0, 0, -30), 70.0f, (float)_gameDisplay.getWidth()/_gameDisplay.getHeight(), 0.01f, 1000.0f);
	counter = 0.0f;
	counter1 = 0.0f;
	counter2 = 0.0f;
	counter3 = 0.0f;
	counter4 = 0.0f;
	counter5 = 0.0f;
	counter6 = 0.0f;

	counter7 = 0.0f;
	counter8 = 0.0f;
	counter9 = 0.0f;
	canGrow = true;
	canMove = true;
	
}

void MainGame::gameLoop()
{
	while (_gameState != GameState::EXIT)
	{
		processInput();
		drawGame();
		drawGame2();
		drawGame3();

		_gameDisplay.swapBuffer();

		myCamera.initCamera(glm::vec3(0, 0, 0), 70.0f, (float)_gameDisplay.getWidth() / _gameDisplay.getHeight(), 0.01f, 1000.0f);
		
		myCamera.MoveForward(counter);
		myCamera.MoveLeft(counter1);
		myCamera.MoveBack(counter2);
		myCamera.MoveRight(counter3);
		myCamera.MoveUp(counter4);
		myCamera.MoveDown(counter5);
		myCamera.RotateY(counter6);
		
		if ((GetAsyncKeyState('W') & 0x8000))
		{
			counter = counter - 0.1;
		}
		if ((GetAsyncKeyState('A') & 0x8000))
		{
			counter1 = counter1 - 0.1;
		}
		if ((GetAsyncKeyState('S') & 0x8000))
		{
			counter2 = counter2 + 0.1;
		}
		if ((GetAsyncKeyState('D') & 0x8000))
		{
			counter3 = counter3 - 0.1;
		}
		//move up
		if ((GetAsyncKeyState(0x26) & 0x8000))
		{
			counter4 = counter4 + 0.01;
		}
		//move down
		if ((GetAsyncKeyState(0x28) & 0x8000) && counter5 > -3)
		{
			counter5 = counter5 + 0.01;
		}
		//turn right
		if ((GetAsyncKeyState(0x27) & 0x8000))
		{
			counter6 = counter6 - 0.001;
		}
		//turn left
		if ((GetAsyncKeyState(0x25) & 0x8000))
		{
			counter6 = counter6 + 0.001;
		}

		if (counter7 <=30 && canMove == true)
		{
			counter7 = counter7 + 0.01f;
		}
		if (counter7 >=30)
		{
			canMove = false;
		}
		if (counter7 >= -7 && canMove == false)
		{
			counter7 = counter7 - 0.01f;
		}
		if (counter7 <=-5)
		{
			canMove = true;
		}

		if (counter8 <= 0.01 && canGrow == true)
		{
			counter8 = counter8 + 0.000001f;
		}
		if (counter8 >= 0.01)
		{
			canGrow = false;
		}
		if (counter8 >= 0 && canGrow == false)
		{
			counter8 = counter8 - 0.000001f;
		}
		if (counter8 <= 0)
		{
			canGrow = true;
		}

		counter9 = counter9 + 0.001f;
	}
}

void MainGame::processInput()
{
	SDL_Event evnt;

	while(SDL_PollEvent(&evnt)) //get and process events
	{
		switch (evnt.type)
		{
			case SDL_QUIT:
				_gameState = GameState::EXIT;
				break;
		}
	}
	
}


void MainGame::drawGame()
{
	_gameDisplay.clearDisplay(0.0f, 0.0f, 0.0f, 1.0f);

	transform.SetPos(glm::vec3(15, -9, counter7));
	transform.SetRot(glm::vec3(0, -33, 0));
	transform.SetScale(glm::vec3(0.01, 0.01, 0.01));

	ADS.Bind();
	linkADS();
	ADS.Update(transform, myCamera);
	shader.Bind();
	shader.Update(transform, myCamera);
	texture.Bind(0);
	texture.Bind(1);
	mesh2.draw();
	/*mesh3.draw();*/
	glEnableClientState(GL_COLOR_ARRAY); 
	glEnd();
} 

void MainGame::drawGame2()
{
	/*_gameDisplay.clearDisplay(0.0f, 0.0f, 0.0f, 1.0f);*/

	transform2.SetPos(glm::vec3(0, -10, 10));
	transform2.SetRot(glm::vec3(0.0, 0.0, 0.0));
	transform2.SetScale(glm::vec3(counter8, 0.01, 0.01));

	ADS.Bind();
	linkADS();
	ADS.Update(transform2, myCamera);
	shader.Bind();
	shader.Update(transform2, myCamera);
	texture2.Bind(0);
	mesh3.draw();
	glEnableClientState(GL_COLOR_ARRAY);
	glEnd();
}

void MainGame::drawGame3()
{
	/*_gameDisplay.clearDisplay(0.0f, 0.0f, 0.0f, 1.0f);*/

	transform3.SetPos(glm::vec3(11, -9, 3));
	transform3.SetRot(glm::vec3(0, -33, counter9));
	transform3.SetScale(glm::vec3(1, 1, 1));

	ADS.Bind();
	linkADS();
	ADS.Update(transform3, myCamera);
	shader.Bind();
	shader.Update(transform3, myCamera);
	texture3.Bind(0);
	mesh4.draw();
	glEnableClientState(GL_COLOR_ARRAY);
	glEnd();
}


