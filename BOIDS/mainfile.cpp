#include<SFML/Graphics.hpp>
#include<iostream>
#include<random>
#include <chrono>
#include "Boid.h"
#include"Functions.h"
using namespace std;
int main()
{
	unsigned int w = 1950;
	unsigned int h = 1080;

	sf::RenderWindow* window = new sf::RenderWindow(sf::VideoMode({ w,h }), "Boid Simulation");

	window->setFramerateLimit(60);
	srand(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now().time_since_epoch().count()
		));
	std::vector<Boid> boids;
	for (int i = 1;i <= 7;i++)
	{
		for (int j = 1;j <= 7;j++)
		{
			Boid boid = Boid(i*300.0f, j*125.0f, sf::Color({ (uint8_t)(rand()%256),(uint8_t)(rand() % 256), (uint8_t)(rand() % 128+128), (uint8_t)(rand() % 256)}));
			//boid.dir= { (float)(rand() % 10 + 1) * (rand() % 2 == 0 ? 1 : -1),(float)(rand() % 10 + 1) * (rand() % 2 == 0 ? 1 : -1) };
			boid.radian += static_cast<float>(rand() / (float)RAND_MAX *2.f*3.1459);
			boids.push_back(boid);

		}
	}
	sf::Texture txtl = prepareTexture("Textures/transparentl.png");
	sf::Texture txtr = prepareTexture("Textures/transparentr.png");
	sf::Texture last = prepareTexture("Textures/transparentr.png");
	

	//boid1.dir = { (float)(rand() % 10+1)*(rand()%2==0?1:-1),(float)(rand() % 10+1) * (rand() % 2 == 0 ? 1 : -1) };
	while (window->isOpen())
	{
		while (const std::optional event = window->pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window->close();
			}
			else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{
				if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
				{
					window->close();
				}
			}
		}
		window->clear(sf::Color((uint8_t)81, (uint8_t)163, (uint8_t)218, (uint8_t)100));
		sf::Texture use;
		float MouseX = sf::Mouse::getPosition().x;
		float MouseY = sf::Mouse::getPosition().y;
		for (int i =0;i<49;i++)
		{
			
		if (std::cos(boids[i].radian) > 0.0f)
		{
			use = txtr;
			boids[i].isRight = true;
		}
		else if (std::cos(boids[i].radian) < 0.0f)
		{
			use = txtl;
			boids[i].isRight = false;
		}
		else
		{
			use = last;
		}
			last = use;
			

		if (boids[i].pos.x < 0)boids[i].pos = { (float)w,boids[i].pos.y };
		if (boids[i].pos.y < 0)boids[i].pos = { boids[i].pos.x,(float)h};
		if (boids[i].pos.x > w)boids[i].pos = { 0,boids[i].pos.y };
		if (boids[i].pos.y>h)boids[i].pos = { boids[i].pos.x,0 };
		boids[i].move();
		
		drawBoid(boids[i], window, use);
		}
		Seperation(boids, window);
		Coherence(boids, window);
		Alignment(boids, window);
		window->display();
	}
	delete window;
	return 0;
}