#include "raylib.h"
#include "raymath.h"
#include "BomberH.h"
#include <iostream>
#include "GlobalVariables.h"
#include <algorithm>



using namespace std;

vector<Vector2> food; 
Timer roundReset;
vector<Bandit> banditAgents; 
vector<Bomber> bomberAgents; 
const float roundRunTime = 20;

float winnerEffectEnd;
float winnerEffectRemaining;
//draws food and resets round
void checkMutations()
{
    for (auto& it : bomberAgents)
    {
        for (auto& its : banditAgents)
        {
            if(its.inRadius(it.position, 75))
            {
                //mutate
                //swap radiuses 
                //change color to green                 

				int random = GetRandomValue(1, (10 * (it.mutations + 1)));
				int odds = 5;
                if (random < odds) {
                    it.cookieM = LoadTexture("resources/trans.png");
                    its.cookieM = LoadTexture("resources/trans.png");

                    auto temp = it.seekingRadius;
                    auto tempf = it.maxforce;
                    it.seekingRadius = its.detect;
                    it.maxforce = its.maxforce;
                    its.detect = temp;
                    its.maxforce = tempf;
                }
                it.trans += 15;
                its.trans += 15;

                it.mutations++;
                its.mutations++;


            }
        }
    }
}
void buffPlayers()
{
    struct mostFood
    {
        int foodEaten;
        Bandit* bandit;
        Bomber* bomber;
		bool isBandit;
    };
    vector<mostFood> players;
	for (auto& it : banditAgents)
	{
		mostFood temp;
		temp.foodEaten = it.foodEaten;
		temp.bandit = &it;
        temp.isBandit = true;
		players.push_back(temp);
	}
	for (auto& it : bomberAgents)
	{
		mostFood temp;
		temp.foodEaten = it.foodEaten;
		temp.bomber = &it;
        temp.isBandit = false;
        players.push_back(temp);
	}
    sort(players.begin(), players.end(), [](const mostFood& a, const mostFood& b) {
        return a.foodEaten > b.foodEaten; // Sort in descending order
    });

	for (int i = 0; i < 4; i++)
	{
		if (players[i].isBandit)
		{
			players[i].bandit->detect += ((4-i) * 10) ;
			players[i].bandit->winner = true;   
		}
		else if (!players[i].isBandit)
		{
			players[i].bomber->maxforce += ((4 - i) * .000035);
			players[i]. bomber->winner = true;
		}

	}

    if (!players.empty())
    {
        mostFood& lastPlayer = players.back();  // The last player in the sorted list

        // Check if the last player is a Bandit or Bomber and remove accordingly
        if (lastPlayer.isBandit && lastPlayer.bandit != nullptr)
        {
            // Find the last bandit in banditAgents and remove it
            auto it = std::find_if(banditAgents.begin(), banditAgents.end(), [&](Bandit& b) {
                return &b == lastPlayer.bandit;
                });
            if (it != banditAgents.end())
            {
                banditAgents.erase(it);  // Remove the last bandit
            }
        }
        else if (!lastPlayer.isBandit && lastPlayer.bomber != nullptr)
        {
            // Find the last bomber in bomberAgents and remove it
            auto it = std::find_if(bomberAgents.begin(), bomberAgents.end(), [&](Bomber& b) {
                return &b == lastPlayer.bomber;
                });
            if (it != bomberAgents.end())
            {
                bomberAgents.erase(it);  // Remove the last bomber
            }
        }
        
    }
	winnerEffectEnd = GetTime() + 5.0f;    
    
    //make union 
    //top 4 players get buffs to radius/speed 
    //last player gets deleted!! 
}
void drawFood()
{
    food.clear(); 
    for (int x = 0; x < 50; x++)
    {
        
        int xx = GetRandomValue(100, 1620);
        int y = GetRandomValue(100, 780);
        Vector2 Foodposition = { xx,y };
        food.push_back(Foodposition); 
    }
    roundReset.StartTimer(roundRunTime);
}
int main(void)
{
    InitWindow(1720, 880, "Cookie Monsters Domain");
    SetTargetFPS(60);
    int count = 0;
    Vector2 positions = { 100,100 }; 

    Texture2D cookie = LoadTexture("resources/cookie.png");

    //bandits
    Bandit ban1;
    Bandit ban2;
    Bandit ban3;
    Bandit ban4;
    Bandit ban5;
  
    //bombers
    Bomber b1;
    Bomber b2;
    Bomber b3; 
    Bomber b4;
    Bomber b5; 

   // Bomb b = Bomb(&ban1); 

   // Bandit* bannn = ban1*;
    //ayush time code cuz he hates me and didn't use my timer class :(

    //global variable
    banditAgents = { ban1,ban2,ban3,ban4,ban5 };

   
   

    bomberAgents = { b1, b2, b3, b4, b5 };


	Rectangle source = { 0, 0, 60, 60 };
  //  Timer roundReset;
  // 

    drawFood();   //draws food
   // roundReset.StartTimer(20); 
    

    //Texture2D player = LoadTexture("cake.png");



    while (!WindowShouldClose())
    {
        
       

        BeginDrawing();
        ClearBackground(WHITE);


        if (roundReset.TimerDone())  // resets round and what agents r looking for 
        {
            checkMutations();
            buffPlayers(); 
            for (auto& it : bomberAgents)
                it.seeking = false; 
            drawFood();
            
        }
       // b1.wander();
     //   b1.wanderTimer.UpdateTimer();




     //   b1.throw_bomb(banditAgents); 
      //  b1.seek(positions); 

        for (auto& it : bomberAgents) 
        {
            if (&it != nullptr)
            {

                //Bomber b = it;
                cout << "BOMBS: Current Food: " << it.foodEaten << "\n";
                it.throw_bomb(banditAgents);
                it.bombCooldown.UpdateTimer(); 
                it.wanderTimer.UpdateTimer(); 
                int z = 0; 
       
                for (auto its = food.begin(); its != food.end(); )
                {
                    Vector2 hi = *its;

                    if (0 == Vector2Length(Vector2Subtract(it.currentFoodTarget, hi))) // has someone eaten their food?
                    {
                        z++; 
                    }
                    

                    if (it.seekingRadius > Vector2Length(Vector2Subtract(it.position, hi)) && !it.seeking) //food in radius, not on route to another piece of food
                    {
                       // cout << "D: " << Vector2Length(Vector2Subtract(b1.position, hi));
                        it.seek(hi);
                        it.seeking = true;
                        it.currentFoodTarget = hi;

                    }
                    else if (!it.seeking) //no food in radius, and not on the way to get food
                    {
                        //cout << "Wandering"; 
                        it.wander();
                    }
                    else //currently searching for food 
                    {
                        it.seek(it.currentFoodTarget);
                        
                    }


                    if (10 > Vector2Length(Vector2Subtract(it.position, hi))) //are they touching any food
                    {
                        //cout << "Food eaten"; 
                        it.seeking = false;
                        its = food.erase(its);
                        it.foodEaten++;

                    }
                    else
                        its++;
                }
                if (z == 0) //someone ate the food they were targeting D:
                {
                    it.seeking = false; 
                }
                float rotation = RAD2DEG * atan2(it.velocity.y, it.velocity.x);
                Rectangle dest = { it.position.x, it.position.y, 60, 60 };



            //    it.velocity = Vector2ClampValue(it.velocity, 0, it.maxspeed);

                Color foodEaten = { 179, 26, 26, it.foodEaten * 8 + 50};  //gets darker as eats more food

                // b1.position = Vector2Add(b1.position, b1.velocity);
                it.acceleration = Vector2Zero();
                DrawCircle(it.position.x, it.position.y, 5, foodEaten);
				winnerEffectRemaining = winnerEffectEnd - GetTime();
				if (winnerEffectRemaining > 0 && it.winner)
                    DrawCircleGradient(it.position.x, it.position.y, 40, foodEaten, foodEaten);
                else 
					it.winner = false;
                if (it.mutations > 0)
                    DrawCircle(it.position.x, it.position.y, 50, it.color);
				DrawTexturePro(it.cookieM, source, dest, { dest.width / 2, dest.height / 2 }, rotation, WHITE); 
                DrawCircleLines(it.position.x, it.position.y, it.seekingRadius, BLACK);
				DrawCircleLines(it.position.x, it.position.y, 30 + (it.foodEaten * 10), GREEN);
                DrawText(TextFormat("%i", it.foodEaten), it.position.x - 10, it.position.y - 60, 27, foodEaten);

            }

           
        }

        roundReset.UpdateTimer(); 


        for (auto& it : banditAgents)
        {
            if (&it != nullptr)
            {
                cout << "Bandits: Current Food: " << it.foodEaten << "\n";
                it.steal_food(); 

                cout << " Bandits: Current Food after Steal: " << it.foodEaten << "\n";


                //Bomber b = it;
               // it.throw_bomb(banditAgents);
               // it.bombCooldown.UpdateTimer();
               // it.wanderTimer.UpdateTimer();
                int z = 0;

                for (auto its = food.begin(); its != food.end(); )
                {
                    Vector2 hi = *its;
                    DrawTexturePro(cookie, source, { hi.x, hi.y, 60, 60 }, { 30, 30 }, 0.0, WHITE);
                    if (0 == Vector2Length(Vector2Subtract(it.currentFoodTarget, hi))) // has someone eaten their food?
                    {
                        z++;
                    }


                    if (it.detect > Vector2Length(Vector2Subtract(it.location, hi)) && !it.seeking) //food in radius, not on route to another piece of food
                    {
                        // cout << "D: " << Vector2Length(Vector2Subtract(b1.position, hi));
                        it.seek(hi);
                        it.seeking = true;
                        it.currentFoodTarget = hi;

                    }
                    else if (!it.seeking) //no food in radius, and not on the way to get food
                    { 
                        //cout << "Wandering"; 
                        it.seek(it.wander());
                    }
                    else //currently searching for food 
                    {
                        it.seek(it.currentFoodTarget);

                    }


                    if (10 > Vector2Length(Vector2Subtract(it.location, hi))) //are they touching any food
                    {
                        //cout << "Food eaten"; 
                        it.seeking = false;
                        its = food.erase(its);
                        it.foodEaten++;

                    }
                    else
                        its++;
                }
                if (z == 0) //someone ate the food they were targeting D:
                {
                    it.seeking = false;
                }
                it.rotation = atan2(it.velocity.y, it.velocity.x) * RAD2DEG;
                Rectangle dest = { it.location.x, it.location.y, 60, 60 };

                //    it.velocity = Vector2ClampValue(it.velocity, 0, it.maxspeed);

                Color foodEaten = { 26, 20, 179, it.foodEaten * 8 + 50 };  //gets darker as eats more food

                // b1.position = Vector2Add(b1.position, b1.velocity);
                it.acceleration = Vector2Zero();
                //DrawCircle(it.position.x, it.position.y, 5, foodEaten);
                //DrawCircleLines(it.position.x, it.position.y, it.detect, BLACK);

                DrawCircle(it.wanderPoint.x, it.wanderPoint.y, 5.0f, DARKBLUE);
                DrawCircleLines(it.location.x, it.location.y, 105.0f, foodEaten);
                if (winnerEffectRemaining > 0 && it.winner)
                    DrawCircleGradient(it.location.x, it.location.y, 40, foodEaten, foodEaten);
                else
                    it.winner = false;
                if (it.mutations > 0)
                    DrawCircle(it.location.x, it.location.y, 50, it.color);
                DrawTexturePro(it.cookieM, source, dest, { dest.width / 2, dest.height / 2 }, it.rotation, WHITE);
                DrawCircleLines(it.location.x, it.location.y, 30 + (it.foodEaten * 10), GREEN);
                DrawText(TextFormat("%i", it.foodEaten), it.location.x - 10, it.location.y - 60, 27, foodEaten);

            }

        }

        
       /* for (auto its = food.begin(); its != food.end(); )
        {
            Vector2 hi = *its; 
            DrawCircle(hi.x, hi.y, 3, RED);
        }*/

       // Rectangle normal = { 0,0,(float)player.width, (float)player.height };

        float scale = 0.5;
     //   Rectangle scaled = { b1.position.x,  b1.position.y,(float)player.width * scale, (float)player.height * scale };

     //   Vector2 orgin = { (float)player.width * scale/ 2, (float)player.height * scale / 2 };

        
     
        
       // DrawCircle(b1.position.x, b1.position.y, 3, GREEN); 
       // DrawCircleLines(b1.position.x, b1.position.y, b1.seekingRadius, BLACK);

        



        EndDrawing();
    }

    CloseWindow();

    return 0;
}