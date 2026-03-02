#pragma once
#include<SFML/Graphics.hpp>
#include<iostream>
#include "Boid.h"
using namespace std;
sf::Texture prepareTexture(string path);
void drawBoid(Boid boid, sf::RenderWindow* window, sf::Texture txt);
void Seperation(std::vector<Boid>& boids, sf::RenderWindow* window);
void Alignment(std::vector<Boid>& boids, sf::RenderWindow* window);
void Coherence(std::vector<Boid>& boids, sf::RenderWindow* window);