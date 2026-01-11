# pragma once
#include <SFML/Graphics.hpp>
# include "SpaceShip.h"
using namespace sf;
class Enemy
{
    Sprite sprite;
    float speed;
    bool collision = false;
    int health;
    int maxHealth;

public:
    Enemy(Texture &texture, float scale = 0.3f, float sp = 200.0f, int maxhealth = 30);
    float getSpeed() const;
    bool getCollision() const;
    int getHealth() const;
    void setSpeed(float sp);
    void setCollision();
    void setHealth(int h);
    bool isOffScreen();
    bool isDead();
    void setPosition(float x, float y);
    void update(float dt);
    void draw(RenderWindow &window);
    void takeDamage(int amount = 30);
    FloatRect getBounds() const;
    Vector2f getPosition() const;
    friend class SpaceShip;
};