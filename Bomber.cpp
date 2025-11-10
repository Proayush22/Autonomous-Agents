#include "BomberH.h"


Bomber::Bomber()
{
	startTimer();
	wanderTimer.StartTimer(0.1); 
	float x = GetRandomValue(100, 1620);
	float y = GetRandomValue(100, 780);
	position = { x,y };
}
void Bomber::seek(Vector2 target)
{
	Vector2 desired = Vector2Subtract(target, position);

	desired = Vector2Normalize(desired);

	desired = Vector2Scale(desired, maxspeed);

	Vector2 steer = Vector2Subtract(desired, velocity);
	steer = Vector2ClampValue(steer, 0.0, maxforce);
	acceleration = steer;
	velocity = Vector2Add(velocity, acceleration);
	velocity = Vector2ClampValue(velocity, 0, maxspeed);
	position = Vector2Add(position, velocity);
}
void Bomber::throw_bomb(vector<Bandit>& list)
{
	//wanderTimer.UpdateTimer(); 
	if (bombCooldown.TimerDone())
	{
		float length = numeric_limits<float>::max();
		Bandit* target;
		for (auto i = list.begin(); i != list.end(); ++i)
		{
			Bandit b = *i;
			if (length > Vector2Length(Vector2Subtract(this->position,  b.location)))
			{
				length = Vector2Length(Vector2Subtract(this->position, b.location));
				target = &*i;
				
			}
		}

		

		currentBomb = Bomb(target, position.x, position.y); 
		Bandit b = *target; 

		int x = b.location.x;
		int y = b.location.y;
	//	DrawCircle(x, y, 10, BLACK);


		/*Texture2D bomb = LoadTexture("bomb.jfif");
		Rectangle normal = { 0,0,(float)bomb.width, (float)bomb.height };
		Rectangle scaled = { target.position.x,target.position.y,(float)bomb.width, (float)bomb.height };

		Vector2 orgin = { (float)bomb.width / 2, (float)bomb.height / 2 };

		DrawTexturePro(bomb, normal, scaled, orgin, 0, WHITE);*/




		startTimer();
	}
	if (&currentBomb != nullptr && !currentBomb.blowUps.TimerDone())
		currentBomb.seekTarget(); 

}
void Bomber::removeFood(float food)
{
	foodEaten -= food; 
}
/*
void Bomber::throw_bomb(float list)
{
	
	cout << "Bomb Cooldown " <<  bombCooldown.length;
	if (bombCooldown.TimerDone())
	{
		/*	float length = numeric_limits<float>::max();
			Bandit target;
			for (auto i = list.begin(); i != list.end(); ++i)
			{
				Bandit b = **i;
				if (length > Vector2Length(Vector2Subtract(this->position, b.position)))
				{
					length = Vector2Length(Vector2Subtract(this->position, b.position));
					target = b;
				}
			}

		//Texture2D bomb = LoadTexture("ship.jpg");
	//	Rectangle normal = { 0,0,(float)bomb.width, (float)bomb.height };
	//	Rectangle scaled = { 0,0,(float)bomb.width, (float)bomb.height };

	//	Vector2 orgin = { (float)bomb.width / 2, (float)bomb.height / 2 };

	//	DrawTexturePro(bomb, normal, scaled, orgin, 0, WHITE);
		int x = GetRandomValue(100, 300);
		int y = GetRandomValue(100, 300);
	DrawCircle(x, y, 10, BLACK); 




		startTimer();
	}
	//DrawCircle(x, y, 10, BLACK);
}*/
void Bomber::startTimer()
{
	//Timer time = { 0 };
	//cout << "Timer Started"; 
	bombCooldown.StartTimer(8);
}
void Bomber::wander()
{
	seek(randomWanderingpoint);
	//cout << wanderTimer.length << " time of wander"; 
	if (wanderTimer.TimerDone())
	{
		//cout << "Wander timer done "; 
		float xx = GetRandomValue(100, 1620);
		float y = GetRandomValue(100, 680);
		randomWanderingpoint = { xx,y };
		//seek(randomPoint); 
		wanderTimer.StartTimer(5); 
	}
}