#include "BomberH.h"
#include "GlobalVariables.h"
#include <algorithm>

Bomb::Bomb(Bandit* b, float x, float y)
{
	if (b != nullptr)
	{
		bandit = *b; 
		//list = l; 
		position = { x,y }; 
		blowUps.StartTimer(3);
		seekTarget();
	}
}
Bomb::Bomb()
{
	blowUps.StartTimer(0.01);
}
void Bomb::killPlayer()
{
	for (auto its = banditAgents.begin(); its != banditAgents.end(); )
	{
		Bandit b = *its; 
		if (40 > Vector2Length(Vector2Subtract(position, b.location)))
		{
			its = banditAgents.erase(its);
		}
		else
			its++; 

	}
	
	//delete this; 

}

void Bomb::blowUp()
{

}
void Bomb::seekTarget()
{
	blowUps.UpdateTimer();
	if (blowUps.TimerDone())
	{
		DrawCircle(position.x + 1, position.y + 1, 5, RED);
		DrawCircle(position.x -1, position.y - 1, 5, YELLOW);
		DrawCircle(position.x, position.y, 5, RED);
		DrawCircle(position.x - 2, position.y + 1, 5, ORANGE);
		DrawCircle(position.x + 1, position.y - 1, 5, YELLOW);
		DrawCircle(position.x - 1, position.y + 1, 5, ORANGE);

		killPlayer(); 
	}
	else
	{
		//Bandit temp = *bandit;
		Vector2 targets = { bandit.location.x, bandit.location.y};
		Vector2 desired = Vector2Subtract(targets, position);

		desired = Vector2Normalize(desired);

		desired = Vector2Scale(desired, maxSpeed);

		Vector2 steer = Vector2Subtract(desired, velocity);
		//steer = Vector2ClampValue(steer, 0.0, maxforce);
		//acceleration = steer;
		velocity = Vector2Add(velocity, steer);
		velocity = Vector2ClampValue(velocity, 0.5f, maxSpeed);
		position = Vector2Add(position, velocity);
		if (count % 10 == 0)
			DrawCircle(position.x, position.y, 15, RED);
		count++;
		DrawCircle(position.x, position.y, 10, BLACK); 
		
	}

}