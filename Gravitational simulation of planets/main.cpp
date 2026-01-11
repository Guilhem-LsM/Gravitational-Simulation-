#include "pch.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include "Planet.h"

int main()
{

    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Gravitational Simulation");
    
    std::vector<sf::CircleShape> listPlanetsShape;
    std::vector<Planet> listPlanetsClass;

    sf::CircleShape circle(0);

    float velocity;

    sf::RenderTexture trailTexture;
    trailTexture.create(1920, 1080);
    trailTexture.clear(sf::Color::Black);

    sf::Sprite trailSprite(trailTexture.getTexture());

    // Planet 1

    listPlanetsClass.push_back(Planet(15, 1e+3, sf::Vector2f(0, 0), sf::Color::Green)); // Set planet info (size ; wheigt ; Director Vector)
    circle.setRadius(listPlanetsClass[listPlanetsClass.size() - 1].size);
    circle.setOrigin(listPlanetsClass[listPlanetsClass.size() - 1].size, listPlanetsClass[listPlanetsClass.size() - 1].size);
    circle.setPosition(800, 541);                                                       // Planet Position
    circle.setFillColor(listPlanetsClass[listPlanetsClass.size() - 1].color);           // Planet Color
    listPlanetsShape.push_back(circle);

    // Planet 1

    listPlanetsClass.push_back(Planet(15, 1e+3, sf::Vector2f(0, 0), sf::Color::Red)); // Set planet info (size ; wheigt ; Director Vector)
    circle.setRadius(listPlanetsClass[listPlanetsClass.size() - 1].size);
    circle.setOrigin(listPlanetsClass[listPlanetsClass.size() - 1].size, listPlanetsClass[listPlanetsClass.size() - 1].size);
    circle.setPosition(1200, 540);                                                       // Planet Position
    circle.setFillColor(listPlanetsClass[listPlanetsClass.size() - 1].color);           // Planet Color
    listPlanetsShape.push_back(circle);

    // Planet 1

    listPlanetsClass.push_back(Planet(15, 1e+3, sf::Vector2f(0, 0), sf::Color::Blue)); // Set planet info (size ; wheigt ; Director Vector)
    circle.setRadius(listPlanetsClass[listPlanetsClass.size() - 1].size);
    circle.setOrigin(listPlanetsClass[listPlanetsClass.size() - 1].size, listPlanetsClass[listPlanetsClass.size() - 1].size);
    circle.setPosition(1000, 800);                                                       // Planet Position
    circle.setFillColor(listPlanetsClass[listPlanetsClass.size() - 1].color);           // Planet Color
    listPlanetsShape.push_back(circle);




    

    sf::Vector2f temporaryPlanetPosition;
    sf::Vector2f temporaryPlanetVectorDirector;

    float gravitationalForce;
    float length;
    float constG = (float)6.67430e-11;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        for (int i = 0; i < listPlanetsClass.size(); i++)
        {

            gravitationalForce = 0;
            listPlanetsClass[i].directorVector = listPlanetsClass[i].directorVector;

            sf::RectangleShape pixel(sf::Vector2f(1, 1));
            pixel.setFillColor(listPlanetsClass[i].color);
            pixel.setPosition(listPlanetsShape[i].getPosition());
            trailTexture.draw(pixel);

            for (int ii = 0; ii < listPlanetsClass.size(); ii++)
            {

                if (i == ii) { ii++; }
                if (ii == listPlanetsClass.size()) { break; }

                sf::Vector2f planetPosition1 = listPlanetsShape[i].getPosition();
                sf::Vector2f planetPosition2 = listPlanetsShape[ii].getPosition();

                length = (float)sqrt(pow(planetPosition2.x - planetPosition1.x, 2) + (float)pow(planetPosition2.y - planetPosition1.y, 2)) * 3;


                    gravitationalForce += constG * listPlanetsClass[ii].wheight / (float)pow(length, 2);

                    velocity = (float)sqrt(2 * gravitationalForce * length);

                    listPlanetsClass[i].directorVector += sf::Vector2f(((planetPosition2.x - planetPosition1.x) / length * velocity), ((planetPosition2.y - planetPosition1.y) / length * velocity));

            }


        }

        for (int i = 0; i < listPlanetsShape.size(); i++)
        {

            temporaryPlanetPosition = listPlanetsShape[i].getPosition();
            temporaryPlanetVectorDirector = listPlanetsClass[i].directorVector;
            listPlanetsShape[i].setPosition(temporaryPlanetPosition.x + temporaryPlanetVectorDirector.x, temporaryPlanetPosition.y + temporaryPlanetVectorDirector.y) ;

        }

        window.clear();
        trailTexture.display();
        window.draw(trailSprite);

        for (int i = 0; i < listPlanetsShape.size(); i++)
        {

            window.draw(listPlanetsShape[i]);

        }

        window.display();
    }

    return 0;
}
