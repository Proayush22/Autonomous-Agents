#pragma once
#include "raylib.h"
#include "raymath.h"
#include "BanditH.h"
#include <iostream>
#include <time.h>
#include "TimerH.h"
#include "raylib.h"
#include "GlobalVariables.h"
#include "raymath.h"
#include <stdlib.h>
#include <stdio.h>
#include <vector>
using namespace std;

class Bomb
{
	//Vector2 acceleration = { 0,0 };
	//float maxspeed = 2.0;
	//float maxforce = .01;
	int animFrames = 0;
	Image imScarfyAnim = LoadImageAnim("resources/scarfy_run.gif", &animFrames);

public:
	Texture2D texScarfyAnim = LoadTextureFromImage(imScarfyAnim);
	unsigned int nextFrameDataOffset = 0;  // Current byte offset to next frame in image.data

	int currentAnimFrame = 0;       // Current animation frame to load and draw
	int frameDelay = 8;             // Frame delay to switch between animation frames
	int frameCounter = 0;           // General frames counter


	Bomb( Bandit* b, float x, float y);
	Bomb(); 
	Vector2 velocity = { 0,0 };
	Vector2 position = { 0,0 };
	Bandit bandit;
	Timer blowUps;
	int count = 0;
	
	//vector<Bandit*> list;

	float maxSpeed = 2.0; 

	//Bandit*& target; 
	
	//Vector2 acceleration = { 0,0 };

	//float maxforce = .01;
	//float rotation = 0;
	//int foodEaten = 0;
	//float seekingRadius = 10;
	
	void seekTarget();
	void blowUp();
	void killPlayer();

};