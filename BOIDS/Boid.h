#pragma once
#include<SFML/Graphics.hpp>
#include<iostream>
class Boid
{
public:
	Boid(float x, float y, sf::Color color)
	{
		pos = { x,y };
		radian = 0.0f;
		//dir = { 0.0f,0.0f };
		//sp = sf::Sprite(txt);
		this->color = color;
		bool isRight = true;
		speed = 10.f;
	}
	void move()
	{
		pos.x += std::cos(radian)*speed;
		pos.y += std::sin(radian)*speed;
	}
	void rotate(float turn)
	{
		radian += turn;
		if (radian >= 2 * 3.1459f)radian -= 2 * 3.1459f;
	}
	const float ProtetctiveRange = 45.f;
	const float VisualRange = 100.f;
	bool isRight;
	sf::Vector2f pos;
	sf::Color color;
	//sf::Vector2f dir;
	float radian;
	float speed;
	};

