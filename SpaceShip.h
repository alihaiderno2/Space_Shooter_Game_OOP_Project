# pragma once
# include <SFML/Graphics.hpp>
# include <iostream>
# include "Enemy.h"
using namespace std;
using namespace sf;
class Enemy;
class SpaceShip{
    Sprite sprite;
    float speed ;
    public:
        SpaceShip(const Texture& texture,
            VideoMode desktop = VideoMode::getDesktopMode());
        void setColorOfShip(Color c = Color(200, 200, 255));
        void moveLeft(float dt);
        void moveRight(float dt);
        void moveUp(float dt);
        void moveDown(float dt);
        bool leftBoundaryExceed();
        bool bottomBoundaryExceed(VideoMode desktop = VideoMode::getDesktopMode());
        bool topBoundaryExceed();
        bool rightBoundaryExceed(VideoMode desktop = VideoMode::getDesktopMode());
        void changePosition(float x,float y);
        float getX();
        float getY();
        float getWidth();
        float getHeight();
        void draw(RenderWindow& window);
        bool checkEnemyCollision(Enemy& e);
        friend class Enemy;
};