#include "BanditH.h"

#include "GlobalVariables.h" 
Bandit::Bandit()
{

}


/*void Bandit::draw(Bandit monster)
{
	seek(monster.wander());
	monster.rotation = atan2(monster.velocity.y, monster.velocity.x) * RAD2DEG;
	Rectangle source = { 0, 0, 60, 60 };
	Rectangle dest = { monster.location.x, monster.location.y, 60, 60 };

	DrawCircleLines(position.x, position.y, 105.0f, RED);
//	DrawTexturePro(cookieM, source, dest, { dest.width / 2, dest.height / 2 }, monster.rotation, WHITE);


}*/

void Bandit::seek(Vector2 target)
{
	Vector2 desired = Vector2Subtract(target, location);

	desired = Vector2Normalize(desired);

	desired = Vector2Scale(desired, maxspeed);

	Vector2 steer = Vector2Subtract(desired, velocity);
	steer = Vector2ClampValue(steer, 0.0, maxforce);
	acceleration = steer;
	velocity = Vector2Add(velocity, acceleration);
	velocity = Vector2ClampValue(velocity, 0, maxspeed);
	location = Vector2Add(location, velocity);
}

Vector2 Bandit::wander()
{
	remainingTime = endTime - GetTime();
	if (remainingTime < 1.0f)
	{
		wanderPoint = { (float)GetRandomValue(20, 1620), (float)GetRandomValue(20, 680) };
		endTime = GetTime() + wanderTimer;
		remainingTime = wanderTimer;
	}

	return wanderPoint;
}

bool Bandit::inRadius(Vector2 target, float radius)
{
	float distance = Vector2Distance(location, target);
	if (distance < radius)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void Bandit::steal_food()
{
	remainingCooldown = remainingCooldown - GetTime();

	for (auto& it : bomberAgents)
	{
		//Bomber bomb = it; 
		if (inRadius(it.position, pick) && remainingCooldown < 1.0f)
		{
			int halfFoodEaten = it.foodEaten / 2; 
			it.removeFood(halfFoodEaten); 
			foodEaten += halfFoodEaten; 

			cout << "FOOD STOLEN!JFOAFJRGMAROEGAEG"; 
		

			/*blue = blue + 50;
			trans += 5;
			darkblue = Color{ 15, 15, (unsigned char)blue, (unsigned char)trans };*/

			endCooldown = GetTime() + foodcooldown;
			remainingCooldown = foodcooldown;

		}
	}
}