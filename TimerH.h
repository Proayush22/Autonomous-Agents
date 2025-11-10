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

class Timer
{
	public:
		Timer(); 
		float length;
		void StartTimer(float lifetime);
		void UpdateTimer();
		bool TimerDone();
};
