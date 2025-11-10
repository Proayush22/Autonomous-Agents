#pragma once
#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include <time.h>
#include "raylib.h"
#include "raymath.h"
#include <stdlib.h>
#include <stdio.h>
#include <vector>
using namespace std;
//class timer;
//class Bomber;


//    Ayush's Agent


class Bandit
{
	//Vector2 acceleration = { 0,0 };
	//float maxspeed = 2.0;
	//float maxforce = .01;

	
	float maxspeed = 0.025;
	float wanderTimer = 4.0f;
	//float foodcooldown = 3.0f;
	
public:
	Bandit();
	bool winner = false;
	int mutations = 0;
	float maxforce = .00009;
	Texture2D cookieM = LoadTexture("resources/cookiemonster.png");
	Vector2 velocity = { 0, 0 };
	Vector2 acceleration = { 0, 0 };
	float rotation = 0.0f;
	Vector2 location = { (float)GetRandomValue(100, 1620), (float)GetRandomValue(100, 780) };
	Vector2 wanderPoint = { (float)GetRandomValue(100, 1620), (float)GetRandomValue(100, 780) };
	Vector2 currentFoodTarget;
	bool seeking = false;
	int trans = 50;

	Color color = Color{ 30, 240, 30, (unsigned char) trans };
	//MAKE THIS COLOR WHAT U WANT
	float currentTime = GetTime();
	float remainingTime = 0.0f;
	float endTime = currentTime + wanderTimer;
	float foodcooldown = 3.0f;

	float remainingCooldown = 3.0f;
	float endCooldown = currentTime + foodcooldown;

	//Color darkblue = Color{ 15, 15, (unsigned char)blue, (unsigned char)trans };
	//Color color = Color{ 30, 30, 255, 90 };
	int foodEaten = 0;
	float detect = 50.0f;
	float pick = 100.0f;
	void seek(Vector2 target);
	Vector2 wander();
	bool inRadius(Vector2 target, float radius);
	void steal_food();
	//void draw(Bandit monster, Texture2D cookieM);

};