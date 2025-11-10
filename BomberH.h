#pragma once
#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include <time.h>
#include "raylib.h"
#include "raymath.h"
#include <stdlib.h>
//#include "BombH.h"
#include <stdio.h>
#include <vector>
#include "TimerH.h"
#include "BanditH.h"
using namespace std;

//   Aadya's Agent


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

	Bomb(Bandit* b, float x, float y);
	Bomb();
	Vector2 velocity = { 0,0 };
	Vector2 position = { 0,0 };
	Bandit bandit;
	Timer blowUps;

	//vector<Bandit*> list;

	float maxSpeed = 2.0;
	int count = 0;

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

class Bomber
{
	
	//Timer bombCooldown = { 0 }; 

public:
	Bomber();
	bool winner = false;
	int mutations = 0;
	Texture2D cookieM = LoadTexture("resources/elmo.png");
	Vector2 velocity = { 0,0 };
	Vector2 acceleration = { 0,0};
	Bomb currentBomb;
	float maxspeed = 0.02;
	Texture2D bomb;
	bool seeking = false; 
	float maxforce = .00007;
	Vector2 position = { 0,0 };
	Vector2 randomWanderingpoint; 
	Vector2 currentFoodTarget; 
	int trans = 50;
	Color color = Color{ 30, 240, 30, (unsigned char) trans };
	//MAKE THIS COLOR WHAT U WANT
	Timer bombCooldown = Timer();
	Timer wanderTimer; 
	float rotation = 0;
	int foodEaten = 0;
	float seekingRadius = 100;
	void seek(Vector2 target);
	void throw_bomb(vector<Bandit>& list);
	//void throw_bomb(float list);
	void removeFood(float food); 
	void startTimer();
	void wander(); 
};


