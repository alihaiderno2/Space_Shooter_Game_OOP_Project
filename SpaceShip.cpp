#include "SpaceShip.h"
#include <SFML/Graphics.hpp>
#include "Enemy.h"
using namespace std;
using namespace sf;
class Enemy;
SpaceShip::SpaceShip(const Texture &texture, VideoMode desktop)
{
    sprite.setTexture(texture);
    sprite.setScale(0.2f, 0.2f);
    speed = 500.0f;
    int centerw = desktop.width / 2;
    int centerh = desktop.height / 2 - 30;
    sprite.setPosition(desktop.width - centerw - sprite.getGlobalBounds().width,
                       desktop.height - (centerh / 2));
}
void SpaceShip::setColorOfShip(Color c)
{
    sprite.setColor(c);
}
void SpaceShip::moveLeft(float dt)
{
    sprite.move(-speed * dt, 0);
}
void SpaceShip::moveRight(float dt)
{
    sprite.move(speed * dt, 0);
}
void SpaceShip::moveUp(float dt)
{
    sprite.move(0, -speed * dt);
}
void SpaceShip::moveDown(float dt)
{
    sprite.move(0, speed * dt);
}
bool SpaceShip::leftBoundaryExceed()
{
    return sprite.getPosition().x < 0;
}
bool SpaceShip::topBoundaryExceed()
{
    return sprite.getPosition().y < 0;
}
bool SpaceShip::bottomBoundaryExceed(VideoMode desktop)
{
    return (sprite.getPosition().y + (sprite.getGlobalBounds().height)) >= desktop.height;
}
bool SpaceShip::rightBoundaryExceed(VideoMode desktop)
{
    return (sprite.getPosition().x + (sprite.getGlobalBounds().width)) >= desktop.width;
}
void SpaceShip::changePosition(float x, float y)
{
    sprite.setPosition(x, y);
}
float SpaceShip::getX()
{
    return sprite.getPosition().x;
}
float SpaceShip::getY()
{
    return sprite.getPosition().y;
}
float SpaceShip::getWidth()
{
    return sprite.getGlobalBounds().width;
}
float SpaceShip::getHeight()
{
    return sprite.getGlobalBounds().height;
}
void SpaceShip::draw(RenderWindow &window)
{
    window.draw(sprite);
}
bool SpaceShip::checkEnemyCollision(Enemy &e)
{
        return sprite.getGlobalBounds().intersects(e.getBounds());
}