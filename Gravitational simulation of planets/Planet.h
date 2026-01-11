#pragma once
#include "pch.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>

class Planet
{

public : 

	float size;
	float wheight;
	sf::Vector2f directorVector;
	sf::Color color;

	Planet(float _size, float _wheight, sf::Vector2f _directorVector, sf::Color _color) : size(_size), wheight(_wheight), directorVector(_directorVector), color(_color){}

	void Methode();


};

