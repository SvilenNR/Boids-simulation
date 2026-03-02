#include"Boid.h"
#include<SFML/Graphics.hpp>
#include<iostream>
#include<cmath>
using namespace std;
sf::Texture prepareTexture(string path)
{
	sf::Texture txt;
	if (!txt.loadFromFile(path))
	{
		cerr << "error loading white ball texture" << endl;
	}
	txt.setRepeated(true);
	txt.setSmooth(false);
	return txt;
}
void drawBoid(Boid boid, sf::RenderWindow* window, sf::Texture txt)
{
	sf::Sprite sp = sf::Sprite(txt);
	int x = txt.getSize().x;
	int y = txt.getSize().y;
	//sp.setScale({ 0.35f,0.35f });
	sp.setTextureRect({ { 0,0 }, { x, y } });
	sp.setOrigin({ x / 2.0f,y / 2.0f });	
	sp.setPosition(boid.pos);
	sp.setColor(boid.color);
	float fract = atan2(std::sin(boid.radian), std::cos(boid.radian));
	float angle = fract * 180.0f/ 3.1459;
	sp.setRotation(sf::degrees(angle+(!boid.isRight?180.0f:0.0f)));
	
	window->draw(sp);
}
void Seperation(std::vector<Boid>& boids, sf::RenderWindow* window)
{
	float rotate = 0.2f;
	for (int i = 0;i < boids.size();i++)
	{
		sf::Vector2f futurePointi;
		futurePointi.x = boids[i].pos.x + std::cos(boids[i].radian) * (boids[i].speed+5); //+ 28.f;
		futurePointi.y = boids[i].pos.y + std::sin(boids[i].radian) * (boids[i].speed +5);
		//sf::CircleShape circ;
		/*circ.setRadius(r);
		circ.setOrigin({ r, r });
			
			circ.setFillColor(sf::Color::Red);
			circ.setPosition(futurePoint);*/
			for (int j = 0;j < boids.size();j++)
			{
				if (i == j)continue;
				sf::Vector2f futurePointj;
				futurePointj.x = boids[j].pos.x + std::cos(boids[j].radian) * (boids[j].speed + 5); //+ 28.f;
				futurePointj.y = boids[j].pos.y + std::sin(boids[j].radian) * (boids[j].speed + 5);
				if (pow(futurePointi.x - futurePointj.x, 2) + pow(futurePointi.y - futurePointj.y, 2) <= pow(boids[i].ProtetctiveRange, 2))
				{
					float sum = boids[i].radian - boids[j].radian;
					if ((sum <= 3.6459 && sum >= 2.6459) || (sum <= -2.6459 && sum >= -3.6459))
					{
						boids[i].rotate(rotate);
						boids[j].rotate(rotate);
					}
					else
					 if (sum <0)
					{
						boids[i].rotate(rotate);
						boids[j].rotate(-rotate);
					}
					else
					{
						boids[i].rotate(-rotate);
						boids[j].rotate(rotate);
					}
				}

				//-6.18 - +6.18
			}
			
	}


}
void Alignment(std::vector<Boid>& boids, sf::RenderWindow* window)
{

	float rotation = 0.005f;
	for (int i = 0;i < boids.size();i++)
	{
	float avgRadian = 0;
	int count = 0;
		for (int j = 0;j < boids.size();j++)
		{
			if (i == j)continue;
			if (pow(boids[i].pos.x - boids[j].pos.x, 2) + pow(boids[i].pos.y - boids[j].pos.y, 2) <= pow(boids[i].VisualRange, 2) && 
				pow(boids[i].pos.x - boids[j].pos.x, 2) + pow(boids[i].pos.y - boids[j].pos.y, 2) > pow(boids[i].ProtetctiveRange, 2))
			{
				//cout << pow(boids[i].pos.x - boids[j].pos.x, 2) + pow(boids[i].pos.y - boids[j].pos.y, 2) << endl;
				count++;
				avgRadian += boids[j].radian;
		
			}
			
			}
	
			if (count == 0)continue;
			avgRadian /= count;
			//turn towards avg radian; steer a lot slower maybe 0.05f
			if (avgRadian > boids[i].radian)
			{
				if (boids[i].radian + 3.1459 >= avgRadian)
					boids[i].rotate(rotation);
				else
					boids[i].rotate(-rotation);
			}
			else if (avgRadian < boids[i].radian)
			{
				if (avgRadian + 3.1459 >= boids[i].radian)
					boids[i].rotate(-rotation);
				else
					boids[i].rotate(rotation);
			}
	}






}
void Coherence(std::vector<Boid>& boids, sf::RenderWindow* window)
{

	float rotation = 0.005f;
	for (int i = 0;i < boids.size();i++)
	{
		float avgX = 0, avgY = 0;
		int count = 0;
		for (int j = 0;j < boids.size();j++)
		{
			if (i == j)continue;
			if (pow(boids[i].pos.x - boids[j].pos.x, 2) + pow(boids[i].pos.y - boids[j].pos.y, 2) <= pow(boids[i].VisualRange, 2) &&
				pow(boids[i].pos.x - boids[j].pos.x, 2) + pow(boids[i].pos.y - boids[j].pos.y, 2) > pow(boids[i].ProtetctiveRange, 2))
			{
				//cout << pow(boids[i].pos.x - boids[j].pos.x, 2) + pow(boids[i].pos.y - boids[j].pos.y, 2) << endl;
				avgX += boids[j].pos.x;
				avgY += boids[j].pos.y;
				count++;
			}

		}
		if (count == 0)continue;
		avgX /= count;
		avgY /= count;
		float avgRadian = atan2((avgY - boids[i].pos.y), (avgX - boids[i].pos.x));
		//turn towards avg radian; steer a lot slower maybe 0.05f
		if (avgRadian > boids[i].radian)
		{
			if (boids[i].radian + 3.1459 >= avgRadian)
				boids[i].rotate(rotation);
			else
				boids[i].rotate(-rotation);
		}
		else if (avgRadian < boids[i].radian)
		{
			if (avgRadian + 3.1459 >= boids[i].radian)
				boids[i].rotate(-rotation);
			else
				boids[i].rotate(rotation);
		}
	}
}
